#include <STC15F2K60S2.H>
#include "init.h"
#include "Led.h"
#include "Seg.h"
#include "ds1302.h"
#include "iic.h"

unsigned char ucled[8] = {1,0,1,0,1,0,1,0};
unsigned char Seg_Buf[8] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pos = 0;
unsigned char Seg_Down = 0;
unsigned char ucRtc[] = {0x23,0x59,0x55};//默认时间

unsigned char dat;

void Timer1_Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0xBF;			//定时器时钟12T模式
	TMOD &= 0x0F;			//设置定时器模式
	TL1 = 0x18;				//设置定时初始值
	TH1 = 0xFC;				//设置定时初始值
	TF1 = 0;				//清除TF1标志
	TR1 = 1;				//定时器1开始计时
	ET1 = 1;				//使能定时器1中断
	EA = 1;
}


void Timer1_Isr(void) interrupt 3
{
	Seg_Down++;
	if(++Seg_Pos==8) Seg_Pos = 0;//数码管显示专用
//数码管显示处理
	if(Seg_Buf[Seg_Pos]>20)
	{
		Seg_Disp(Seg_Pos,Seg_Buf[Seg_Pos] - ',',1);
	}else 
 Seg_Disp(Seg_Pos,Seg_Buf[Seg_Pos],0);
}

void Seg_Proc()
{
	if(Seg_Down>=500) return;
	Seg_Down = 0;
	
//	Read_Rtc(ucRtc);//实时读取时钟时间

//	
//	/*处理时间*/
//	Seg_Buf[0] = ucRtc[0]/16;
//	Seg_Buf[1] = ucRtc[0]%16;
//	Seg_Buf[2] = ucRtc[1]/16;
//	Seg_Buf[3] = ucRtc[1]%16;
//	Seg_Buf[4] = ucRtc[2]/16;
//	Seg_Buf[5] = ucRtc[2]%16;

dat =  AD_Read(0x41);

	Seg_Buf[0] = dat/100;
	Seg_Buf[1] = dat/10%10;
	Seg_Buf[2] = dat%10;
	
	
}

void main()
{
	Init();
	Timer1_Init();
	Set_Rtc(ucRtc);
	while(1)
	{
		Seg_Proc();
//		Led_Disp(ucled);
//		Led_OFF();
//		Beep(1);
//		Relay(1);
//		MOTOR(1);
	}
}