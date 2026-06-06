#include <STC15F2K60S2.H>
#include "Timer.h"
#include "Seg.h"
#include "Key.h"
#include "onewire.h"
#include "String.h"
#include "Init.h"
#include "GPIO.h"
#include "iic.h"

idata unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
idata unsigned char Seg_Pro;
idata unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;

idata unsigned char ucled[] = {0,0,0,0,0,0,0,0};

idata unsigned long int uwtick=0;

pdata unsigned char ui=0;//0 信号界面 1 温度界面  参数界面


idata unsigned int f1000ms = 0;//频率计数
unsigned int Figh;
float T;
unsigned char T_Flog = 25;//温度阈值

unsigned char DAC_pcf;//DAC发送数字值
unsigned char DAC_pcf_num;//DAC发送的模拟值

bit f100ms_t=0;
bit Bug_num = 0;
unsigned char f100ms;

void DS18B20_Proc()
{
	T = DS18B20_Read();
	
}

void DAC_Proc()
{
	if(Figh<=200)
		DAC_pcf = 0.5f*51;
	if(Figh>200&&Figh<2000)
		DAC_pcf = ((float)(Figh-200)/450.0+0.5)*51.0f;
	if(Figh>=2000)
		DAC_pcf = 4.5f*51;
	
	DAC_Sand(DAC_pcf);
}


void Seg_Proc()
{
	unsigned char i;
	switch(ui)
	{
		case 0://信号界面 NE555频率值
			Seg_Buf[0] = 11;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = Figh/10000%10;
			Seg_Buf[4] = Figh/1000%10;
			Seg_Buf[5] = Figh/100%10;
			Seg_Buf[6] = Figh/10%10;
			Seg_Buf[7] = Figh%10;
		
		i = 2;
		while(i<7)
		{
			if(Seg_Buf[i-1]==10&&Seg_Buf[i])
				Seg_Buf[i] = 10;
			else
				break;
		}
			break;
		case 1://温度界面
			Seg_Buf[0] = 12;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = ((unsigned char)T/10==0)?10:(unsigned char)T/10;
			Seg_Buf[6] = (unsigned char)T%10+',';
			Seg_Buf[7] = (unsigned char)(T*10)%10;
			break;
		case 2://参数界面
			Seg_Buf[0] = 13;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = T_Flog/10;
			Seg_Buf[7] = T_Flog%10;
			break;
	}
}
void Key_Proc()
{
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	switch(Key_Dome)
	{
		case 4:
			ui++;
			if(ui>2)
				ui = 0;
			break;
		case 8:
			if(ui==2)
			{
            T_Flog = (T_Flog == 35) ? 20 : T_Flog - 1;
			}
				
			break;
		case 9:
			if(ui==2)
			{
            T_Flog = (T_Flog == 20) ? 35 : T_Flog + 1;
			}
				
			break;
	}
	
	
}
void GPIO_Proc()
{

	Led_Loop(ucled);
	
	if(T>=T_Flog)
		Unsi(1);
	else
		Unsi(0);

	if(ui==0)
		ucled[0] = 1;
	else
		ucled[0] = 0;
	if(ui==1)
		ucled[1] = 1;
	else
		ucled[1] = 0;
	if(T>30.0)
	{
		Bug_num = 1;
		if(f100ms_t)
			ucled[7] = 1;
		else
			ucled[7] = 0;
	}else
		ucled[7] = 0;
		
	
	

}

/*调度器*/
typedef struct 
{
	void (*Tick_Fun)(void);
	unsigned long int lact;
	unsigned long int pcal;
} Tick_t;

idata unsigned char tick_num;

Tick_t Tick_scast[] = 
{
	{Seg_Proc,30,0},
	{Key_Proc,20,0},
	{DS18B20_Proc,500,0},
	{DAC_Proc,100,0},
	{GPIO_Proc,1,0}
};

void Tick_Init()
{
	tick_num = sizeof(Tick_scast)/sizeof(Tick_t);
}

idata unsigned long int Tick_Time_Old;

void Tick_Run()
{
	unsigned char i;
	
	for(i=0;i<tick_num;i++)
	{
		Tick_Time_Old = uwtick;
		if(Tick_scast[i].lact + Tick_scast[i].pcal <= Tick_Time_Old)
		{
			Tick_scast[i].pcal = Tick_Time_Old;
			Tick_scast[i].Tick_Fun();
		}
		
	}
}
void Timer1_Isr(void) interrupt 3
{
	uwtick++;
	
	if(Bug_num)
		f100ms++;
	if(f100ms>=100)
	{
		f100ms = 0;
		f100ms_t = !f100ms_t;
	}
		
	
	if(++Seg_Pro>=8)
		Seg_Pro = 0;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	f1000ms++;
	if(f1000ms>=1000)
	{
		f1000ms = 0;
		Figh = TH0<<8|TL0;
		TH0 = TL0 = 0;
	}
	
}

void main()
{
	T = DS18B20_Read();
	Init();
	Tick_Init();	
	Timer0_Init();
	Timer1_Init();

	while(1)
	{
		Tick_Run();
	}
}