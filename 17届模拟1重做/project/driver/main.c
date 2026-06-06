#include <STC15F2K60S2.H>
#include "GPIO.h"
#include "Key.h"
#include "Timer.h"
#include "wear.h"
#include "Seg.h"
#include "ds1302.h"


typedef struct
{
	unsigned char a;
	unsigned char b;
	unsigned char c;
} Rtc_t;

Rtc_t Rtc_typedef[3];
unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pro;
unsigned char Seg_Slow;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char Key_Slow;
unsigned char ucled[] = {1,0,1,0,0,0,0,0};
unsigned char wear_Slow;
unsigned char Get_wear;
unsigned char ui;
unsigned char ucrtc[] = {23,59,50};
unsigned char ucrtc_new[3];
unsigned char ui_can;
unsigned char Lin_Rtc;



bit Rtc_Flag;
bit eabor_Flag;
bit Xiao_Chu;
void Seg_Proc()
{
	if(Seg_Slow<=80)
		return;
	Seg_Slow = 0;
	
	
	switch(ui)
	{
		case 0:
			Seg_Buf[0] = 11;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = Get_wear<100 ? 10  : Get_wear/100;
			Seg_Buf[6] = Get_wear<10  ? 10   : Get_wear/10%10;
			Seg_Buf[7] = Get_wear%10;
			break;
		case 1:
			Seg_Buf[0] = ucrtc[0]/10;
			Seg_Buf[1] = ucrtc[0]%10;
			Seg_Buf[2] = 13;
			Seg_Buf[3] = ucrtc[1]/10;
			Seg_Buf[4] = ucrtc[1]%10;
			Seg_Buf[5] = 13;
			Seg_Buf[6] = ucrtc[2]/10;
			Seg_Buf[7] = ucrtc[2]%10;
		
			break;
		case 2:
	
			Seg_Buf[0] = 12;
			Seg_Buf[1] = Lin_Rtc+1;
			Seg_Buf[2] = Rtc_typedef[Lin_Rtc].a==99 ? 13 : Rtc_typedef[Lin_Rtc].a/10;
			Seg_Buf[3] = Rtc_typedef[Lin_Rtc].a==99 ? 13 : Rtc_typedef[Lin_Rtc].a%10;
			Seg_Buf[4] = Rtc_typedef[Lin_Rtc].b==99 ? 13 : Rtc_typedef[Lin_Rtc].b/10;
			Seg_Buf[5] = Rtc_typedef[Lin_Rtc].b==99 ? 13 : Rtc_typedef[Lin_Rtc].b%10;
			Seg_Buf[6] = Rtc_typedef[Lin_Rtc].c==99 ? 13 : Rtc_typedef[Lin_Rtc].c/10;
			Seg_Buf[7] = Rtc_typedef[Lin_Rtc].c==99 ? 13 : Rtc_typedef[Lin_Rtc].c%10;
			break;
	}


}
void Key_Proc()
{
	if(Key_Slow<=10)
		return;
	Key_Slow = 0;
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	switch(Key_Dome)
	{
		case 4:
			ui = ++ui%3;
			Lin_Rtc = 0;
			break;
		case 5:
			if(ui==2)
				Lin_Rtc = ++Lin_Rtc%3;
			
			break;
		case 8:
			if(ui==2)
			{
				Rtc_typedef[2].a = 99;
				Rtc_typedef[2].b = 99;
				Rtc_typedef[2].c = 99;
				Rtc_typedef[1].a = 99;
				Rtc_typedef[1].b = 99;
				Rtc_typedef[1].c = 99;
				Rtc_typedef[0].a = 99;
				Rtc_typedef[0].b = 99;
				Rtc_typedef[0].c = 99;
			}
			break;
		case 9:
			Xiao_Chu = 1;
//		ucled[7] = 1;
			break;
	}
	
}
void GPIO_Proc()
{
	if(Get_wear<30&&!Xiao_Chu)
		eabor_Flag = 1;
	else
		eabor_Flag = 0;
	
	if(eabor_Flag&&!Xiao_Chu)
		Enabor(1);
	else
	{
		eabor_Flag = 0;
		Enabor(0);
		
	}
	
	
	ucled[0] = (ui==0);
	ucled[1] = (ui==1);
	ucled[2] = (ui==2);
}
void Wear_Proc()
{
	unsigned char wear_Old;
	if(wear_Slow<=200)
		return;
	wear_Slow = 0;
	
	ds1302_Read(ucrtc);
	wear_Old = Get_wear;
	Get_wear = wear_Read();
	
	if(Get_wear<30&&!Rtc_Flag)
	{
		ds1302_Read(ucrtc_new);
		Rtc_Flag = 1;
		Rtc_typedef[2].a = Rtc_typedef[1].a;
		Rtc_typedef[2].b = Rtc_typedef[1].b;
		Rtc_typedef[2].c = Rtc_typedef[1].c;
		Rtc_typedef[1].a = Rtc_typedef[0].a;
		Rtc_typedef[1].b = Rtc_typedef[0].b;
		Rtc_typedef[1].c = Rtc_typedef[0].c;
		Rtc_typedef[0].a = ucrtc_new[0];
		Rtc_typedef[0].b = ucrtc_new[1];
		Rtc_typedef[0].c = ucrtc_new[2];
	}
	if(wear_Old<30&&Get_wear>=30)
	{
		Rtc_Flag = 0;
		Xiao_Chu = 0;
	}
	
	
}

void Timer1_Isr(void) interrupt 3
{
	wear_Slow++;
	Key_Slow++;
	Seg_Slow++;
	Seg_Pro = ++Seg_Pro%8;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	Led_Loop(ucled);
}

void main()
{
	Init();
	ds1302_wear(ucrtc);
		Rtc_typedef[2].a = 99;
		Rtc_typedef[2].b = 99;
		Rtc_typedef[2].c = 99;
		Rtc_typedef[1].a = 99;
		Rtc_typedef[1].b = 99;
		Rtc_typedef[1].c = 99;
		Rtc_typedef[0].a = 99;
		Rtc_typedef[0].b = 99;
		Rtc_typedef[0].c = 99;
	Timer1_Init();
	while(1)
	{
		Wear_Proc();
		GPIO_Proc();
		Key_Proc();
		Seg_Proc();
	}
}

