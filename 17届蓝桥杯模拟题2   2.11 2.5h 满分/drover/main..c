/*头文件声明*/
#include <STC15F2K60S2.H>
#include "GPIO.h"
#include "Seg.h"
#include "Key.h"
#include "Init.h"
#include "iic.h"
#include "onewire.h"
#include "Timer.h"

/*底层变量*/
unsigned char ucled[] = {0,0,0,0,0,0,0,0};//LED显示缓冲
//数码管
unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_por = 0;
unsigned char Seg_slow;//数码管减速
//按键
unsigned char Key_Val,Key_Old,Key_Dome,Key_Up;
unsigned char Key_Slow;//按键减速
//AD缓存
unsigned char f100ms;
unsigned char addr;//255进制
float AD_Mpp;//电压转换后
unsigned char Guang;//电压函数转换模拟之后的值
//界面处理变量
unsigned char Mode;//切换检测界面或阈值界面 0：检测界面 1：阈值界面
unsigned char Mode_Pcc;//阈值界面下的子界面 0：温度阈值 1：光照阈值

//阈值管理变量
unsigned char DS_Pmde = 30;//温度阈值
unsigned int AD_Pmde = 100;//光照阈值

/*温度读取储存变量*/
unsigned char f200ms;
float T;



/*数码管显示函数*/
void Seg_proc()
{
	if(Seg_slow<=200) return;
	Seg_slow = 0;
	if(Mode==0)
	{
		Seg_Buf[0] = 11;
		Seg_Buf[1] = (unsigned char)T/10;
		Seg_Buf[2] = (unsigned char)T%10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 13;
		Seg_Buf[5] = Guang/100;      // 添加：光照百位
		Seg_Buf[6] = Guang/10%10;     // 添加：光照十位
		Seg_Buf[7] = Guang%10;        // 添加：光照个位
	}else
	{
		if(Mode_Pcc==0)
		{
			Seg_Buf[0] = 12;
			Seg_Buf[1] = 11;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = DS_Pmde/10;
			Seg_Buf[7] = DS_Pmde%10;
		}else
		{
			Seg_Buf[0] = 12;
			Seg_Buf[1] = 13;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;

			if(AD_Pmde>=100) 	
			{
				Seg_Buf[5] = (unsigned char)AD_Pmde/100;
				Seg_Buf[6] = (unsigned char)AD_Pmde/10%10;
				Seg_Buf[7] = (unsigned char)AD_Pmde%10;
			}else if(AD_Pmde<100)
			{
				Seg_Buf[5] = 10;
				Seg_Buf[6] = AD_Pmde/10;
				Seg_Buf[7] = AD_Pmde%10;
			}		
			

		}
	}
}

/*Led处理函数*/
void Led_Proc()
{
	if(Mode == 0) ucled[0] = 1;
	else ucled[0] = 0;
	
	if(Mode == 1) ucled[1] = 1;
	else ucled[1] = 0;
	
	if(T > DS_Pmde && Guang > AD_Pmde) ucled[7] = 1;
	else ucled[7] = 0;
}
/*按键处理函数*/
void Key_Proc()
{
	if(Key_Slow<=20) return;
	Key_Slow = 0;
	
	Key_Val = Key_Get();
	Key_Dome = Key_Val & (Key_Val ^ Key_Old);
	Key_Up = ~Key_Val & (Key_Val ^ Key_Old);
	Key_Old = Key_Val;
	
	
	if(Key_Dome==4) Mode++;
	if(Mode>=2) Mode = 0;
	
	if(Key_Dome==5) Mode_Pcc++;
	if(Mode_Pcc>=2) Mode_Pcc = 0;
	
	if(Mode==1)
	{
		if(Mode_Pcc==0)	if(Key_Dome==8) DS_Pmde+=5;
		if(Mode_Pcc==1) if(Key_Dome==8) AD_Pmde+=20;
	
		if(Mode_Pcc==0)	if(Key_Dome==9) DS_Pmde-=5;
		if(Mode_Pcc==1) if(Key_Dome==9) AD_Pmde-=20;
	
	}

}

/*温度传感器处理函数*/

void DS18B20_proc()
{
	if(f200ms<=200) return;
	f200ms = 0;
	
	T = DS18B20_Read();
}

/*AD转换处理函数*/
void AD_proc()
{
	if(f100ms<=100) return;
	f100ms = 0;
	addr = AD_Read(0x41);
	
	AD_Mpp = (float)addr/255.0*5.0;
	
	if(AD_Mpp<=0.3) Guang = 10;
	if(AD_Mpp>=5.00) Guang = 500; 
	if((AD_Mpp > 0.3) && (AD_Mpp<5.00)) Guang = 490.0/4.7*AD_Mpp + (10 - 0.3 * 490.0 / 4.7);
}

/*定时器0中断函数*/
void Timer0_Isr(void) interrupt 1
{
	Seg_slow++;
	Key_Slow++;
	f200ms++;
	f100ms++;
	//数码管扫描
	if(++Seg_por>=8) Seg_por = 0;
	if(Seg_Buf[Seg_por]>20) Seg_Loop(Seg_por,Seg_Buf[Seg_por],1);
	else Seg_Loop(Seg_por,Seg_Buf[Seg_por],0);
	
	Led_Loop(ucled);
	 
}


void main()
{
	Init();
	Timer0_Init();
	while(1)
	{
		Led_Proc();
		Seg_proc();
		Key_Proc();
		AD_proc();
		DS18B20_proc();
	}
}