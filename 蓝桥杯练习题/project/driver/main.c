#include "GPIO.h"
#include "Key.h"
#include "Seg.h"
#include "Timer.h"
#include "Usart.h"
#include "iic.h"
#include <STC15F2K60S2.H>
#include "stdio.h"
#include "onewire.h"
#include "string.h"
unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pro;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char ucled[] = {0,0,0,0,0,0,0,0};
unsigned char Seg_Slow;
unsigned char Key_Slow;
unsigned char Rx_Buf[10] = {0};
unsigned char Rx_Pro;
unsigned char Rx_Time;
unsigned char Rx_Flag;




unsigned char EEPORM_Jilu = 0;
float T;
unsigned  int T_X100;

/*
按键4控制led1闪烁5S
按键5控制led2闪烁5s
按键6可以立即停止led4闪烁
闪烁间隔为200ms
*/



bit Led1_Flag;
bit L4_Flag_shan;
bit Led2_Flag;
bit L5_Flag_shan;


unsigned char f200ms_4;
unsigned char f200ms_5;
unsigned int f5000ms_L4;
unsigned int f5000ms_L5;


unsigned char f200ms;
unsigned int f1000ms;
unsigned int Pin_Lv;



void Key_Proc()
{
	if(Key_Slow<=20)
		return;
	Key_Slow = 0;
	
	
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
//	if(Key_Dome==4)
//		L4_Flag_shan = 1;
//	if(Key_Dome==5)
//		L5_Flag_shan = 1;
//	if(Key_Dome==8)
//		L4_Flag_shan = 0;
	
	if(Key_Dome==4)
	{
		printf ("Temp:%d.%d%d\r\n",T_X100/100,T_X100/10%10,T_X100%10);
		printf ("Temp:%bu.%bu%bu\r\n",(unsigned char)T,(unsigned char)(T*10)%10,(unsigned char)(T*100)%10);
	}
}
void Seg_Proc()
{
	if(Seg_Slow<=200)
		return;
	Seg_Slow = 0;
	T = DS18B20_Read();
	T_X100 = (DS18B20_Read()*100.0f);
	
	Seg_Buf[0] = 10;
	Seg_Buf[1] = 10;
	Seg_Buf[2] = 10;
	Seg_Buf[3] = Pin_Lv/10000%10;
	Seg_Buf[4] = Pin_Lv/1000%10;
	Seg_Buf[5] = Pin_Lv/100%10;
	Seg_Buf[6] = Pin_Lv/10%10;
	Seg_Buf[7] = Pin_Lv%10;

	DAC_Wear(3.0f*51.0f);
}
void GPIO_Proc()
{
	ucled[1] = Led1_Flag;

}
void Uart_Proc()
{
	if(Rx_Pro==0)
		return;
	
	if(Rx_Time>=10)
	{
		Rx_Flag = 0;
		Rx_Time = 0;
		//对缓存Buf进行处理
		if(strcmp(Rx_Buf,"1")==0)
			ucled[7] = 1;
		memset(Rx_Buf,0,Rx_Pro);
		Rx_Pro = 0;
	}
}



void Timer1_Isr(void) interrupt 3
{
	Key_Slow++;
	Seg_Slow++;
	Led_Loop(ucled);
	
	Seg_Pro = ++Seg_Pro%8;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);

	
	
	if(L4_Flag_shan)
	{
		if(++f5000ms_L4<5000)
		{
			if(++f200ms_4>=200)
			{
				Led1_Flag = !Led1_Flag;
				f200ms_4 = 0;
			}
				
		}else
		{
			f5000ms_L4 = 0;
			L4_Flag_shan = 0;
			Led1_Flag = 0;
		}
	}else
	{
		f5000ms_L4 = 0;
		Led1_Flag = 0;
	}
	if(Rx_Flag)
		Rx_Time++;
	
	
	if(++f1000ms>=1000)
	{
		Pin_Lv = TH0<<8|TL0;
		f1000ms = 0;
		TH0 = TL0 = 0;
	}
}



void Uart1_Isr(void) interrupt 4
{

	if (RI)				//检测串口1接收中断
	{
		Rx_Flag = 1;
		Rx_Time = 0;
		Rx_Buf[Rx_Pro++] = SBUF;
		RI = 0;			//清除串口1接收中断请求位
		
		if(Rx_Pro>10)
		{
			memset(Rx_Buf,0,10);
			Rx_Pro = 0;
			
		}
	}
}


void main()	
{
//	EEPROM_Read(&EEPORM_Jilu,0,1);
//	EEPORM_Jilu++;
//	EEPROM_Wiera(&EEPORM_Jilu,0,1);
	Init();
	Uart1_Init();
	Timer0_Init();
	Timer1_Init();
	
	while(1)
	{
		Key_Proc();
		Seg_Proc();
		GPIO_Proc();
		Uart_Proc();
	}
}