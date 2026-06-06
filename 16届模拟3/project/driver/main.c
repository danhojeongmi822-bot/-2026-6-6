#include "main.h"

unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pro;
unsigned char Seg_Slow;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char Key_Slow;
unsigned char ucled[] = {0,0,0,0,0,0,0,0,0};
unsigned char ui;
unsigned char ADC_Slow;


unsigned int ADC_5_X100;
unsigned char shidu;	
unsigned char shidu_can = 50;

unsigned int Timer_jiange = 3000;
unsigned int Jishi_Timer = 0;

	bit Over = 0;

bit Ennabo = 0;
bit Relay_On = 0;

bit Flag_new = 0;


bit Over_Old;
void ADC_Proc()
{
	
	if(ADC_Slow<=100)
		return;
	ADC_Slow = 0;
	
	ADC_5_X100 = (float)ADC_Read(0x43) / 51.0f * 100.0f;
	
	if(ADC_5_X100<=100)
		shidu = 10;
	else if(ADC_5_X100>=400)
		shidu = 90;
	else
//		shidu = 80.0f/300.0f*(float)ADC_5_X100+90.0f*300.0f/80.0f/400.0f;
//		shidu = (4.0f/15.0f) * (float)ADC_5_X100 - 130.0f/3.0f;	
		shidu = 10.0f + (80.0f / 300.0f) * ((float)ADC_5_X100 - 100.0f);	
	
	if(Ennabo)
	{
//		if(Over)
//		{
//			Relay(1);
//			Over = 1;
//		}
		
		
		if(shidu<shidu_can)
		{
			Flag_new = 1;
		}
			
		

//			Relay(0);	

	}


		if(Flag_new&&Over)
		{
			Relay(1);
			if(Jishi_Timer>=Timer_jiange)
			{
				Jishi_Timer = 0;
				Flag_new = 0;
				Relay(0);
				Over = 0;
			}
			
		}
	

}
void Seg_Proc()
{
	if(Seg_Slow<=80)
		return;
	Seg_Slow = 0; 
	
	
	switch(ui)
	{
		case 0:
		Seg_Buf[ 0 ] = 11;
		Seg_Buf[ 1 ] = 10;
		Seg_Buf[ 2 ] = 10;
		Seg_Buf[ 3 ] = 10;
		Seg_Buf[ 4 ] = 10;
		Seg_Buf[ 5 ] = 10;
		Seg_Buf[ 6 ] = shidu/10;
		Seg_Buf[ 7 ] = shidu%10;

			break;
		case 1:
		Seg_Buf[ 0 ] = 12;
		Seg_Buf[ 1 ] = 10;
		Seg_Buf[ 2 ] = 10;
		Seg_Buf[ 3 ] = 10;
		Seg_Buf[ 4 ] = 10;
		Seg_Buf[ 5 ] = 10;
		Seg_Buf[ 6 ] = shidu_can/10;
		Seg_Buf[ 7 ] = shidu_can%10;
			break;
		case 2:
		Seg_Buf[ 0 ] = 13;
		Seg_Buf[ 1 ] = 10;
		Seg_Buf[ 2 ] = 10;
		Seg_Buf[ 3 ] = 10;
		Seg_Buf[ 4 ] = 10;
		Seg_Buf[ 5 ] = 10;
		Seg_Buf[ 6 ] = Timer_jiange/1000>=10?(Timer_jiange/1000)/10:10;
		Seg_Buf[ 7 ] = (Timer_jiange/1000)%10;
			break;
	}
}
	
void Key_Prco()
{
	
	
	if(Key_Slow<=20)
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
			
		
			Ennabo = !Ennabo;
//		if(!Over_Old && Ennabo)
			Over = 1;
		Flag_new = 0;
//		Over_Old = Ennabo;
		
		
			break;
		case 8:
			if(ui==2)
				Timer_jiange = Timer_jiange<=1000 ? 10000 : Timer_jiange-1000;
			if(ui==1)
				shidu_can = shidu_can<=30 ? 90 :shidu_can-5;
			break;
		case 9:
			if(ui==2)
				Timer_jiange = Timer_jiange>=10000 ? 1000 : Timer_jiange+1000;
			if(ui==1)
				shidu_can = shidu_can>=90 ? 30 : shidu_can+5;
			break;
	}
	
}
void GPIO_Proc()
{
	ucled[0] = (ui==0);
	ucled[1] = (ui==1);
	ucled[2] = (ui==2);
	ucled[7] = Ennabo;
//	ucled[5] = Over;
}

void Timer1_Isp(void) interrupt 3
{
	Seg_Slow++;
	Key_Slow++;
	ADC_Slow++;
	Led_Loop(ucled);
	Seg_Pro = ++Seg_Pro%8;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	

	if(Flag_new&&Over)
		Jishi_Timer++;
}
void main()
{
	Init();
	Timer1Init();
	while(1)
	{
		Seg_Proc();
		Key_Prco();
		GPIO_Proc();
		ADC_Proc();
	}
	
}