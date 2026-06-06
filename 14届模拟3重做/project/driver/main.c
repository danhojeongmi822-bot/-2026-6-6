#include "main.h"



unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_pro;
unsigned char Seg_Slow;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char Key_Slow;
unsigned char ucled[] = {0,0,0,0,0,0,0,0};
unsigned char T_Slow;

unsigned char Uart_Buf[10] = {0};
unsigned char Uart_Pro;
unsigned char Rx_Flag;
unsigned char Rx_Tick;

unsigned char ui;
float T;
unsigned int ADC_5_X100;
unsigned int Rong_yang;


void T_ADC_Proc()
{
	if(T_Slow<=250)
		return;
	T_Slow = 0;
	
	ADC_5_X100 = (float)ADC_Read(0x43)/51.0f*100.0f;
	
	Rong_yang = 2 * ADC_5_X100;
	
	
	
	
	
	
	T = DS18B20_Read();
	
	printf("Over");

}
void Seg_Proc()
{
	if(Seg_Slow<=80)
		return;
	Seg_Slow = 0;
	
	
	switch(ui)
	{
		case 0:
			Seg_Buf[0] = 11;
			Seg_Buf[1] = 1;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = (unsigned char)T/10;
			Seg_Buf[6] = (unsigned char)T%10+',';
			Seg_Buf[7] = (unsigned char)(T*10)%10;
			break;
		case 1:
			Seg_Buf[0] = 11;
			Seg_Buf[1] = 1;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = Rong_yang<1000 ? 10 : Rong_yang/1000;
			Seg_Buf[5] = Rong_yang<100 ? 0+',' : Rong_yang/100%10+',';
//			Seg_Buf[4] = Rong_yang/1000%10;
//			Seg_Buf[5] = Rong_yang/100%10;
			Seg_Buf[6] = Rong_yang/10%10;
			Seg_Buf[7] = Rong_yang%10;
		
			break;
	}


}
void Key_Prco()
{
	if(Key_Slow<=20)
		return ;
	Key_Slow = 0;
	
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;


	
	switch(Key_Dome)
	{
		case 4:
			break;
		case 5:
			ui = ++ui%2;
			
		
		
			break;
	}

}
void GPIO_Proc()
{
}
void Uart_Proc()
{
	if(Uart_Pro==0)
		return;
	if(Rx_Tick>=10)
	{
		Rx_Tick = 0;
		Rx_Flag = 0;
		//处理函数
		memset(Uart_Buf,0,Uart_Pro);
		Uart_Pro = 0;
	}
}

void Timer_Isp(void) interrupt 3
{
	Seg_Slow++;
	Key_Slow++;
	T_Slow++;
	Led_Loop(ucled);
	Seg_pro = ++Seg_pro%8;
	if(Seg_pro>20)
		Seg_Loop(Seg_pro,Seg_Buf[Seg_pro]-',',1);
	else
		Seg_Loop(Seg_pro,Seg_Buf[Seg_pro],0);
	
	
	if(Rx_Flag)
		Rx_Tick++;

}
void Uart() interrupt 4
{
	
    if (RI)
	{
		
		Rx_Flag = 1;
		Rx_Tick = 0;
		Uart_Buf[Uart_Pro++] = SBUF;
        RI = 0;
		
		
		if(Uart_Pro>10)
		{
			Uart_Pro = 0;
			memset(Uart_Buf,0,10);
		}
	}
}


void main()
{
	Init();
	UartInit();
	Timer1Init();
	while(1)
	{
		Seg_Proc();
		Key_Prco();
		GPIO_Proc();
		T_ADC_Proc();
	}
}