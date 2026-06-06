/*头文件声明区*/
#include <STC15F2K60S2.H>
#include "timer.h"
#include "iic.h"
#include "onewire.h"
#include "stdio.h"
#include "Uart.h"
#include "Seg.h"
#include "GPIO.h"
#include "Key.h"
#include "Init.h"
#include "string.h"



/*底层变量声明区*/
 idata unsigned long int uctick;//系统计时器
 idata unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
 idata unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
 idata unsigned char Seg_pro;//数码管位选
 idata unsigned char ucled[] = {0,0,0,0,0,0,0,0};
 pdata float T;//温度读取储存变量

//串口接收处理变量
 pdata unsigned char Uart_Buf[10] ={0};
 idata unsigned char Uart_Por;
 idata unsigned char Uart_Time;
 idata unsigned char Uart_Flag;
 pdata const unsigned char * Uart_ON  = "Open";
// pdata const unsigned char * Uart_Over = "Over";
// const unsigned char *Uart_1 = 1;
// const unsigned char *Uart_2 = 2;
 idata unsigned int f3000ms = 0;//3000ms计时器
 bit f3000ms_ON = 0;//3000ms标志位
 
/*系统专用变量*/
pdata unsigned char Mode = 0;//0:温度显示界面 1：溶氧显示界面
idata unsigned char Adrc;//ad接收原始变量
idata float Adrc_Pcr;//ad转换模拟值处理
idata float Admppr;//溶氧值转换
pdata Mode_ON = 0;
/*任务处理区域*///===================================

//Led处理函数
void Led_Proc()
{
	if(Mode_ON) ucled[0] = 1;
	else ucled[0] = 0;
	
	if(Mode)
	{
		ucled[1] = 1;
		ucled[2] = 0;
	}else
	{
		ucled[1] = 0;
		ucled[2] = 1;
	}
	
	if(T<20.0||T>26.0) ucled[5] = 1;
	else ucled[5] = 0;
	
	if(f3000ms_ON) ucled[7] = 1;
	else ucled[7] = 0;
	
	
	if(Admppr<3.00)
		realy(1);
	else
		realy(0);
}


//按键处理函数
void Key_Proc()
{
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	if(Key_Dome==5) Mode = !Mode;

	if(Key_Dome==4) Mode_ON = !Mode_ON;
	
}
void Mode_Proc()
{
	if(Mode_ON==0)
	{
		Seg_Buf[0] = 10;
		Seg_Buf[1] = 10;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		Seg_Buf[5] = 10;
		Seg_Buf[6] = 10;
		Seg_Buf[7] = 10;
		
		ucled[0] = 0;
		ucled[1] = 0;
		ucled[2] = 0;
		ucled[3] = 0;
		ucled[4] = 0;
		ucled[5] = 0;
		ucled[6] = 0;
		ucled[7] = 0;

		realy(0);
		
	}
}

//数码管显示处理函数
void Seg_Proc()
{
	if(Mode==0)//温度显示界面
	{
		Seg_Buf[0] = 11;
		Seg_Buf[1] = 1;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		Seg_Buf[5] = (unsigned char)T/10;
		Seg_Buf[6] = (unsigned char)T%10+',';
		Seg_Buf[7] = (unsigned char)(T*10)%10;
	}else 
	{
		Seg_Buf[0] = 11;
		Seg_Buf[1] = 2;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		Seg_Buf[5] = (unsigned char)Admppr+',';
		Seg_Buf[6] = (unsigned char)(Admppr*10)%10;
		Seg_Buf[7] = (unsigned char)(Admppr*100)%10;
	}


}

//温度传感器信息处理
void DS_18B20_Proc()
{
	T = DS18B20_Read();
}
//ADC信息处理
void ADC_Proc()
{
	Adrc = ADC_Read(0x43);
	Adrc_Pcr = (float)Adrc*5/255;
	Admppr = 2*Adrc_Pcr;
	
}
//串口接收处理函数
void Uart_Proc()
{
	if(Uart_Por==0) return;
	if(Uart_Time>=10)
	{
		Uart_Time = 0;
		Uart_Flag = 0;
		f3000ms_ON = 0;
		f3000ms = 0;
		
		
		if(strcmp(Uart_Buf,"Open")==0)
		{
			f3000ms_ON = 1;
		}
		
		if(strcmp(Uart_Buf,"1")==0)
		{
			printf("C:%bu.%bu",(unsigned char)T,(unsigned char)(T*10)%10);
		}
		if(strcmp(Uart_Buf,"2")==0)
		{
			printf("D:%bu.%bu%buppm",(unsigned char)Admppr,(unsigned char)(Admppr*10)%10,(unsigned char)(Admppr*100)%10);
		}
		
		memset(Uart_Buf,0,Uart_Por);
		Uart_Por = 0;
	}
}

//==========================================

/*调度器定义编配和定义区*/
//调度器结构体声明
typedef struct
{
	void (*task_func)(void);
	unsigned long int rate;//任务执行周期
	unsigned long int last;//上次执行的时间
} task_t;

//结构体数组定义
idata task_t task_number[] = 
	{
		{Led_Proc,1,0},
		{Key_Proc,20,0},
		{Seg_Proc,20,0}, 
		{DS_18B20_Proc,200,0},
		{ADC_Proc,10,0},
		{Uart_Proc,50,0},
		{Mode_proc,5,0}
	};

//任务数量定义	
pdata unsigned char tack_num;


//调度器初始化函数
void tack_Init()
{
	tack_num = sizeof(task_number)/sizeof(task_t);
}

//上从执行时间记录变量
unsigned long int tack_now;
//调度器运行函数
void tack_Run()
{
	unsigned char i;
	
	
	if(Mode_ON==0)
	{
		Key_Proc();
		Mode_Proc();
		return;
	}
	
	for(i = 0;i < tack_num;i++)
	{
		tack_now = uctick;
		
		if(tack_now>=(task_number[i].rate+task_number[i].last))
		{
			task_number[i].last = tack_now;
			task_number[i].task_func();
		}
		
	}
}


/*定时器0中断服务函数*/
void Timer0_Isr(void) interrupt 1
{
	uctick++;
	
	if(Seg_pro++>=8) Seg_pro = 0;
	if(Seg_Buf[Seg_pro]>20) Seg_Loop(Seg_pro,Seg_Buf[Seg_pro]-',',1);
	else Seg_Loop(Seg_pro,Seg_Buf[Seg_pro],0);
	
	
	Led_Loop(ucled);
	
	//串口信息处理
	if(Uart_Flag)
	{
		Uart_Time++;
	}
	
	if(f3000ms_ON)
	{
		f3000ms++;
	}
	if(f3000ms>=3000)
	{
		f3000ms = 0;
		f3000ms_ON = 0;
		printf("Over!");
	}
}


//串口接收中断服务函数
void Uart1_Isr(void) interrupt 4
{
	if (RI)				//检测串口1接收中断
	{
		Uart_Flag = 1;
		Uart_Time =0;
		Uart_Buf[Uart_Por++]=SBUF;
		RI = 0;			//清除串口1接收中断请求位
		
		if(Uart_Por>10)
		{
			Uart_Por = 0;
			memset(Uart_Buf,0,10);
		}
	}
}


void main()
{
	Init();	
	T = DS18B20_Read();	
	Timer0_Init();

	tack_Init();
	Uart1_Init();
	
	while(1)
	{
		tack_Run();
	}
}

