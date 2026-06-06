#include <STC15F2K60S2.H>
#include "GPIO.h"
#include "Key.h"
#include "onewire.h"
#include "Seg.h"
#include "Timer.h"
#include "ds1302.h"
#include "iic.h"
#include "stdio.h"


extern char putchar (char ch)
{
	SBUF = ch;
	while(TI==0);
	TI = 0;
	return ch;
}
/*
按键4 按键 5长按5s点亮led[0]
按键8双击点亮led【1】；
按键9长按2s松开点亮led【2】


最后敲一次EEPROM和串口 回家睡觉 2026年省赛最后一敲

*/






unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pro;
unsigned char Seg_Slow;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char Key_Slow;
unsigned char ucled[] = {0,0,0,0,0,0,1,1};

unsigned char ucrtc[3] = {13,3,5};

float T;
unsigned int NE555;
unsigned int NE555_f1000ms;

unsigned char ADC_num;

unsigned char Shi_Du;
bit Wuxiao_Flag;
unsigned char ui;
unsigned char ui_can;

unsigned char T_can = 30;


unsigned int f3000ms;
unsigned char AD_Guang_new;
unsigned char AD_Guang_Old;
bit Hui_Over;
unsigned char ui_Buf;

unsigned char T_cai;
unsigned char Shidu_cai;

bit Flag_45;
bit Flag_8;
unsigned char ConKey_8;
unsigned int f100ms;


bit Rx_Flag;
unsigned char Rx_Buf[10] = {0,0,0,0,0,0,0,0,0,0,0};
unsigned char Rx_lindex;
unsigned char Rx_time;



void Uart_Proc()
{
	if(Rx_lindex==0)
		return;
	if(Rx_time>10)
	{
		Rx_Flag = 0;
		Rx_time = 0;
		//处理Buf 使用sscanf strcmp
		memset(Rx_Buf,0,Rx_lindex);
		Rx_lindex = 0;
		
	}
}

void Uart_Ins(void) inytrring 4
{
	if(RI==1)
	{
		
		Rx_Flag = 1;
		Rx_time = 0;
		Rx_Buf[Rx_lindex++] = SBUF;
		RI = 0;
		
		if(Rx_lindex>10)
		{
			Rx_lindex = 0;
			memset(Rx_Buf,0,10);
		}
	}
	
	
	
}




void Key_Proc()
{
	if(Key_Slow<10)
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
			break;
		case 5:
			if(ui==1)
				ui_can = ++ui_can%3;
			break;
		
	}
	/*****************************************/
	
	if(Key_Old==45)
	{
		Flag_45 = 1;
		ucled[1] = 1;
		
	}
	if(Key_Up==45)
	{
		Flag_45 = 0;
		if(f3000ms>=3000)
		{
			ucled[1] = ucled[1];
		}else
		{
			ucled[2] = ucled[2];
		}
		f3000ms = 0;
		
	}
	if(Key_Dome==8)
	{
		Flag_8 = 1;
		ConKey_8++;
//		ucled[2] = 1;
		f100ms = 0;
	}
	if(f100ms>300)
	{
		if(ConKey_8==2)
			ucled[3] = 1;
		
		f100ms = 0;
		Flag_8 = 0;
		ConKey_8 = 0;		
		
		

	}
//	if(Key_Up==8)
//	{
//		if(ConKey_8==2)
//		{
//			ConKey_8 = 0;
//			Flag_8 = 0;
//			
//		}
//		f100ms = 0;
//	}
//	
		

}
void Seg_Proc()
{
	
	
	if(Seg_Slow<=100)
		return;
	Seg_Slow = 0;
	T = DS18B20_Read();
//	ADC_num = ADC_Read(0x43);
	Ds1302_Read(ucrtc);
	AD_Guang_new = ADC_Read(0x43);
	
	
	
	
	
	
	if(NE555>=10&&NE555<=90)
	{
		Shi_Du = (10.0f-(10.0f/9.0f))/200.0f * (float) NE555 + (10.0f/9.0f);
		Wuxiao_Flag = 0;
	}
	else 
		Wuxiao_Flag = 1;
	
	
	switch(ui)
	{
		case 0: //时间界面
			Seg_Buf[0] = ucrtc[0]/10;
			Seg_Buf[1] = ucrtc[0]%10;
			Seg_Buf[2] = 11;
			Seg_Buf[3] = ucrtc[1]/10;
			Seg_Buf[4] = ucrtc[1]%10;
			Seg_Buf[5] = 11;
			Seg_Buf[6] = ucrtc[2]/10;
			Seg_Buf[7] = ucrtc[2]%10;
		
		
		
			break;
		case 1://回显界面
			switch(ui_can)
			{
				case 0://温度回显
			Seg_Buf[0] = 16;//C
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = 10;
					break;
				case 1://湿度回显
			Seg_Buf[0] = 12;//H
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = 10;
					break;
				case 2://时间回显
			Seg_Buf[0] = 13;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = 10;
					break;
			}

		
			break;
		case 2:// 参数界面
			Seg_Buf[0] = 14; //P
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = T_can/10;
			Seg_Buf[7] = T_can%10;
		
			break;
		
	}
/*******************回显处理逻辑处理************************/
	if(AD_Guang_new<120&&AD_Guang_Old>120&&!Hui_Over)
	{
		Hui_Over = 1;
		ui_Buf = ui;
		ui = 4;
		
		
	}

	if(f3000ms>=3000)
	{
		Hui_Over = 0;
		ui = ui_Buf;
		T_cai = DS18B20_Read();
		Shidu_cai = Shi_Du;
		f3000ms = 0;
	}
	
	
	AD_Guang_Old = AD_Guang_new;
	
}


	

void Timer1_Isr(void) interrupt 3
{
	Seg_Slow++;
	Key_Slow++;
	
	Seg_Pro = ++Seg_Pro%8;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	Led_Loop(ucled);
	
	if(++NE555_f1000ms>1000)
	{
		NE555_f1000ms = 0;
		NE555 = (TH0<<8|TL0);
		TH0 = TL0 = 0;
	}
	
	if(Hui_Over)
		f3000ms++;
	
	if(Flag_45)
		f3000ms++;
	if(f3000ms>3000)
		f3000ms = 3001;
	
	if(Flag_8)
	{
		if(++f100ms>=300)
			f100ms = 302;		
	}else
	f100ms = 0;


}
void main()
{
	
	Init();
	Ds1302_wear(ucrtc);
	Timer0_Init();
	Timer1_Init();
	
	while(1)
	{
		Key_Proc();
		Seg_Proc();
		
	}
}