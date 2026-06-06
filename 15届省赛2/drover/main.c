#include <STC15F2K60S2.H>
#include "Key.h"
#include "Seg.h"
#include "Timer.h"
#include "string.h"
#include "GPIO.h"
#include "Init.h"
#include "onewire.h"
#include "iic.h"

idata unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
idata unsigned char Seg_Buf[] = {1,2,3,4,5,6,7,8};
idata unsigned char Seg_Pro;
idata unsigned char ucled[] = {0,0,0,0,0,0,0,0};

idata ui;//0 温度界面 1 DA输出界面 2 校准界面

pdata float T_DS18B20;//芯片温度返回初值
pdata unsigned char T;
pdata char T_wire = 0;//温度校准值
pdata char T_wire_Old=0;//校准值显示

pdata unsigned char DA_Read=100;//DA改变变量
pdata unsigned char DA_Read_2;//自动DA改变量
bit DA_ui=0;//DA手动与自动切换 0 手动 1温度

pdata unsigned int f1500ms;//1.5s定时器 用于检测长短按
 bit f1500ms_t=0;//1.5s定时器标志位
 bit M13_t;
 bit M13 = 0;

idata bit Uasi=0;//继电器控制位

pdata unsigned char T_Old;
pdata unsigned int f2000ms;
bit rise;
bit descend;
bit f2000ms_t;

bit siren;
bit f3000ms_t;
bit f200ms_t;
idata unsigned char f200ms;
idata unsigned int f3000ms;


bit lock;//继电器锁定状态
/*任务函数*/

void DS18B20_Proc()
{
	T_DS18B20 = DS18B20_Read();
	T = (unsigned char)T_DS18B20 + T_wire;
	if(T>T_Old)
	{
		rise = 1;
		if(T-T_Old>2)
			siren = 1;
		
	}
		
	if(T<T_Old)
	{
		descend = 1;
		if(T_Old-T>2)
			siren = 1;
	}
		
	T_Old = T;
	
	
}

void DAC_Proc()
{
	
	DAC_Sand(DA_Read);
	if(DA_ui)
	{
		if(T<=10)
			DA_Read_2 = 2/5*255;
		if(T>=40)
			DA_Read_2 = 255;
		if(T>10&&T<40)
			DA_Read_2 = 1/10*T+1;
		DAC_Sand(DA_Read_2);
	}else DAC_Sand(DA_Read);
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
			Seg_Buf[5] = 10;
			Seg_Buf[6] = T/10;
			Seg_Buf[7] = T%10;
			break;
		case 1:
			Seg_Buf[0] = 12;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = DA_Read/100;
			Seg_Buf[6] = DA_Read/10%10;
			Seg_Buf[7] = DA_Read%10;
		if(DA_Read<100)
			Seg_Buf[5] = 10;
		if(DA_Read<10)
			Seg_Buf[6] = 10;
			break;
		case 2:
			Seg_Buf[0] = 13;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;

			
		
		if(T_wire_Old>=0)
		{
			Seg_Buf[6] = 10;
			Seg_Buf[7] = T_wire_Old;
		}else
		{
			Seg_Buf[6] = 14;
			Seg_Buf[7] = -T_wire_Old;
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
	
	if(Key_Dome==12)
		if(ui==2)
			T_wire = T_wire_Old;
			
	
	switch(Key_Dome)
	{
		case 12:
			
		
			ui++;
			if(ui>2)
				ui = 0;
			break;
		case 16:
			if(ui==2)
				T_wire_Old++;
			if(ui==1)
				DA_Read+=5;
			if(ui==0&&lock)
				Uasi =1;
			break;
		case 17:
			if(ui==2)
				T_wire_Old--;
			if(ui==1)
				DA_Read-=5;
			if(ui==0&&lock)
				Uasi =0;
			break;
		case 13:
			
		
		M13 = 1;
		M13_t = 0;//程序未运行

			break;
		
	}
		if(f1500ms>=1500)
		{
			if(M13_t==0)
			{
				M13_t=1;
				
			}
		}
		if(Key_Up==13)
		{							
			if(M13_t)
			{
				lock = !lock;
				
			}else
			{
				DA_ui = ~DA_ui;
			}
			f1500ms = 0;
			M13_t = 0;
		}
		
	
	
}

void Led_Proc()
{
	Unsi(Uasi);
	
	if(lock)
		ucled[7] = 1;
	else 
		ucled[7] = 0;
	
	if(DA_ui)
		ucled[0] = 1;
	else ucled[0] = 0;
	
	if(descend==1||rise==1)
		f2000ms_t = 1;
	if(rise)
		ucled[1] = 1;
	else
		ucled[1] = 0;
	if(descend)
		ucled[2] = 1;
	else
		ucled[2] = 0;
	
	
	if(siren)
	{
		f3000ms_t = 1;
		
		if(f200ms_t)
		{
			ucled[3] = 1;
			f200ms_t = !f200ms_t;
			f200ms = 0;
		}
			
		else
		{
			ucled[3] = 0;
			f200ms_t = !f200ms_t;
			f200ms = 0;
		}
			
	}else
	ucled[3] = 0;
}

/*调度器编写*/
idata unsigned long int uwtick;
idata unsigned char tick_num;
idata unsigned long int tick_time_old;
typedef struct 
{
	void (*tick_fun)(void);
	unsigned long int last;//执行周期
	unsigned long int rute;//上一次时间
} tick_t;

tick_t Tick_Buf[]=
{
	{Seg_Proc,20,0},
	{Key_Proc,20,0},
	{Led_Proc,20,0},
	{DS18B20_Proc,200,0}
};

void tick_Init()
{
	tick_num = sizeof(Tick_Buf)/sizeof(tick_t);
}

void Tick_run()
{
	unsigned char i;
	
	for(i=0;i<tick_num;i++)
	{
		tick_time_old = uwtick;
		
		if(Tick_Buf[i].last+Tick_Buf[i].rute<=tick_time_old)
		{
			Tick_Buf[i].rute = tick_time_old;
			Tick_Buf[i].tick_fun();
		}
	}
}


void Timer0_Rountine() interrupt 1
{
	uwtick++;
	
	if(M13)
	{
		f1500ms++;
		if(f1500ms>=1500)
			f1500ms = 1501;
	}else f1500ms = 0;
		
	
	if(Seg_Pro++ >=8)
		Seg_Pro = 0;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	Led_Loop(ucled);
	if(f2000ms_t)
		f2000ms++;
	if(f2000ms>2000)
	{
		f2000ms = 0;
		f2000ms_t = 0;
		rise = 0;
		descend = 0;
	}
	
	//报警系统
	if(f3000ms_t)
	{
		f3000ms++;
		f200ms++;
		if(f200ms>=200)
		{
			f200ms = 0;
			f200ms_t = !f200ms_t;
		}
			
		if(f3000ms>=3000)
		{
			f3000ms = 0;
			siren = 0;
		}
			
	}
}
	
void main()
{
	
	Init();
	tick_Init();
	Timer0Init();
	while(1)
	{
		Tick_run();
	}
}