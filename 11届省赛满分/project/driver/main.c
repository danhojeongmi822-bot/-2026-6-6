#include "main.h"



unsigned long int uwTick;
unsigned long int Tick_Time;
unsigned char Tick_num;
unsigned char ucled[] = {0,0,0,0,0,0,0,0};
unsigned char Seg_Buf[] = {10,10,10,10,10,10,9,4};
unsigned char Seg_Por;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;


unsigned int ADC_5;
unsigned int AD_Can;
unsigned char JI_Shu;
unsigned int AD_Old;
unsigned char ui = 0;
unsigned char EEPROM_AD;
unsigned int f5000ms;
unsigned char Wu_Xiao_number = 0;
unsigned char EEPROM_suo = 5;
bit Led_1_Flag_5s;
bit Over;
unsigned char EEPROM_Jiao;
//unsigned char Key_slow;
//unsigned char Seg_slow;
//unsigned char AD_Slow;

/***********************************************************/
void ADC_Proc()
{

	
	ADC_5 = ((float)ADC_Read(0x43)/51.0f)*100;
	
	
	if((ADC_5<AD_Can && AD_Old>AD_Can))
		JI_Shu++;
	
	
	
	if(ADC_5<AD_Can)
		Led_1_Flag_5s = 1;
	else
	{
		Led_1_Flag_5s = 0;
		f5000ms = 0;
	}
		
		
	if(f5000ms>=5000&&Led_1_Flag_5s)
	{
		f5000ms = 5001;
		ucled[0] = 1;
	}else
	{
//		f5000ms = 0;
		ucled[0] = 0;
//		Led_1_Flag_5s = 0;
	}
		
	
	
	
	AD_Old = ADC_5;
}


void Seg_Proc()
{
//	if(Seg_slow<80)
//		return;
//		Seg_slow = 0;
	switch(ui)
	{
		case 0:
			Seg_Buf[0] = 11;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = ADC_5/100+',';
			Seg_Buf[6] = (ADC_5/10)%10;
			Seg_Buf[7] = ADC_5%10;
			break;
		case 1:
			Seg_Buf[0] = 12;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = AD_Can/100+',';
			Seg_Buf[6] = AD_Can/10%10;
			Seg_Buf[7] = AD_Can%10;
			break;
		case 2:
			Seg_Buf[0] = 13;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = JI_Shu>=10?JI_Shu/10:10;
			Seg_Buf[7] = JI_Shu%10;
			break;
	}
}
void Key_Proc()
{	
//	if(Key_slow<20)
//		return;
//	Key_slow = 0;
	
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	
	switch(Key_Dome)
	{
		case 12:
			Over = 1;
			ui = ++ui%3;
		if(ui==2)
		{
			EEPROM_AD = AD_Can/10;
			EEPROM(&EEPROM_AD,0,1);	
			EEPROM(&EEPROM_suo,8,1);
		}

			break;
		case 13:
			if(ui==2)
			{
				JI_Shu = 0;
				Over = 1;
			}
				
			else
				Wu_Xiao_number++;
			break;
		case 16:
			if(ui==1)
			{
				AD_Can = AD_Can>=500?0:AD_Can+50;
				Over = 1;
			}
				
			else
				Wu_Xiao_number++;
			break;
		case 17:
			if(ui==1)
			{
				AD_Can = AD_Can<=0?500:AD_Can-50;
				Over = 1;
			}
				
			else
				Wu_Xiao_number++;
			break;
	}
	
	if(Over)
	{
		Wu_Xiao_number = 0;
		Over = 0;
	}
		
	
	if(Wu_Xiao_number>=3)
		ucled[2] = 1;
	else
		ucled[2] = 0;
	
}
void GPIO_Proc()
{
	Led_Loop(ucled);
	
	if(JI_Shu%2!=0)
		ucled[1] = 1;
	else
		ucled[1] = 0;
} 
/***************************************************/
typedef struct 
{
	void (*Tick_fun)(void);
	unsigned long int fuck;
	unsigned long int lack;
} Tick_t;
Tick_t Tick_typeble[] = 
{
	{Seg_Proc,80,0},
	{Key_Proc,10,0},
	{GPIO_Proc,1,0},
	{ADC_Proc,80,0}
};
void Tick_Init()
{
	Tick_num = sizeof(Tick_typeble)/sizeof(Tick_t);
}
void Tick_Run()
{
	unsigned char i;
	for(i = 0;i<Tick_num;i++)
	{
		Tick_Time = uwTick;
		if(Tick_Time>=Tick_typeble[i].fuck+Tick_typeble[i].lack)
		{
			Tick_typeble[i].Tick_fun();
			Tick_typeble[i].lack = Tick_Time;
		}
	}
}


//&*****************************************************************
void Timer1_Isp(void) interrupt 3
{
	uwTick++;
	Seg_Por = ++Seg_Por%8;
	if(Seg_Buf[Seg_Por]>20)
		Seg_Loop(Seg_Por,Seg_Buf[Seg_Por]-',',1);
	else
		Seg_Loop(Seg_Por,Seg_Buf[Seg_Por],0);
	
//	Key_slow++;
//	Seg_slow++;
//	AD_Slow++;

	if(Led_1_Flag_5s)
		f5000ms++;

}




//***********************************************************
void main()
{
//	unsigned char temp;
//	EEPROM(&temp,8,1);
//	if(temp==EEPROM_suo)
//	{
		EEPROM_Read(&EEPROM_Jiao,0,1);
		AD_Can = EEPROM_Jiao*10;
//	}

	Tick_Init();
	Init();
	Timer1Init();
	while(1)
	{
		Tick_Run();
//		ADC_Proc();
//		Seg_Proc();
//		Key_Proc();
	}
}