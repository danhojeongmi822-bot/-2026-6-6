#include <STC15F2K60S2.H>
#include "Key.h"
#include "Seg.h"
#include "Timer.h"
#include "Init.h"



unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};//数码管缓存数组
unsigned char Seg_Pro;//数码管扫描索引
unsigned char Seg_Slow;//数码管减速变量
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;//按键扫描
unsigned char Key_Slow;//按键减速


unsigned char num_ber[4] = {0,0,0,0};//两个数
unsigned char num_intur = 0;//索引
unsigned char Bi_Jiao = 10;//比较位


void Seg_Proc()
{
	if(Seg_Slow<=20) return;
	Seg_Slow = 0;//数码管减速
	
	Seg_Buf[0] = num_ber[0];
	Seg_Buf[1] = num_ber[1];
	Seg_Buf[2] = 10;
	Seg_Buf[3] = num_ber[2];
	Seg_Buf[4] = num_ber[3];
	Seg_Buf[5] = 10;
	Seg_Buf[6] = 10;
	Seg_Buf[7] = Bi_Jiao;

	
	
}

void Key_Proc()
{
	if(Key_Slow<=20) return;
	Key_Slow = 0;//按键减速&&消抖
	
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	if(Key_Dome>=100&&Key_Dome<110&&num_intur<=3)//100~109在底层修改Key底层返回值
	{
		num_ber[num_intur] = Key_Dome%10;
		num_intur++;
	}
	
	if(Key_Dome==17)
		if(num_ber[0]*10+num_ber[1]>num_ber[2]*10+num_ber[3])
		{
			Bi_Jiao = 1;
		}else
		Bi_Jiao = 0;
		
	if(Key_Dome==13)
	{
		num_ber[0] = num_ber[1] = num_ber[2] = num_ber[3] = 0;
		num_intur = 0;
		Bi_Jiao = 10;
	}
		
	
}

void Timer0_Isr(void) interrupt 1
{
	Key_Slow++;
	Seg_Slow++;
	
	
	if(++Seg_Pro>=20)
		Seg_Pro = 0;//数码管索引
	
	Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);//数码管扫描
	
	
	
}


void main()
{
	Init();//系统初始化
	Timer0Init();
	
	while(1)
	{
		Key_Proc();
		Seg_Proc();
		
	}
}