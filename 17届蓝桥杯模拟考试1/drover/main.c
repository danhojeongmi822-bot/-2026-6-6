/*头文件定义*/
#include <STC15F2K60S2.H>
#include "GPIC.h"
#include "Seg.h"
#include "Key.h"
#include "Init.h"
#include "Timer.h"
#include "ds1302.h"
#include "wave.h"

/*变量声明*/
//数码管处理变量
unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,1};
unsigned int Seg_Slow;//数码管减速变量
unsigned char Seg_Pos;//数码管段选
//按键处理变量
unsigned char Key_Val,Key_Dowm,Key_Up,Key_Old;
unsigned char Key_Slow;//按键减速变量
//GPIO处理
unsigned char ucled[] = {0,0,0,0,0,0,0,0};
//模式变量
unsigned char Mode;// 0 数据界面 1 时间界面 2 记录界面

//时钟
unsigned char ucrtc[] = {0x23,0x59,0x06};
unsigned int f500ms;//500ms定时器标志位用于刷新时钟

//超声波
float wave_Buf;
#define SEG_POINT_FLAG 0x80
unsigned char wave_show;//超声波读取减速


unsigned char Lu_Mode = 0;//记录模式下的三个记录标准


/*数码管显示函数*/
void Seg_Proc()
{
	if(Seg_Slow<=20)return;
	Seg_Slow = 0;
	
	switch(Mode)
	{
		case 0://数据界面
			Seg_Buf[0] = 11;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = 10;
			break;
		case 1://时间界面
			Seg_Buf[0] = ucrtc[0]/16;
			Seg_Buf[1] = ucrtc[0]%16;
			Seg_Buf[2] = 13;
			Seg_Buf[3] = ucrtc[1]/16;
			Seg_Buf[4] = ucrtc[1]%16;
			Seg_Buf[5] = 13;
			Seg_Buf[6] = ucrtc[2]/16;
			Seg_Buf[7] = ucrtc[2]%16;
			break;
		case 2://记录界面
			Seg_Buf[0] = 12;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = ((unsigned int)wave_Buf) / 100 % 10;
			Seg_Buf[4] = ((unsigned int)wave_Buf) / 10 % 10;
			Seg_Buf[5] = (((unsigned int)wave_Buf) % 10) | SEG_POINT_FLAG;
			Seg_Buf[6] = ((unsigned int)(wave_Buf * 100 + 0.5f)) / 10 % 10;
			Seg_Buf[7] = ((unsigned int)(wave_Buf * 100 + 0.5f)) % 10;
			break;
	}
}

/*按键处理函数*/
void Key_proc()
{
	if(Key_Slow<=20) return;
	Key_Slow = 0;
	
	Key_Val = Key_Get();
	Key_Dowm = Key_Val & (Key_Old^Key_Val);
	Key_Up = ~Key_Val & (Key_Old^Key_Val);
	Key_Old = Key_Val;
	
	if(Key_Dowm == 4) Mode++;
	if(Mode>2) Mode = 0;
	if(Key_Dowm == 5) Lu_Mode++;
	if(Lu_Mode>2) Lu_Mode = 0;
	
}

/*超声波信息处理函数*/
void wave_Rean()
{
	if(wave_show<=100) return;
	wave_show = 0;
	wave_Buf = Ut_wave_Data();
	
}

/*定时器1中断服务函数*/
void Timer1_Isr(void) interrupt 3
{
	//减速变量累加区
	Seg_Slow++;
	Key_Slow++;
	wave_show++;
	
	//数码管处理
	if(Seg_Buf[Seg_Pos] & SEG_POINT_FLAG) Seg_LOOP(Seg_Pos,Seg_Buf[Seg_Pos] & 0x7f,1);
	else Seg_LOOP(Seg_Pos,Seg_Buf[Seg_Pos],0);
	if(++Seg_Pos >=8) Seg_Pos = 0;
	
	//LED处理
	LED_LOOP(ucled);
	
	
	//RTC处理
	if(f500ms++>=500)
	{
		f500ms = 0;
		ds1302_Read(ucrtc);
		
	}
}

/*Main函数*/
void main()
{
	Init();
	Timer1_Init();
	
	ds1302_scan(ucrtc);
	ds1302_Read(ucrtc);
	
	while(1)
	{
		Seg_Proc();
		Key_proc();
		wave_Rean();
	}
}
