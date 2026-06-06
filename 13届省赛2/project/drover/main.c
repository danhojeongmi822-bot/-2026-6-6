#include "main.h"


/*************************************/
idata unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pro;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char ucled[] = {0,0,0,0,0,0,0,0};


idata unsigned long int uwTick;
idata unsigned long int Tick_time;
unsigned char Tick_num;


unsigned int ADC_Val_100X;

unsigned char ui;
unsigned int AD_Can_high = 450;
unsigned int AD_Can_Low = 50;

unsigned int AD_Can_high_new = 450;
unsigned int AD_Can_Low_new = 50;

unsigned int Wery_CM;

unsigned char f100ms;
bit f100ms_t;

bit can_ui = 0;
bit lianxv_Wear = 1;

/*************************************/
void Wear_Proc()
{
	Wery_CM = wery_Read();
	
	if(ADC_Val_100X>=AD_Can_high_new||ADC_Val_100X<=AD_Can_Low_new)
		lianxv_Wear = 0;
	else lianxv_Wear = 1;
	
	if(!lianxv_Wear)
		DAC_Sand(0);
	else
		if(Wery_CM<=20)
			DAC_Sand(1.0*51.0f);
	else
		if(Wery_CM>=80)
			DAC_Sand(5.0*51.0f);
	else
		if(Wery_CM>20&&Wery_CM<80)
			DAC_Sand((1.0f + 4.0f / 60.0f * ((float)Wery_CM - 20.0f))*51.0f);
			
	
}



void PCF8591_Proc()
{
	ADC_Val_100X = (float)PCF_ADC_Read(0x43)/51.0f*100.0f;
	
}


void Key_Proc()
{
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;

	if(Key_Dome==4)
		ui++;
	if(ui>2)
		ui = 0;
	
	if(can_ui==0)//上限设置
	{
		if(Key_Dome==6)
		{
			AD_Can_high = AD_Can_high >= 500 ? 50 : AD_Can_high + 50;
		}
		if(Key_Dome==7)
		{
			AD_Can_high = AD_Can_high <= 50 ? 500 : AD_Can_high - 50;

		}
	}else
	{
		if(Key_Dome==6)
		{
			AD_Can_Low = AD_Can_Low >= 500 ? 50 : AD_Can_Low + 50;
		}
		if(Key_Dome==7)
		{
			AD_Can_Low = AD_Can_Low <= 50 ? 500 : AD_Can_Low - 50;

		}
	}
	
	if(Key_Dome==4&&ui==0)
	{
		AD_Can_high_new = AD_Can_high;
		AD_Can_Low_new = AD_Can_Low;
	}
	
	if(ui==2 && Key_Dome==5)
		can_ui = !can_ui;
	
	
}

void Seg_Proc()
{
	switch(ui)
	{
		case 0://电压界面
			Seg_Buf[0] = 19;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = ADC_Val_100X/100+',';
			Seg_Buf[6] = ADC_Val_100X/10%10;
			Seg_Buf[7] = ADC_Val_100X%10;
			break;
		case 2://测距界面
			Seg_Buf[0] = 17;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = AD_Can_high/100+',';
			Seg_Buf[4] = AD_Can_high/10%10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = AD_Can_Low/100+',';
			Seg_Buf[7] = AD_Can_Low/10%10;
		
		
			break;
		case 1://参数界面
			Seg_Buf[0] = 19;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
		
		
		if(lianxv_Wear)
		{
			Seg_Buf[5] = Wery_CM/100%10;
			Seg_Buf[6] = Wery_CM/10%10;
			Seg_Buf[7] = Wery_CM%10;
			
			if(Wery_CM<100)
				Seg_Buf[5] = 10;
			if(Wery_CM<10)
				Seg_Buf[6] = 10;
		}else
		{
			Seg_Buf[5] = 11;
			Seg_Buf[6] = 11;
			Seg_Buf[7] = 11;
		}

			break;
	}

	

}

void GPIO_Proc()
{
	Led_Loop(ucled);
	
	if(ui==0)
		ucled[0] = 1;
	else
		ucled[0] = 0;
	if(ui==1)
		ucled[1] =1;
	else
		ucled[1] =0;

	if(ui==2)
		ucled[2] = 1;
	else
		ucled[2] = 0;
	
	
	if(lianxv_Wear&&f100ms_t)
		ucled[7] = 1;
	else
		ucled[7] = 0;

}
/**********************************************/
void Timer0_Isr(void) interrupt 1
{
	uwTick++;
	
	if(++Seg_Pro>=8)
		Seg_Pro = 0;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);

	if(lianxv_Wear)
		f100ms++;
	
	if(f100ms>=100)
	{
		f100ms_t = !f100ms_t;
		f100ms = 0;
	}
}

/*******************************/
typedef struct
{
	void (*Tick_fun)(void);
	unsigned long int lack;
	unsigned long int fuct;
	
} Tick_t;

Tick_t Tick_Suzu[] = 
{
	{Key_Proc,20,0},
	{Seg_Proc,80,0},
	{GPIO_Proc,1,0},
	{PCF8591_Proc,80,0},
	{Wear_Proc,200,0}
};

void Tick_Init()
{
	Tick_num = sizeof(Tick_Suzu)/sizeof(Tick_t);
}

void Tick_Run()
{
	unsigned char i;
	for(i = 0;i<Tick_num;i++)
	{
		Tick_time = uwTick;
		if(Tick_Suzu[i].lack+Tick_Suzu[i].fuct<=Tick_time)
		{
			Tick_Suzu[i].fuct = Tick_time;
			Tick_Suzu[i].Tick_fun();
		}
	}

}



/**********************************************************/

void main()
{
	Init();
	Tick_Init();
	Timer0_Init();
	while(1)
	{
		Tick_Run();
	}
}

