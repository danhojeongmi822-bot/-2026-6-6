#include <STC15F2K60S2.H>
#include "GPIO.h"
#include "Init.h"
#include "Key.h"
#include "Seg.h"
#include "Timer.h"
#include "string.h"
#include "ds1302.h"



unsigned char Seg_Buf[] = {1,2,3,4,5,6,7,8};
unsigned char Seg_Pro;

unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;

unsigned long int uwTick;
unsigned long int Tick_Time;
unsigned char Tick_number;

unsigned char ucRtc[] = {0x23,0x59,0x55};

unsigned char ui = 0;

unsigned char Mima[4] = {17,17,17,17};
unsigned char Mima_Over[4] = {9,5,2,7};
bit Over;
unsigned char *ucRtc_Jilu;


unsigned int f3000ms;
bit f3000ms_t;


unsigned char ucled[] = {0,0,0,0,0,0,0,0};
unsigned char Mima_Intecp;//密码索引



/***********************************************/

void DS1302_Proc()
{
	DS1302_Read(ucRtc);
}


void Seg_Proc()
{
	unsigned char i;
	switch(ui)
	{
		case 0:
			Seg_Buf[0] = ucRtc[0]/16; 
			Seg_Buf[1] = ucRtc[0]%16; 
			Seg_Buf[2] = 17; 
			Seg_Buf[3] = ucRtc[1]/16; 
			Seg_Buf[4] = ucRtc[1]%16; 
			Seg_Buf[5] = 17; 
			Seg_Buf[6] = ucRtc[2]/16; 
			Seg_Buf[7] = ucRtc[2]%16; 
		
			break;
		case 1:


		
		
		if(Mima_Intecp>0)
		{
			for(i = 0;i<Mima_Intecp;i++)
			{
				Seg_Buf[7-i] = Mima[Mima_Intecp-1-i];
			}			
		}
//			Seg_Buf[4] = Mima[0]; 
//			Seg_Buf[5] = Mima[1]; 
//			Seg_Buf[6] = Mima[2]; 
//			Seg_Buf[7] = Mima[3]; 
		for(;i<8;i++)
		{
			Seg_Buf[7-i] = 17;
		}

			Seg_Buf[0] = 18;
			Seg_Buf[1] = 10; 
			Seg_Buf[2] = 10; 
			Seg_Buf[3] = 10; 
			break;
		case 2:
			Seg_Buf[0] = 10; 
			Seg_Buf[1] = 10; 
			Seg_Buf[2] = 10; 
			Seg_Buf[3] = 10; 
			Seg_Buf[4] = 10; 
			Seg_Buf[5] = 10; 
			Seg_Buf[6] = 10; 
			Seg_Buf[7] = 10; 
		
			break;
		

	}


	Led_Loop(ucled);
}

void Key_Proc()
{
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	if(Key_Dome==4)
		ui++;
	if(ui>2)
		ui = 0;
	
	if(Key_Dome>=100&&Key_Dome<110&&Mima_Intecp<=3)
	{
		
		Mima[Mima_Intecp] = Key_Dome%10;
		Mima_Intecp++;
	}
	
	if(ui==1&&Key_Dome==5)
	{
		if(Mima[0]==Mima_Over[0]&&Mima[1]==Mima_Over[1]&&Mima[2]==Mima_Over[2]&&Mima[3]==Mima_Over[3])
		{
			ucled[1] = 1;
			Over = 1;
			Buzzer(0);
			DS1302_Read(ucRtc_Jilu);
			f3000ms_t = 1;
			
			
		}
	}
	if(!f3000ms_t&&Over)
	{
		Buzzer(1);
		
	}
		
	

}

void Timer1_Isr(void) interrupt 3
{
	uwTick++;
	
	if(++Seg_Pro>=8)
		Seg_Pro = 0;
	
	Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	if(f3000ms_t)
	{
		if(f3000ms++>=3000)
		{
			f3000ms_t = 0;
			f3000ms = 0;
		}
	}
}

/*************************************************************/
typedef struct 
{
	void (*Tick_Proc)(void);
	unsigned long int lack;
	unsigned long int fuck;
	
} Tick_t;

Tick_t Tick_Shuzu[] = 
{
	{Seg_Proc,80,0},
	{Key_Proc,20,0},
	{DS1302_Proc,200,0}
};

void Tick_Init()
{
	Tick_number = sizeof(Tick_Shuzu)/sizeof(Tick_t);
	
}

void Tick_Run()
{
	unsigned char i;
	for(i = 0;i<Tick_number;i++)
	{
		Tick_Time = uwTick;
		
		if(Tick_Shuzu[i].lack+Tick_Shuzu[i].fuck<=Tick_Time)
		{
			Tick_Shuzu[i].fuck = Tick_Time;
			Tick_Shuzu[i].Tick_Proc();
		}
	}
}

/*************************************************************/


void main()
{
	
	DS1302_Wrist(ucRtc);
	
	Tick_Init();
	Init();
	Timer1_Init();

	
	while(1)
	{
		Tick_Run();
	}
}