#include <STC15F2K60S2.H>
#include "GPIO.h"
#include "Key.h"
#include "Seg.h"
#include "Timer.h"
#include "wear.h"
#include "iic.h"
#include "onewire.h"
//#include "string.h"




unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pro;
unsigned char Seg_Slow;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char Key_Slow;
unsigned char ucled[] = {0,0,0,0,0,0,0,0};

unsigned char comt_Zankong;
unsigned char pwil;

unsigned char Rx_Flag;
unsigned char Rx_Time;
unsigned char Rx_Buf[] = {};
unsigned char Rx_lin;


void Key_Proc()
{
	if(Key_Slow<=10)
		return;
	Key_Slow = 0;
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	if(Key_Dome==4)
		comt_Zankong = ++comt_Zankong%10;
	

	
}
void Seg_Proc()
{
	if(Seg_Slow<=80)
		return;
	Seg_Slow = 0;

}

void GPIO_Proc()
{

	
}

void wear_Proc()
{

	
}

void Timer1_Isr(void) interrupt 3
{
		Led_Loop(ucled);

		if(++pwil >= 10)
		pwil = 0;
	if(pwil < comt_Zankong)
		ucled[1] = 1;
	else
		ucled[1] = 0;
}

void Timer0_Isr(void) interrupt 1
{
	Key_Slow++;
	Seg_Slow++;
	
	Seg_Pro = ++Seg_Pro%8;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);

	


}
void main()
{
	
	Init();
	Timer0_Init();
	Timer1_Init();
	
	while(1)
	{
		Key_Proc();
		Seg_Proc();
		GPIO_Proc();
		wear_Proc();
	}
}