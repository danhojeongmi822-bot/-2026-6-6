#include <STC15F2K60S2.H>
#include "GPIO.h"
#include "init.h"
#include "Seg.h"
#include "Timer.h"
#include "Key.h"
#include "ds1302.h"
#include "iic.h"

idata unsigned long int uktime = 0;

idata unsigned char ucled[] = {1,0,0,0,0,0,0,0};
unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pro;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char ucrtc[] = {0x21,0x49,0x59};

unsigned char ui;//0:时间界面 1：输出界面 2：记录界面
unsigned char mack[4] = {10,10,10,10}; //输入界面显示数组
unsigned char mack_Pro;//输入界面显示索引

unsigned int new_val;
unsigned int new_old;
unsigned char EEPROM_new[4];
unsigned char EEPROM_old[4];

unsigned char ucrtc_cpp[3];

unsigned char kol[2];

bit led_yvzhi;


void Key_proc()
{
	unsigned char i;
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	if(Key_Dome==4) ui++;
	if(ui>2) ui = 0;
	
	if(Key_Dome==4&&ui==1)
	{
		for(i = 0;i<4;i++)
		{
			mack[i] = 10;
			mack_Pro = 0;
		}
	}
	
	
	if(Key_Dome==5&&ui==1)
		for(i = 0;i<4;i++)
		{
			mack[i] = 10;
			mack_Pro = 0;
		}
	
	if(Key_Dome>=100&&Key_Dome<110&&ui==1)
	{
		
		mack[mack_Pro] = Key_Dome%10;
		mack_Pro++;
		if(mack_Pro>=4) mack_Pro = 4;
	}
	
	if(Key_Dome==4&&ui==2)
	{
		new_val = mack[0]*1000+mack[1]*100+mack[2]*10+mack[3];
		
		EEPROM_new[0] = ucrtc_cpp[0]/16*10 + ucrtc_cpp[0]%16;
		EEPROM_new[1] = ucrtc_cpp[1]/16*10 + ucrtc_cpp[1]%16;
		EEPROM_new[2] = new_val>>8;
		EEPROM_new[3] = new_val&0x00ff;
		EEPROM_Write(EEPROM_new,0,4);
	
		led_yvzhi = (new_val>new_old);
		new_old = new_val;
	}
	
	if(ui==1)
	{
		if(mack_Pro==1)
			DS1302_Read(ucrtc_cpp);
	}
	
}

void Seg_Proc()
{
	unsigned char i;
	
	
	
	switch(ui)
	{
		case 0://时钟界面
			Seg_Buf[0] = ucrtc[0]/16;
			Seg_Buf[1] = ucrtc[0]%16;
			Seg_Buf[2] = 11;
			Seg_Buf[3] = ucrtc[1]/16;
			Seg_Buf[4] = ucrtc[1]%16;
			Seg_Buf[5] = 11;
			Seg_Buf[6] = ucrtc[2]/16;
			Seg_Buf[7] = ucrtc[2]%16;

		
			break;
		case 1://输出界面
			Seg_Buf[0] = 12;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			
		if(mack_Pro>0)
		{
			for(i=0;i<mack_Pro;i++)
			{
				Seg_Buf[7-i] = mack[mack_Pro-i-1];
			}
			
			for(;i<4;i++)
			{
				Seg_Buf[7-i] = 10;
			}
		}else
		{
			for(i=0;i<7;i++)
			{
				Seg_Buf[7-i]=10;
			}
		}
		
		
		
			break;
		case 2://记录界面
			Seg_Buf[0] = 13;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = ucrtc_cpp[0]/16;
			Seg_Buf[4] = ucrtc_cpp[0]%16;
			Seg_Buf[5] = 11;
			Seg_Buf[6] = ucrtc_cpp[1]/16;
			Seg_Buf[7] = ucrtc_cpp[1]%16;
		
			break;
	}
}

void GPIO_Proc()
{
	if(ui==0) ucled[0] = 1;
	else ucled[0] = 0;
	if(ui==1) ucled[1] = 1;
	else ucled[1] = 0;
	if(ui==2) ucled[2] = 1;
	else ucled[2] = 0;
	
	if(led_yvzhi)
		ucled[3] = 1;
	else
		ucled[3] = 0;

}

void Rtc_Proc()
{
	DS1302_Read(ucrtc);
	

	if(mack==0)
	{
		
	}
	
}

//调度器结构体
typedef struct 
{
	void (*tick_Proc)(void);
	unsigned long int lock;//执行周期
	unsigned long int tcip;//上次执行时间戳
} tick_ping;

//调度器任务列表
tick_ping tick_num[] = 
{
	{Key_proc,20,0},
	{Seg_Proc,20,0},
	{GPIO_Proc,10,0},
	{Rtc_Proc,200,0}
};


//调度器初始化
unsigned char tick_number;

void tick_Init()
{
	tick_number = sizeof(tick_num)/sizeof(tick_ping);
}
//调度器运行函数

unsigned long int Noe_time;

void Tick_Loop()
{
	unsigned char i;
	for(i = 0;i<tick_number;i++)
	{
		Noe_time = uktime;
		
		if(tick_num[i].lock + tick_num[i].tcip <= Noe_time)
		{
			tick_num[i].tick_Proc();
			tick_num[i].tcip = Noe_time;
		}
			
	}
}

void Timer0_Isr(void) interrupt 1
{
	uktime++;
	
	if(Seg_Pro++>=8)
		Seg_Pro = 0;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	Led_Loop(ucled);
	
	
	
}


void main()
{
	Init();
	Timer0_Init();
	tick_Init();
	DS1302_wead(ucrtc);
	while(1)
	{
		Tick_Loop();
	}
}