#include <STC15F2K60S2.H>
#include "Led.h"
#include "Key.h"
#include "Init.h"
#include "Time.h"
#include "Seg.h"
#include "onewire.h"
#include "iic.h"


unsigned char Key_Old,Key_Down,Key_Val,Key_Up;//按键扫描变量
unsigned char Key_Down_Slou;//按键减速
unsigned char ucled[8] = {0,0,0,0,0,0,0,0};
unsigned char Led1;//接收按键返回值
unsigned char Seg_Down;//数码管减速
unsigned char Seg_Buf[8] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pos;
float T;
unsigned char Mode = 1;//状态模式变量 1：温度显示界面 2：参数设置界面 3：DAC输出界面
unsigned char P_Mode = 25;//参数设置界面设置的阈值
bit DAC_Mode = 0;//DAC模式切换
unsigned char DAC_PLK;//模式2下DAC变化的值 函数为DAC_PLK = 3/20*X-2


/*信息处理函数*/
void Seg_Proc()
{
	if(Seg_Down<=20) return;
	Seg_Down = 0;
	
	T = rd_Ds18c20();
	
	switch (Mode)
	{
		case 1:
			Seg_Buf[0] = 11;
			Seg_Buf[4] = (unsigned char)T /10;
			Seg_Buf[5] = (unsigned char)T %10 + ',';
			Seg_Buf[6] = (unsigned char)(T*10) %10;
			Seg_Buf[7] = (unsigned char)(T*100) %10;
			break;
		case 2:
			Seg_Buf[0] = 12;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = P_Mode / 10;
			Seg_Buf[7] = P_Mode % 10;
		break;
		case 3:
			Seg_Buf[0] = 13;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = DAC_PLK/100+',';
			Seg_Buf[6] = DAC_PLK/10%10;
			Seg_Buf[7] = DAC_PLK%10;
		
			if(P_Mode<T&&DAC_Mode==0)
			{
				Seg_Buf[5] = 10;
				Seg_Buf[6] = 10;
				Seg_Buf[7] = DAC_PLK%10;
			}
		break;
	}
	
		

}



/*按键处理函数*/
void Key_Proc()
{
	if(Key_Down_Slou<=10)return;
	Key_Down_Slou = 0;
	
	Key_Val = Key_Rst();
	Key_Down = Key_Val&(Key_Old^Key_Val);
	Key_Up = ~ Key_Val&(Key_Old^Key_Val);
	Key_Old = Key_Val;
	
	if(Key_Down==4) Mode++;
	if(Mode>=4)  Mode = 1;
	
	if(Mode==2)
	{
		if(Key_Down==8) P_Mode --;
		if(Key_Down==9) P_Mode ++;
	}
	
	if(Key_Down==5) DAC_Mode = !DAC_Mode;

}
/*Led处理函数*/
void Led_Proc()
{
	if(DAC_Mode==0) ucled[0] = 1;
	else ucled[0] = 0;
	
	if(Mode==1) ucled[1] = 1;
	else ucled[1] = 0;
	
	if(Mode==2) ucled[2] = 1;
	else ucled[2] = 0;
	
	if(Mode==3) ucled[3] = 1;
	else ucled[3] = 0;

}

/*DAC处理函数*/
void DAC_proc()
{
	DA_write(DAC_PLK);
	
	if(DAC_Mode==0)
	{
		if(P_Mode>T) DAC_PLK = 0;
		else DAC_PLK = 5;
	}else
	{
		if(T<=20.00)
		{
			DAC_PLK = 1;
		}else
		if(T>20.00&&T<=40.00)
		{
			DAC_PLK = 3/20*T-2;
		}
		if(T>40.00)
		{
			DAC_PLK = 4;
		}
	}
}


/*定时器0中断处理函数*/
void Timer0_Isr(void) interrupt 1
{
	Key_Down_Slou++;
	Seg_Down++;
	
	if(++Seg_Pos>=8) Seg_Pos = 0;
	
	if(Seg_Buf[Seg_Pos]>20) 
		Seg_Loop(Seg_Pos,Seg_Buf[Seg_Pos]-',',1);
	else 
		Seg_Loop(Seg_Pos,Seg_Buf[Seg_Pos],0);
	
	Led_Rst(ucled);
}


void main()
{	
	Init();
	Timer0_Init();

	while(1)
	{
		Key_Proc();
		Led_Proc();
		Seg_Proc();
		DAC_proc();
	}
}