#include <STC15F2K60S2.H>
#include "iic.h"
#include "wrea.h"
#include "GPIO.h"
#include "Seg.h"
#include "Timer.h"
#include "Key.h"
#include "Init.h"

unsigned char ucled[] = {1,1,0,0,0,0,0,0};
unsigned char Seg_Por;
unsigned char Seg_Buf[] = {1,2,3,4,5,6,7,8};

unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;

unsigned long int uctick;

unsigned char ui;
bit ui_1;

float lpcm;
unsigned int lnnpcm;
unsigned int lnnpcm_Old = 0;
unsigned int lnnpcm_number;

unsigned char EEPROM_10[10];
unsigned char EEPROM_Pro = 0;


unsigned char ui3_mang;


void Seg_Proc()
{
	switch(ui)
	{
		case 0:
			if(ui_1)
			{
				Seg_Buf[0] = 1;
				Seg_Buf[2] = lnnpcm_number/100;
				Seg_Buf[3] = lnnpcm_number/10%10;
				Seg_Buf[4] = lnnpcm_number%10;
			}else
			{
				Seg_Buf[0] = 0;
				Seg_Buf[2] = lnnpcm_Old/100;
				Seg_Buf[3] = lnnpcm_Old/10%10;
				Seg_Buf[4] = lnnpcm_Old%10;
			}
			
			Seg_Buf[1] = 10;

			Seg_Buf[5] = lnnpcm/100;
			Seg_Buf[6] = lnnpcm/10%10;
			Seg_Buf[7] = lnnpcm%10;
			break;
		case 1:
			Seg_Buf[0] = 0;
			Seg_Buf[1] = EEPROM_Pro;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = lnnpcm/100;
			Seg_Buf[6] = lnnpcm/10%10;
			Seg_Buf[7] = lnnpcm%10;
			break;
		case 2:
			Seg_Buf[0] = 1;
			Seg_Buf[1] = 8;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = 10;
			break;
	}
		


}

void wrea_Proc()
{
	lpcm = wrea_Data();
	lnnpcm = (unsigned char)lpcm;
}

void GPIO_Proc()
{
	
}

void Key_Proc()
{

	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	if(Key_Dome==4)
	{
		lnnpcm_Old = lnnpcm;
		wrea_Proc();
		lnnpcm_number = lnnpcm_Old + lnnpcm;
		EEPROM_10[EEPROM_Pro] = lnnpcm;
		EEPROM_Pro++;
		if(EEPROM_Pro>=10)
			EEPROM_Pro = 0;
		EEPROM_Wead(EEPROM_10,0,10);
	}
	if(Key_Dome==7)
	{
		switch(ui)
		{
			case 0:
				ui_1 = !ui_1;
				break;
			case 1:
				
				break;
			case 2:
				
				break;
		}
		
	}
	if(Key_Dome==5)
	{
		if(ui==1)
			ui=0;
		if(ui==0)
			ui=1;
	}
	if(Key_Dome==6)
	{
		if(ui==2)
			ui=0;
		if(ui==0)
			ui=2;
	}
		
	
}

typedef struct 
{
	void(*Tick_fun)(void);
	unsigned long int reat;//间隔时间
	unsigned long int open;//上一次触发时间
} tick_t;

tick_t tick_struc[] = 
{
	{Seg_Proc,20,0},
	{GPIO_Proc,20,0},
	{Key_Proc,20,0}
};

unsigned char tick_num;
void tick_Init()
{
	tick_num = sizeof(tick_struc)/sizeof(tick_t);
}

unsigned long int time_num;
void tick_Proc()
{
	unsigned char i;
	
	for(i=0;i<tick_num;i++)
	{
		time_num = uctick;
		if(tick_struc[i].reat+tick_struc[i].open<=time_num)
		{
			tick_struc[i].open = time_num;
			tick_struc[i].Tick_fun();
		}
	}
	
}

void Timer0_Rountine(void) interrupt 1
{
	
	uctick++;
	
	if(Seg_Por++>=8) Seg_Por = 0;
	if(Seg_Buf[Seg_Por]>20)
		Seg_Loop(Seg_Por,Seg_Buf[Seg_Por]-',',1);
	else Seg_Loop(Seg_Por,Seg_Buf[Seg_Por],0);
	
	Led_Loop(ucled);
}

void main()
{
	
	Timer0_Init();
	tick_Init();
	Init();
	while(1)
	{
		tick_Proc();
	}
}