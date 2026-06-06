#include <STC15F2K60S2.H>
#include "Init.h"
#include "GPIO.h"
#include "Seg.h"
#include "Key.h"
#include "Timer.h"

/*底层变量声明*/
//LED状态变量
unsigned char ucled[8] = {0,0,0,0,0,0,0,0};
//按键状态变量
unsigned char Key_Val,Key_Old,Key_Dome,Key_UP;
unsigned char Key_Slow;//按键减速
//数码管显示变量
unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Por = 0;
unsigned char Seg_Slow = 0;
//
void Timer0_Isr(void) interrupt 1
{
	Key_Slow++;
	Seg_Slow++;

	//数码管处理
	if(Seg_Buf[Seg_Por]>20)	Seg_Loop(Seg_Por,Seg_Buf[Seg_Por],1);
	else Seg_Loop(Seg_Por,Seg_Buf[Seg_Por],0);
	Seg_Por++;
	if(Seg_Por>=8) Seg_Por = 0;

//Led 扫描
	Led_Loop(ucled);
}

/*按键处理函数*/
void Key_Proc()
{
	if(Key_Slow<=20) return;
	Key_Slow = 0;

	Key_Val = Key_Get();
	Key_Dome = Key_Val & (Key_Val ^ Key_Old);
	Key_UP = ~Key_Val & (Key_Val ^ Key_Old);
	Key_Old = Key_Val;
}

/*数码管处理函数*/
void Seg_Proc()
{
	if(Seg_Slow<=20) return;
	Seg_Slow = 0;


}

void main()
{


	Init();
	Timer0_Init();		//1毫秒@12.000MHz

	while(1)
	{
		Seg_Proc();
		Key_Proc();
	}
}