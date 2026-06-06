#include "main.h"


/*******************************************************/

idata unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10,10,10};
idata unsigned char Seg_Pro;
idata unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
pdata unsigned char ucled[] = {0,0,0,0,0,0,0,0};


idata unsigned long int uwTick;
idata unsigned long int Tick_Time;
idata unsigned char Tick_num;
/***********************************/

pdata unsigned char ucrtc[] = {0x13,0x03,0x05};

idata unsigned int f1000ms;
idata unsigned int Fick;


idata unsigned char Shu_Du;
pdata unsigned char Shi_Du_Max;
unsigned char Shi_Du_Xian;

unsigned char ui = 0;
unsigned char ui_huixian = 0;

float T;
float T_can = 30.0;

float T_MAX;



unsigned int f3000ms = 0;
bit f3000ms_t = 0 ;
unsigned int ADC_G_X100;
bit Liang = 0;
unsigned char ui_p;

bit ui_cmd;

unsigned char number = 0;
unsigned char ucrtc_1[3];


unsigned char f100ms;
bit f100ms_t;
bit f100ms_t_p;

bit Max;

unsigned int f2000ms;
bit f2000ms_t;



/****************************************************/
void Rtc_Proc()
{
	DS1302_Read(ucrtc);
	
	T = DS18B20_Read();
	
	if(Fick>=200&&Fick<=2000)
			Shu_Du = 2.0/45.0*((float)Fick-200.0) + 10.0;
	else 
		Shu_Du = 0;
	
	
	if(Shu_Du!=0)
		Shi_Du_Xian  = Shu_Du;
	
}

void ADC_Proc()
{
	ADC_G_X100 = ((float)PCF_ADC_Read(0x41)/255.0*5.0)*100;
	
	if(ADC_G_X100>120)
		Liang = 0;
	else
		Liang = 1;
	
	//采集瞬间
	if(Liang&&!f3000ms_t)
	{
		ui_p = ui;
		f3000ms_t = 1;
		
		number++;
		
		DS1302_Read(ucrtc_1);
		
		
		if((T>T_MAX)&&(Shi_Du_Xian>Shi_Du_Max))
			Max = 1;
		
		if(T>T_MAX)
			T_MAX = T;
		
		if(Shi_Du_Xian>Shi_Du_Max)
			Shi_Du_Max = Shi_Du_Xian;
		
		
		
	}
		
	
	if(f3000ms<3000&&f3000ms_t)
	{
		ui_cmd = 1;
		ui = 3;
	}else
	{
		
		f3000ms = 0;
		f3000ms_t = 0;
		Liang = 0;
		if(ui_cmd)
			ui = ui_p;
		ui_cmd = 0;
	}
		
}

void Seg_Proc()
{
	switch(ui)
	{
		case 0://时间界面
			
			Seg_Buf[0] = ucrtc[0]/16;
			Seg_Buf[1] = ucrtc[0]%16;
			Seg_Buf[2] = 19;
			Seg_Buf[3] = ucrtc[1]/16;
			Seg_Buf[4] = ucrtc[1]%16;
			Seg_Buf[5] = 19;
			Seg_Buf[6] = ucrtc[2]/16;
			Seg_Buf[7] = ucrtc[2]%16;
		
		
		ui_huixian = 0;
			break;
		
		case 1://回显界面
			switch(ui_huixian)
			{
				case 0://温度回显
					Seg_Buf[0] = 13;
					Seg_Buf[1] = 10;
				
				
				if(number<2)
				{
					
					Seg_Buf[2] = 10;
					Seg_Buf[3] = 10;
					Seg_Buf[4] = 10;
					Seg_Buf[5] = 10;
					Seg_Buf[6] = 10;
					Seg_Buf[7] = 10;
					
				}else
				{
					Seg_Buf[2] = (unsigned char)T_MAX/10;
					Seg_Buf[3] = (unsigned char)T_MAX%10;
					Seg_Buf[4] = 19;
					Seg_Buf[5] = (unsigned char)T/10;
					Seg_Buf[6] = (unsigned char)T%10+',';
					Seg_Buf[7] = (unsigned char)(T*10)%10;					
				}

				
					break;
				case 1://湿度回显
					Seg_Buf[0] = 18;
					Seg_Buf[1] = 10;

				
				if(Shu_Du!=0&&number)
				{
					
					
					Seg_Buf[2] = Shi_Du_Max/10;
					Seg_Buf[3] = Shi_Du_Max%10;
					Seg_Buf[4] = 19;					
					
					
					Seg_Buf[5] = (unsigned char)((float)(Shi_Du_Max+Shi_Du_Xian)/2)/10;
					Seg_Buf[6] = (unsigned char)((float)(Shi_Du_Max+Shi_Du_Xian)/2)%10+',';
					Seg_Buf[7] = (unsigned char)((float)(Shi_Du_Max+Shi_Du_Xian)/2*10)/10;					
				}else
				{
					Seg_Buf[2] = 10;
					Seg_Buf[3] = 10;
					Seg_Buf[4] = 10;
					Seg_Buf[5] = 10;
					Seg_Buf[6] = 10;
					Seg_Buf[7] = 10;
				};

					break;
				case 2://时间回显
					Seg_Buf[0] = 16;
					Seg_Buf[1] = number/10;
					Seg_Buf[2] = number%10;
				
				if(number==0)
				{
					Seg_Buf[3] = 10;
					Seg_Buf[4] = 10;
					Seg_Buf[5] = 10;
					Seg_Buf[6] = 10;
					Seg_Buf[7] = 10;	
				}else
				{
					Seg_Buf[3] = ucrtc_1[0]/16;
					Seg_Buf[4] = ucrtc_1[0]%16;
					Seg_Buf[5] = 19;
					Seg_Buf[6] = ucrtc_1[1]/16;
					Seg_Buf[7] = ucrtc_1[1]%16;							
				}
		
				
					break;
			}

			break;
		case 2://参数界面
			Seg_Buf[0] = 17;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = (unsigned char)T_can/10;
			Seg_Buf[7] = (unsigned char)T_can%10;
			break;
		case 3://温湿度界面
			Seg_Buf[0] = 15;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
		
			Seg_Buf[3] = (unsigned char)T/10;
			Seg_Buf[4] = (unsigned char)T%10;
		
			Seg_Buf[5] = 19;
		
		if(!Shu_Du)
		{
			Seg_Buf[6] = 11;
			Seg_Buf[7] = 11;			
		}else
		{
			Seg_Buf[6] = Shu_Du/10;
			Seg_Buf[7] = Shu_Du%10;
		}
			
			
		break;
			
	}


}

