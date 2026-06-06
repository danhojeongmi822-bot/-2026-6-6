#include <STC15F2K60S2.H>

#include "Led.h"
#include "Init.h"
#include "Seg.h"
#include "timer.h"
#include "Key.h"
#include "DS1302.h"
#include "iic.h"
#include "onewire.h"

unsigned char ucled[8] = {1,0,1,0,1,0,1,0};
unsigned char Seg_Buf[] = {1,2,3,4,5,6,7,8};
unsigned char Seg_Pos = 0;
unsigned int Seg_Show = 0;//数码管减速
unsigned char Key_Show;//按键减速
unsigned char Key_Val,Key_Dowm,Key_UP,Key_Old;
unsigned char Mode = 0;//模式切换变量
unsigned char ucrtc[] = {0x13,0x03,0x05};
unsigned int f500ms;//500ms定时器用于刷新ds1302和DS18B20
unsigned int f1000ms;//1000ms定时器 用于计算NE555频率
unsigned char f500ms_ON = 0;//500ms是否到达标志位
unsigned int NE555_HZ;//用于储存定时器0每秒的计数
float T;//温度读取储存变量
unsigned char AD_Arrc_GUANG;//光敏电阻数字返回值储存变量
float AD_GUANG;//光敏电阻模拟信号储存变量
float SHIDU;//湿度储存


void Seg_Proc()
{
	
	/*信息处理区域*/
	if(Seg_Show<=20) return;
	Seg_Show = 0;//记得清零！

	
	//检查光敏电阻模拟信号从亮到灭
//	if(AD_GUANG>1.00) 
//	if(AD_GUANG<1.00) 
	
	//在主循环里处理耗时操作
	if(f500ms_ON)
	{
		f500ms_ON = 0;
		Reat_Rtc(ucrtc);//读取时钟芯片
		 
		T = DS18B20_Read();//读取温度显示
	}
	
	AD_Arrc_GUANG = AD_Read(0x01);
	AD_GUANG = (float)((AD_Arrc_GUANG*5.0)/255.0);
	/*数码管显示处理区域*/
	switch(Mode)
	{
		case 0:
			Seg_Buf[0] = ucrtc[0]/16;
			Seg_Buf[1] = ucrtc[0]%16;
			Seg_Buf[2] = 16;
			Seg_Buf[3] = ucrtc[1]/16;
			Seg_Buf[4] = ucrtc[1]%16;
			Seg_Buf[5] = 16;
			Seg_Buf[6] = ucrtc[2]/16;
			Seg_Buf[7] = ucrtc[2]%16;
			break;
		case 1:
			Seg_Buf[0] = 11;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = (unsigned char)AD_GUANG % 10+',';
			Seg_Buf[6] = (unsigned char)(AD_GUANG * 10) % 10;
			Seg_Buf[7] = (unsigned char)(AD_GUANG * 100) % 10;
			break;
		case 2:
			Seg_Buf[0] = 12;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = (unsigned char)T / 10;
			Seg_Buf[6] = (unsigned char)T % 10 +',';
			Seg_Buf[7] = (unsigned char)(T * 10)%10;
			break;
		case 3:
			Seg_Buf[0] = 13;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = (unsigned char)SHIDU/10;
			Seg_Buf[6] = (unsigned char)SHIDU%10;
			Seg_Buf[7] = (unsigned char)(SHIDU*10)%10;
			break;
		case 4:
			Seg_Buf[0] = 14;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = NE555_HZ/10000;
			Seg_Buf[4] = NE555_HZ/1000%10;
			Seg_Buf[5] = NE555_HZ/100%10;
			Seg_Buf[6] = NE555_HZ/10%10;
			Seg_Buf[7] = NE555_HZ%10;
	}
}

void Key_Proc()
{
	if(Key_Show<=20) return;
	Key_Show = 0;//记得清零！
	
	Key_Val  = Key_Get();
	Key_Dowm = Key_Val & (Key_Old^Key_Val);
//	Key_UP   = ~Key_Val & (Key_Old^Key_Val);
	Key_Old = Key_Val;

	if(Key_Dowm==4) Mode++;
	if(Mode>=5) Mode = 0;
	
}

void Timer1_Isr(void) interrupt 3
{
	Seg_Show++;
	Key_Show++;
	
	/*数码管扫描*/
	if(++Seg_Pos>=8) Seg_Pos = 0;
	if(Seg_Buf[Seg_Pos]>20) Seg_Loop(Seg_Pos,Seg_Buf[Seg_Pos] - ',',1);
	else Seg_Loop(Seg_Pos,Seg_Buf[Seg_Pos],0);
	
	/*500ms定时器*/
	if(++f500ms>=500)
	{
		f500ms = 0;
		f500ms_ON = 1;//只设置标志位，不在中断里调用耗时函数
	}
	/*脉冲计算*/
	if(++f1000ms==1000)
	{
		f1000ms = 0;
		NE555_HZ = (TH0<<8) | TL0;
		TH0 = TL0 = 0;
	}
	Led_Loop(ucled);
}
//脉冲频率和湿度转换函数
void NE555()
{
	//if(NE555_HZ>2000||NE555_HZ<200)
	SHIDU = (float)NE555_HZ*(8.0/180.0)+(10.0-160.0/18.0);
	
}

void main()
{
	Init();
	
	Timer0_Init();
	Timer1_Init();
	
	
	Set_Rtc(ucrtc);
	Reat_Rtc(ucrtc);
	T = DS18B20_Read();

	while(1)
	{
		NE555();
		Seg_Proc();
		Key_Proc();
	}
}
