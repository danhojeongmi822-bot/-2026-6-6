#include "GPIO.h"
#include "Key.h"
#include "Seg.h"
#include "Timer.h"
#include "Usart.h"
#include "iic.h"
#include <STC15F2K60S2.H>
#include "stdio.h"
#include "onewire.h"


unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pro;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char Key_Val_num,Key_Dome_num,Key_Up_num,Key_Old_num;

unsigned char ucled[] = {0,0,0,0,0,0,0,0};
unsigned char Seg_Slow;
unsigned char Key_Slow;
unsigned long int uwTick = 3001;

unsigned char ui;
unsigned char Time_Can = 5;
unsigned char Mode_Time = 5;
unsigned int f1000ms;
bit Bi_Sai_Flag;

bit Over_Flag;
bit Tai_Qi;
bit Out4;
bit Out5;
bit Out6;
bit Out7;
unsigned char Over;
unsigned char Tao_Tai;

unsigned int ADC_G_X_100;


void ADC_Proc()
{
	
}


void Key_Proc()
{
	if(Key_Slow<=20)
		return;
	Key_Slow = 0;
	ADC_G_X_100 = (float)ADC_Read(0x41)/51.0f*100.0f;

	
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	Key_Val_num = Key_Get_num();
	Key_Dome_num = Key_Val_num&(Key_Val_num^Key_Old_num);
	Key_Up_num = ~Key_Val_num&(Key_Val_num^Key_Old_num);
	Key_Old_num = Key_Val_num;
	
//	
//	Seg_Buf[0] = Key_Val/10;
//	Seg_Buf[1] = Key_Val%10;
//	
//	
	
	if(Key_Val==22&&!Bi_Sai_Flag)
	{
		Mode_Time = Time_Can;
		Bi_Sai_Flag = 1;	
		ui = 1;
	}

	
	
//	1111 1111 1111			
//	1110 1101 1011
//	1110 1101 1011
	
//	if(Bi_Sai_Flag)
//	{
//	}
	
//	1111 1111 1111
//	1010 1001 1010
////	1010 1001 1010
//	
//	1110 & 1111 = 1110
//	1101 & 1111 = 1101
	
	
	if(ui==1)
	{
		
		if(Out4)
			Key_Val+=4;
		if(Out5)
			Key_Val+=5;
		if(Out6)
			Key_Val+=6;
		if(Out7)
			Key_Val+=7;
		
		if(Key_Val==18)
		{
			Out4 = 1;
//			ucled[0] = 1;
		}
				
		if(Key_Val==17)
		{
			Out5 = 1;
//			ucled[1] = 1;
		}
		if(Key_Val==16)
		{
			Out6 = 1;
//			ucled[2] = 1;
			
		}
		if(Key_Val==15)
		{
			Out7 = 1;
//			ucled[3] = 1;
		}
			
		if(Out4||Out5||Out6||Out7)
		{
			Over_Flag = 1;
			ui = 2;
			f1000ms = 0;
		}
	}
	

	if(ui == 2)
	{
		if(Out4)
			Tao_Tai = 4;
		else if(Out5)
			Tao_Tai = 5;
		else if(Out6)
			Tao_Tai = 6;
		else if(Out7)
			Tao_Tai = 7;
		
		Out4 = Out5 = Out6 = Out7 = 0;
		
		if(Over_Flag)
		{
		}
		if(Key_Val==0)
			Tai_Qi = 1;
		if(Key_Val!=0&&Tai_Qi)
		{
			ui = 0;
			Tai_Qi = 0;
			Bi_Sai_Flag = 0;
			Mode_Time = Time_Can;
		}

	}
	

	
	if(ui==0&&ADC_G_X_100<=120)
		ui = 3;
	if(ui==3&&ADC_G_X_100>120)
		ui = 0;
	
	if(ui==3&&Key_Dome==6)
	{
		Time_Can = Time_Can<=0 ? 0 :Time_Can - 1; 
	
		
	}

	if(ui==3&&Key_Dome==7)
	{
		Time_Can = Time_Can>=99 ? 99 :Time_Can + 1; 
	}
		
	
}


void Seg_Proc()
{
	if(Seg_Slow<=200)
		return;
	Seg_Slow = 0;

	
	
	
	
	switch(ui)
	{
		case 0:
			Seg_Buf[0] = 11;//H
			Seg_Buf[1] = 12;//E
			Seg_Buf[2] = 13;//L
			Seg_Buf[3] = 13;//L
			Seg_Buf[4] = 0;//0
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = 10;

			break;
		case 1://比赛界面
			Seg_Buf[0] = 15;//A
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = Mode_Time/10;
			Seg_Buf[7] = Mode_Time%10;
		
		
			break;
		case 2://结算界面
			Seg_Buf[0] = 12;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			if(Tao_Tai==0&&Mode_Time==0)
			{
				Seg_Buf[6] = 12;
				Seg_Buf[7] = 12;
				
			}else
			{
				Seg_Buf[6] = Tao_Tai/10;
				Seg_Buf[7] = Tao_Tai%10;				
			}

		
			break;
		case 3:
			Seg_Buf[0] = 14;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = Time_Can/10;
			Seg_Buf[7] = Time_Can%10;
		
			break;
	}
	
	
}
void GPIO_Proc()
{
	ucled[0] = (ui==0);
	ucled[1] = (ui==3);
	ucled[2] = (ui==1);
	ucled[3] = (ui==2);
}



void Timer1_Isr(void) interrupt 3
{
	Key_Slow++;
	Seg_Slow++;
	uwTick++;
	Led_Loop(ucled);
	
	Seg_Pro = ++Seg_Pro%8;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);



	
	if(Mode_Time==0)
	{
		Over_Flag = 1;
		ui = 2; 
		
	}
	
	if(ui==1)
	{
		if(++f1000ms>=1000)
		{
			f1000ms = 0;
			Mode_Time--;

			
		}
	}

	
}

void Uart1_Isr(void) interrupt 4
{
	if (TI)				//检测串口1发送中断
	{
		TI = 0;			//清除串口1发送中断请求位
	}
	if (RI)				//检测串口1接收中断
	{
		RI = 0;			//清除串口1接收中断请求位
	}
}


void main()	
{

	Init();
	Uart1_Init();
	Timer0_Init();
	Timer1_Init();
	
	while(1)
	{
		Key_Proc();
		Seg_Proc();
		GPIO_Proc();
		
	}
}