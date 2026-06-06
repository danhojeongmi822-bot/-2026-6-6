#include "main.h"

unsigned long int uwTick;
unsigned long int Tick_temp;
unsigned char Tick_num;
unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_pro;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char ucled[] = {0,0,0,0,0,0,0,0};


unsigned char ui;
float T;
float T_new;
char T_Jiao;
char T_Can = 26;
bit Cu_fa = 1; //1:上触发 0：下触发
/*************************************************/
void T_Proc()
{
	T = DS18B20_Read();
	T_new  = T + (float)T_Jiao;
}


void Key_Proc()
{
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~ Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;

	switch(Key_Dome)
	{
		case 4:
			ui = ++ui%3;
			break;
		case 5:
			Cu_fa = !Cu_fa;
			break;
		case 8:
			if(ui==1)
				T_Jiao = T_Jiao<=-99?99:T_Jiao-1;
			if(ui==2)
				T_Can = T_Can<=-99?99:T_Can-1;

			break;
		case 9:
			if(ui==1)
				T_Jiao = T_Jiao>=99?-99:T_Jiao+1;
			if(ui==2)
				T_Can = T_Can>=99?-99:T_Can+1;
			break;
	}
}
void Seg_Proc()
{
	switch(ui)
	{
		case 0:
			Seg_Buf[0] = 11;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = (unsigned char)T_new/10;
		if((unsigned char)T_new<10)
			Seg_Buf[5] = 10;
			Seg_Buf[6] = (unsigned char)T_new%10+',';
		if(T_new<1.0f)
			Seg_Buf[6] = 0+',';
			Seg_Buf[7] = (unsigned char)(T_new*10)%10;

			break;
		case 1:
			Seg_Buf[0] = 12;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
		if(T_Jiao<0)
		{
			Seg_Buf[6] = -T_Jiao/10;
			Seg_Buf[7] = -T_Jiao%10;

			if(T_Jiao>-100.0f&&T_Jiao<=-10)
				Seg_Buf[5] = 14;
			else
				Seg_Buf[5] = 10;
			if(T_Jiao>-10)
				Seg_Buf[6] = 14;
		}else
		{
			Seg_Buf[5] = 10;
			Seg_Buf[6] = T_Jiao/10;
			Seg_Buf[7] = T_Jiao%10;
			if(T_Jiao<10)
				Seg_Buf[6] = 10;
		}


			break;
		case 2:
			Seg_Buf[0] = 13;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
		if(T_Can<0)
		{
			Seg_Buf[6] = -T_Can/10;
			Seg_Buf[7] = -T_Can%10;

			if(T_Can>-100.0f&&T_Can<=-10)
				Seg_Buf[5] = 14;
			else
				Seg_Buf[5] = 10;
			if(T_Can>-10)
				Seg_Buf[6] = 14;
		}else
		{
			Seg_Buf[5] = 10;
			Seg_Buf[6] = T_Can/10;
			Seg_Buf[7] = T_Can%10;
			if(T_Can<10)
				Seg_Buf[6] = 10;
		}

			break;
	}
}
void GPIO_Proc()
{
	
	Led_Loop(ucled);

	ucled[0] = (ui==0);
	ucled[1] = (ui==1);
	ucled[2] = (ui==2);
	ucled[3] = Cu_fa;
	ucled[4] = !Cu_fa;
	if(Cu_fa)
		ucled[7] = T_new>T_Can;
	else
		ucled[7] = T_new<T_Can;

	
	
}

//*********************************************************
typedef struct 
{
	void (*Tick_fun)(void);
	unsigned long int rack;
	unsigned long int lack;
} Tick_t;

Tick_t Tick_suzu[] = 
{
	{Key_Proc,20,0},
	{Seg_Proc,80,0},
	{GPIO_Proc,1,0},
	{T_Proc,200,0}
};

void Tick_Init()
{
	Tick_num = sizeof(Tick_suzu)/sizeof(Tick_t);
}

void Tick_Run()
{
	unsigned char i;
	for(i = 0;i<Tick_num;i++)
	{
		Tick_temp = uwTick;
		if(Tick_temp>=Tick_suzu[i].rack + Tick_suzu[i].lack)
		{
			Tick_suzu[i].lack = Tick_temp;
			Tick_suzu[i].Tick_fun();
		}
	}
}
/***************************************************************/
void Time_isp(void) interrupt 3
{
	uwTick++;
	Seg_pro = ++Seg_pro%8;
	if(Seg_Buf[Seg_pro]>20)
		Seg_Loop(Seg_pro,Seg_Buf[Seg_pro]-',',1);
	else
		Seg_Loop(Seg_pro,Seg_Buf[Seg_pro],0);
	
}

//***************************************************
void main()
{
	Init();
	Tick_Init();
	Timer1Init();
	while(1)
	{
		Tick_Run();
	}
}