void Key_Proc()
{
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	switch(ui)
	{
		case 0://时间界面
			if(Key_Dome==4)
				ui = 1;
			
			
			if(Key_Dome==9)
				f2000ms_t = 1;
			if(Key_Up==9)
			{
				f2000ms_t = 0;
				
				if(f2000ms>=2000)
				{
					number = 0;
				}
					
				f2000ms = 0;
			}
			break;
		case 1://回显界面
			if(Key_Dome==4)
				ui = 2;
			if(Key_Dome==5)
				if(ui_huixian++>=2)
					ui_huixian = 0;
			break;
		case 2://参数界面
			if(Key_Dome==4)
				ui = 0;
			
			if(Key_Dome==8)
				T_can++;
			if(Key_Dome==9)
				T_can--;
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
	if(ui==3)
		ucled[2] = 1;
	else
		ucled[2] = 0;
	
	
	if(T>T_can)
	{
		f100ms_t = 1;
		if(f100ms>100)
		{
			f100ms = 0;
			f100ms_t_p = !f100ms_t_p;
		}
			
	}else
	f100ms_t = 0;
	
	if(f100ms_t_p&&(T>T_can))
		ucled[3] = 1;
	else
		ucled[3] = 0;
		
	if(Shu_Du==0)
		ucled[4] = 1;
	else
		ucled[4] = 0;
	
	
	if(Max)
		ucled[5] = 1;
	else
		ucled[5] = 0;
	
	
	
}



/******************************************************/
typedef struct{

	void (*Tick_fun)(void);
	unsigned long int lack;
	unsigned long int fuct;
} Tick_t;

Tick_t Tick_suzu[] = 
{
	{Seg_Proc,80,0},
	{Key_Proc,20,0},
	{GPIO_Proc,1,0},
	{Rtc_Proc,200,0},
	{ADC_Proc,80,0}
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
		Tick_Time = uwTick;
		if(Tick_suzu[i].lack + Tick_suzu[i].fuct<=Tick_Time)
		{
			Tick_suzu[i].fuct = Tick_Time;
			Tick_suzu[i].Tick_fun();
		}
	}
}
 



/************************************************************/
void Timer1_Isr(void) interrupt 3
{
	
	uwTick++;
	if(Seg_Pro++ > 8)
		Seg_Pro = 0;
	
	if(Seg_Buf[Seg_Pro] > 20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	if(f1000ms++>=1000)
	{
		Fick = TH0<<8 | TL0;
		f1000ms = 0;
	}
	
	if(f3000ms_t)
	{
		f3000ms++;
	}
		
	if(f100ms_t)
		f100ms++;
	
	
	if(f2000ms_t)
		f2000ms++;
		
	if(f2000ms>2000)
		f2000ms = 2001;
}





/***************************************************************/
void main()
{
	
	Tick_Init();
	Init();
	Timer0_Init();
	DS1302_wire(ucrtc);
	Timer1_Init();
	
	while(1)
	{
		Tick_Run();
	}
}