#include "main.h"

unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pro;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char ucled[] = {0,0,0,0,0,0,0,0};

unsigned long int uwTick;
unsigned long int Time_Tick;
/****************************/
unsigned char ui;
unsigned int wear_CM;

unsigned char Shang_Xian = 60;
unsigned char Xia_Xian = 10;
unsigned int Wear_Old;

bit Xian_Zhi = 1;

bit Outer;//是否报警标志位 是：1
unsigned char Eeromer = 0;

bit xia_xian_Xuan = 0;
bit Shang_xian_Xuan = 0;

unsigned int ADC_RB2;

unsigned char f100ms;
unsigned char f100ms_t;

/**********************************************/
void ADC_Wear_Proc()
{

	ADC_RB2 = ((float)PCF_ADC_Read(0x43)/255.0*5.0)*100;
	
	
	wear_CM = wear_Read();
	
	
	if(((wear_CM > Shang_Xian)||(wear_CM < Xia_Xian)) && ((Wear_Old >= Xia_Xian) && (Wear_Old <= Shang_Xian)))
		Outer = 1;
	if(Outer)
	{
		Eeromer++;
		Outer = 0;
	}
	Wear_Old = wear_CM;
		
	
	if(!Xian_Zhi)
	{
		if(Shang_xian_Xuan)
		{
			if(ADC_RB2<100) Shang_Xian = 50;
			else if(ADC_RB2>=100&&ADC_RB2<200) Shang_Xian = 60;
			else if(ADC_RB2>=200&&ADC_RB2<300) Shang_Xian = 70;
			else if(ADC_RB2>=300&&ADC_RB2<400) Shang_Xian = 80;
			else if(ADC_RB2>=400&&ADC_RB2<=500) Shang_Xian = 90;
		}
		if(xia_xian_Xuan)
		{
			if(ADC_RB2<100) Shang_Xian = 0;
			else if(ADC_RB2>=100&&ADC_RB2<200) Xia_Xian = 10;
			else if(ADC_RB2>=200&&ADC_RB2<300) Xia_Xian = 20;
			else if(ADC_RB2>=300&&ADC_RB2<400) Xia_Xian = 30;
			else if(ADC_RB2>=400&&ADC_RB2<=500) Xia_Xian = 40;
		}
			
	}
		
	
	
}



void Key_Proc()
{
	Key_Val = Key_Get();
	Key_Dome = Key_Val & (Key_Val^Key_Old);
	Key_Up  =  ~Key_Val& (Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	if(Key_Dome==4) ui++;
	if(ui>2) ui = 0;
	
	if(Key_Dome==4&&ui==0) Xian_Zhi = 1;
	
	if(Key_Dome==5&&ui==1)
		Xian_Zhi = !Xian_Zhi;
	
	if(Key_Dome==9&&ui==1&&Xian_Zhi)
		Shang_Xian = Shang_Xian >=90?50:Shang_Xian+10;
	
	if(Key_Dome==8&&ui==1&&Xian_Zhi)
		Xia_Xian = Xia_Xian >=40?0:Xia_Xian+10;
	
	
	if(Key_Dome==9&&ui==1&&!Xian_Zhi)
	{
		Shang_xian_Xuan = 1;
		xia_xian_Xuan = 0;
	}
		
	if(Key_Dome==8&&ui==1&&Xian_Zhi)
	{
		xia_xian_Xuan = 1;
		Shang_xian_Xuan = 0;
	}
		
	if(ui!=1)
		Shang_xian_Xuan = xia_xian_Xuan = 0;
	
	
	if(ui==2&&Key_Dome==5)
		Eeromer = 0;
}

void Seg_Proc()
{
	switch(ui)
	{
		case 0://测距界面
			Seg_Buf[0] = 12;//A
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = wear_CM/100;
			Seg_Buf[6] = wear_CM/10%10;
			Seg_Buf[7] = wear_CM%10;
		
		if(wear_CM<100)
			Seg_Buf[5] = 10;
		if(wear_CM<10)
			Seg_Buf[6] = 10;


			break;
		case 1://参数界面
			
		if(Xian_Zhi)//按键模式
		{
			Seg_Buf[0] = 13;//P
			Seg_Buf[1] = 1;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = Xia_Xian/10;
			Seg_Buf[4] = Xia_Xian%10;
			Seg_Buf[5] = 11;
			Seg_Buf[6] = Shang_Xian/10;
			Seg_Buf[7] = Shang_Xian%10;
		}else//旋钮模式
		{
			Seg_Buf[0] = 13;//P
			Seg_Buf[1] = 2;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = Xia_Xian/10;
			Seg_Buf[4] = Xia_Xian%10;
			Seg_Buf[5] = 11;
			Seg_Buf[6] = Shang_Xian/10;
			Seg_Buf[7] = Shang_Xian%10;			
		}

		
		
			break;
		case 2://记录界面
			Seg_Buf[0] = 14;//E
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = Eeromer%10;
		if(Eeromer>9)
			Seg_Buf[7] = 11;
		
		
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
		ucled[1] = 1;
	else
		ucled[1] = 0;
	if(ui==2)
		ucled[2] = 1;
	else
		ucled[2] = 0;
	
	
	if((wear_CM >= Xia_Xian) && (wear_CM <= Shang_Xian))
		ucled[7] = 1;
	else
	{
		if(f100ms_t)
			ucled[7] = 1;
		else
			ucled[7] = 0;
	}
		
	
}

/******************************************************/


void Timer0_Isr(void) interrupt 1
{
	uwTick++;
	
	if(Seg_Pro++>8)
		Seg_Pro = 0;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	
	if(!((wear_CM >= Xia_Xian) && (wear_CM <= Shang_Xian)))
		f100ms++;
	if(f100ms>=100)
	{
		f100ms = 0;
		f100ms_t = !f100ms_t;
	}
}




/*******************************************/
typedef struct
{
	void (*Tick_fun)(void);
	unsigned long int lack;
	unsigned long int flag;
} Tick_t;

Tick_t Tick_Suzu[] = 
{
	{Key_Proc,20,0},
	{Seg_Proc,80,0},
	{GPIO_Proc,1,0},
	{ADC_Wear_Proc,200,0}
};

unsigned char Tick_num;
void Tick_Init()
{
	Tick_num = sizeof(Tick_Suzu)/sizeof(Tick_t);
}
void Tick_Run()
{
	unsigned char i;
	
	for(i = 0;i<Tick_num;i++)
	{
		Time_Tick = uwTick;
		if(Tick_Suzu[i].lack+Tick_Suzu[i].flag<=Time_Tick)
		{
			Tick_Suzu[i].flag = Time_Tick;
			Tick_Suzu[i].Tick_fun();
		}
	}
}

/***************************************/


void main()
{
	Init();
	Tick_Init();
	Timer0Init();
	while(1)
	{
		Tick_Run();
	}
}