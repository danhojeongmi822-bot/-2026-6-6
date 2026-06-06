/*头文件声明*/
#include <STC15F2K60S2.H>
#include "GPIO.h"
#include "Seg.h"
#include "Key.h"
#include "Timer.h"
#include "wave.h"
#include "stdio.h"
#include "string.h"

/*底层变量*/
//按键
unsigned char Key_Val,Key_Dowm,Key_Up,Key_Old;
unsigned char Key_Slow;//按键减速
//数码管
unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pro;
unsigned char Seg_Slow;
//LED
unsigned char ucled[] = {0,0,0,0,0,0,0,0};
//串口
unsigned char Uart_Buf[10] = {0};
unsigned char Uart_Rx_Index;//接收中断索引
unsigned char Uart_Rx_Tick;//串口接收时间标志位
unsigned char Uart_Rx_Flag;//串口接收标志
//超声波
unsigned char wave_slow;//超声波读取减速
float wave_Get;//超声波接收原始数据变量


/*系统处理变量*/
unsigned char Mode=1;//1：距离显示界面 0： 参数设置界面
unsigned char wave_Val;//超声波距离显示
unsigned char wave_Pnt = 30;//参数设置
unsigned char f200ms;//200ms计时器
unsigned char f200ms_but = 0;//200ms标志位




/*串口接收中断处理函数*/
void Uart1_Isr(void) interrupt 4
{

	if (RI)				//检测串口1接收中断
	{
		Uart_Rx_Flag = 1;
		Uart_Rx_Tick = 0;
		Uart_Buf[Uart_Rx_Index++] = SBUF;
		
		RI = 0;			//清除串口1接收中断请求位
		
		if(Uart_Rx_Index>10)
		{
			Uart_Rx_Index = 0;
			memset(Uart_Buf,0,10);
		}
		
	}
}



/*定时器0中断服务函数*/
void Timer0_Isr(void) interrupt 1
{
	//减速处理
	Key_Slow++;
	wave_slow++;
	Seg_Slow++;
	//数码管扫描·
	if(Seg_Pro++>=8) Seg_Pro = 0;
	if(Seg_Buf[Seg_Pro]>20) Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],1);
	else Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	//Led扫描
	Led_Loop(ucled);
	//串口接收中断时间处理
	if(Uart_Rx_Flag) Uart_Rx_Tick++;//串口接收计时增加
	
	//Led闪烁专用
	if(f200ms++>=200)
	{
		f200ms = 0;
		f200ms_but = !f200ms_but;
	}
}

/*按键处理函数*/
void Key_Proc()
{
	if(Key_Slow<=20) return;
	Seg_Slow = 0;
	Key_Val = Key_Get();
	Key_Dowm = Key_Val&(Key_Val^Key_Old);
	Key_Up =  ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	if(Key_Dowm==4)//界面切换按键
		Mode =!Mode;
	if(Mode==1) //按键8在显示界面保存参数
		if(Key_Dowm==8)
			wave_Pnt = wave_Val;
	
	if(Mode==0)//参数设置按键12，16
	{
		if(Key_Dowm==12) wave_Pnt+=10;
		if(Key_Dowm==16) wave_Pnt-=10;
	}
	
	if(Key_Dowm==9)
	{
		printf("Distance:%bucm",wave_Val);
	}
}
/*数码管显示*/
void Seg_Proc()
{
	if(Seg_Slow<=20) return;
	Seg_Slow = 0;
	
	if(Mode)//参数设置界面
	{
		Seg_Buf[0] = 11;
		Seg_Buf[1] = 1;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		Seg_Buf[5] = (unsigned char)wave_Get/100%10;
		Seg_Buf[6] = (unsigned char)wave_Get/10%10;
		Seg_Buf[7] = (unsigned char)wave_Get%10;
	}else//距离显示界面
	{
		Seg_Buf[0] = 11;
		Seg_Buf[1] = 2;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		Seg_Buf[5] = 10;
		Seg_Buf[6] = wave_Pnt/10;
		Seg_Buf[7] = wave_Pnt%10;

	}
}
/*串口数据处理*/
void Uart_Proc()
{
	if(Uart_Rx_Index==0) return;
	if(Uart_Rx_Tick>=10)
	{
		Uart_Rx_Tick =0;
		Uart_Rx_Flag = 0;
		
		memset(Uart_Buf,0,Uart_Rx_Index);
		Uart_Rx_Index = 0;
	}
}


/*Led处理函数*/
void Led_Proc()
{
	if(Mode==0) ucled[0] = 1;
	else ucled[0] = 0;
	
	if(Mode==1) ucled[1] = 1;
	else ucled[1] = 0;

	if(wave_Val>wave_Pnt)
	{
		if(f200ms_but)
		{
			ucled[2] = 1;
		}else ucled[2] = 0;
	}
	
	ucled[3] = 0;
	ucled[4] = 0;
	ucled[5] = 0;
	ucled[6] = 0;
	ucled[7] = 0;

}

/*超声波信息处理函数*/
void wave_Proc()
{
	if(wave_slow<=100) return;
	wave_slow = 0;
	
	wave_Get = wave_Data();
	wave_Val = (unsigned char)wave_Get;

	
}
void main()
{
	init();
	Timer0_Init();
	Uart1_Init();
	while(1)
	{
		Key_Proc();
		Seg_Proc();
		Uart_Proc();
		wave_Proc(); 
		Led_Proc();
	}
}