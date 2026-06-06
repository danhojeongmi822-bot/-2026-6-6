/*------ 头文件声明区 ------*/
#include <STC15F2K60S2.H>
#include "Init.h"
#include "Seg.h"
#include "Led.h"
#include "iic.h"
#include "Key.h"
#include "ultrasound.h"

#include "Uart.h"
#include "string.h"
#include "stdio.h"
#include "stdlib.h"

#include "math.h"
/*------ 头文件声明区 ------*/

#define A 10
#define B 11
#define C 12
#define P 13
#define E 14
#define L 15
// 16是熄灭 17是 '-'

/*------ 变量声明区 -------*/

/*------- 按键相关 ------*/
pdata unsigned char Key_Slow_Down = 0;                                                   //按键减速变量
pdata unsigned int Key_Val = 0,Key_Down = 0,Key_Up = 0,Key_Old = 0;                      //按键消抖套装

/*------- 数码管相关 ------*/
pdata unsigned char Seg_Slow_Down = 0;                                                   //数码管减速变量 
pdata unsigned char Seg_Disp_Mode = 0;                                                   //0-坐标 1-速度 2-参数
idata unsigned char Seg_Disp_SubMode1 = 0;                                               //0-R参数 1-B参数
pdata unsigned char Seg_Disp_Pos = 0,Seg_Disp_Buff[8]={16,16,16,16,16,16,16,16};         //数码管索引 数码管显示数组

/*------- 串口相关 ------*/
pdata unsigned char Uart_Index = 0;                                                      //串口数组索引
pdata unsigned char Uart_Rec_String[30]={0};                                             //串口接收数组
pdata unsigned char Uart_Tick = 0;                                                       //串口超时计时

/*------- LED 相关 ------*/
pdata unsigned char ucLed[8]={0,0,0,0,0,0,0,0};                                          //Led灯显示
idata bit Led1_Flash_Flag = 0;                                                           //Led1闪烁标志位
idata unsigned char Led1_Flash_Timer100ms;                                               //Led1闪烁计时
idata bit Led3_Glow_Flag = 0;                                                           //Led3常亮标志位
idata unsigned int Led3_Glow_Timer3s;                                                   //Led3常亮计时

/*------- 频率相关 ------*/
pdata unsigned int Freq = 0;                                                             //频率测量
pdata unsigned char Timer200ms = 0;                                                      //200ms计时
idata unsigned char R_Para10X = 10;                                                      //R参数 10倍放大
idata unsigned char R_Para10X_Control = 10;                                              //R参数控制参数 10倍放大
idata char B_Para = 0;                                                                   //B参数
idata char B_Para_Control = 0;                                                           //B参数控制参数
idata unsigned char B_Para_Control_Abs = 0;                                              //B参数控制参数的绝对值
idata int Sport_V10x = 0;                                                                //行进速度 十倍放大 mm/s

/*------- 距离相关 ------*/
pdata unsigned char Distance = 0;                                                        //距离参数
idata bit Barrier_Flag = 0;                                                              //障碍物标志位

/*------- 运动相关 ------*/
idata unsigned char Sport_State = 0;                                                     //0-空闲 1-运动 2-等待
idata int X_Current = 0,Y_Current = 0;                                                   //当前坐标
idata int X_PurPose = 0,Y_PurPose = 0;                                                   //目的坐标 
idata int X_PurPose_Control = 0,Y_PurPose_Control = 0;                                   //目的坐标控制参数
idata bit PurPose_Flag = 0;                                                              //是否接收到坐标 标志位
idata bit Arrive_Flag = 0;                                                               //到达标志位

idata int X_Start = 0,Y_Start = 0;                                                       //起点坐标保存
idata unsigned int Sport_Length;                                                         //路径长度（起点->终点）
idata float X_Cos = 0,Y_Sin = 0;                                                         //路径角度计算
idata long X_Current1000x = 0, Y_Current1000x = 0;                                       //当前坐标1000倍放大

/*------- ADC 相关 ------*/
pdata unsigned int AD_1_Data10x = 0;                                                     //光敏传感参数
idata bit Day_Flag = 0;                                                                  //日间标志位

/*------ 变量声明区 -------*/

/*------ 按键行为处理 ------*/

void Key_Proc()
{
	if(Key_Slow_Down < 10) return ;
	Key_Slow_Down = 0;
	
	if(P30 == 0) return;
	Key_Val = Key_Read();
	if(P30 == 0) return;
	
	Key_Down = Key_Val & (Key_Val ^ Key_Old);
	Key_Up = ~Key_Val & (Key_Val ^ Key_Old);
	Key_Old = Key_Val;
	
	switch(Key_Down)
	{
		case 1:
			switch(Sport_State)
			{
				case 0:
					if(PurPose_Flag) 
					{
						X_Start = X_Current;
						Y_Start = Y_Current;
						X_Current1000x = (long)X_Current *1000;
						Y_Current1000x = (long)Y_Current *1000;
						Sport_State = 1;
					}
				break;
				
				case 1:
					Sport_State = 2;
				break;
				
				case 2:
					if(!Barrier_Flag) Sport_State = 1;
				break;
			}
		break;
		
		case 2:
			if(!Sport_State) X_Current = Y_Current = 0;
		break;
		
		case 16:
			if(Seg_Disp_Mode == 2)
			{
				R_Para10X = R_Para10X_Control;
				B_Para =  B_Para_Control;
			}
			if(++Seg_Disp_Mode == 3) Seg_Disp_Mode = 0;
		break;
		
		case 32:
			if(Seg_Disp_Mode == 2)
			{
				if(++Seg_Disp_SubMode1 == 2) Seg_Disp_SubMode1 = 0;
			}
		break;
			
		case 256:
			if(Seg_Disp_Mode == 2)
			{
				switch(Seg_Disp_SubMode1)
				{
					case 0:
						if(++R_Para10X_Control == 21) R_Para10X_Control = 10;
					break;
					
					case 1:
						B_Para_Control += 5;
						if(B_Para_Control == 95) B_Para_Control = -90;
					break;
				}
			}
		break;
		
		case 512:
			if(Seg_Disp_Mode == 2)
			{
				switch(Seg_Disp_SubMode1)
				{
					case 0:
						if(--R_Para10X_Control == 9) R_Para10X_Control = 20;
					break;
					
					case 1:
						B_Para_Control -= 5;
						if(B_Para_Control == -95) B_Para_Control =90;
					break;
				}
			}
		break;
	}
	
}

/*------ 按键行为处理 ------*/

/*------ 数据显示处理 ------*/

void Seg_Proc()
{
	if(Seg_Slow_Down < 50) return;
	Seg_Slow_Down = 0;
	
	/*----- 数据处理区 -----*/
	
	/*----- 速度获取 -----*/
	Sport_V10x = (3.14 *(R_Para10X/10.0) * Freq/100 +B_Para)*10;
	if(Sport_V10x < 0) Sport_V10x = 0;
	
	/*----- 运动处理 -----*/
	Sport_Length = sqrt((long)(X_PurPose - X_Start)*(X_PurPose - X_Start) + (long)(Y_PurPose - Y_Start)*(Y_PurPose - Y_Start));
	X_Cos = (float)(X_PurPose - X_Start)/Sport_Length;
	Y_Sin = (float)(Y_PurPose - Y_Start)/Sport_Length;
	
	/*----- 距离获取 -----*/
	Distance = Ultrasound_Read();
	if(Distance < 30)
	{
		Barrier_Flag = 1;
	}
	else
	{
		Barrier_Flag = 0;
	}
	
	if(Barrier_Flag && Sport_State == 1)
		Sport_State = 2;
	
	/*----- AD_DA处理 -----*/
	AD_1_Data10x = AD_Read(0x41)/51.0 *10;
	if(AD_1_Data10x > 12) Day_Flag = 1;
	else Day_Flag = 0;
	
	/*----- 继电器处理 -----*/
	if(Sport_State == 1)
		Relay(1);
	else
		Relay(0);
	
	/*----- LED处理 -----*/
	switch(Sport_State)
	{
		case 0:
			Led1_Flash_Flag = 0;
			ucLed[0] = 0;
		break;
		
		case 1:
			Led1_Flash_Flag = 0;
			ucLed[0] = 1;
		break;
		
		case 2:
			Led1_Flash_Flag = 1;
		break;
	}
	
	if(Sport_State == 1)
	{
		if(!Day_Flag)
			ucLed[1] = 1;
		else
			ucLed[1] = 0; 
	}
	else
		ucLed[1] = 0;
	
	if(Arrive_Flag)
	{
		ucLed[2] = 1;
		Led3_Glow_Flag = 1;
		Arrive_Flag = 0;
	}
	
	Led_Disp(ucLed);
	/*----- 数据处理区 -----*/
	
	switch(Seg_Disp_Mode)
	{
		case 0:
			if(!Sport_State)
			{
				Seg_Disp_Buff[0] = L;
				Seg_Disp_Buff[1] = (X_Current < 100)?16:X_Current/100%10;
				Seg_Disp_Buff[2] = (X_Current < 10)?16:X_Current/10%10;
				Seg_Disp_Buff[3] =  X_Current % 10;
				Seg_Disp_Buff[4] = 17;
				Seg_Disp_Buff[5] = (Y_Current < 100)?16:Y_Current/100%10;
				Seg_Disp_Buff[6] = (Y_Current < 10)?16:Y_Current/10%10;
				Seg_Disp_Buff[7] =  Y_Current % 10;
			}
			else
			{
				Seg_Disp_Buff[0] = L;
				Seg_Disp_Buff[1] = (X_PurPose < 100)?16:X_PurPose/100%10;
				Seg_Disp_Buff[2] = (X_PurPose < 10)?16:X_PurPose/10%10;
				Seg_Disp_Buff[3] =  X_PurPose % 10;
				Seg_Disp_Buff[4] = 17;
				Seg_Disp_Buff[5] = (Y_PurPose < 100)?16:Y_PurPose/100%10;
				Seg_Disp_Buff[6] = (Y_PurPose < 10)?16:Y_PurPose/10%10;
				Seg_Disp_Buff[7] =  Y_PurPose % 10;
			}
		break;
			
		case 1:
			switch(Sport_State)
			{
				case 0:
					Seg_Disp_Buff[0] = E;
					Seg_Disp_Buff[1] = 2;
					Seg_Disp_Buff[2] = 16;
					Seg_Disp_Buff[3] = 17;
					Seg_Disp_Buff[4] = 17;
					Seg_Disp_Buff[5] = 17;
					Seg_Disp_Buff[6] = 17;
					Seg_Disp_Buff[7] = 17;
				break;
				
				case 1:
					Seg_Disp_Buff[0] = E;
					Seg_Disp_Buff[1] = 1;
					Seg_Disp_Buff[2] = 16;
					Seg_Disp_Buff[3] = (Sport_V10x < 10000)?16:Sport_V10x/10000%10;
					Seg_Disp_Buff[4] = (Sport_V10x < 1000)?16:Sport_V10x/1000%10;
					Seg_Disp_Buff[5] = (Sport_V10x < 100)?16:Sport_V10x/100%10;
					Seg_Disp_Buff[6] =  Sport_V10x/10%10 + ',';
					Seg_Disp_Buff[7] =  Sport_V10x%10;
				break;
				
				case 2:
					Seg_Disp_Buff[0] = E;
					Seg_Disp_Buff[1] = 3;
					Seg_Disp_Buff[2] = 16;
					Seg_Disp_Buff[3] = (Distance < 10000)?16:Distance/10000%10;
					Seg_Disp_Buff[4] = (Distance < 1000)?16:Distance/1000%10;
					Seg_Disp_Buff[5] = (Distance < 100)?16:Distance/100%10;
					Seg_Disp_Buff[6] = (Distance < 10)?16:Distance/10%10;
					Seg_Disp_Buff[7] =  Distance % 10;
				break;
			}
		break;
			
		case 2:
			B_Para_Control_Abs = (B_Para_Control < 0)? -B_Para_Control:B_Para_Control;
			Seg_Disp_Buff[0] = P;
			Seg_Disp_Buff[1] = 16;
			Seg_Disp_Buff[2] = R_Para10X_Control/10%10+',';
			Seg_Disp_Buff[3] = R_Para10X_Control%10;
			Seg_Disp_Buff[4] = 16;
			Seg_Disp_Buff[5] = 16;
			Seg_Disp_Buff[6] = 16;
			Seg_Disp_Buff[7] = B_Para_Control_Abs % 10;
			if(B_Para_Control_Abs >=10)
			{
				Seg_Disp_Buff[6] = B_Para_Control_Abs/10%10;
				if(B_Para_Control < 0) Seg_Disp_Buff[5] = 17;
			}
			else
			{
				if(B_Para_Control < 0) Seg_Disp_Buff[6] = 17;
			}
		break;
	}
	
}

/*------ 数据显示处理 ------*/

/*------ 串口数据处理 ------*/

void Uart_Proc()
{
	if(Uart_Index == 0) return;
	if(Uart_Tick < 10) return;
	
	/*----- 数据处理区 -----*/
	
	if(sscanf(Uart_Rec_String,"(%d,%d)",&X_PurPose_Control,&Y_PurPose_Control) == 2)
	{
		if(!Sport_State)
		{
			X_PurPose = X_PurPose_Control;
			Y_PurPose = Y_PurPose_Control;
			PurPose_Flag = 1;
			printf("Got it");
		}
		else
			printf("Busy");
	}
	else if(strcmp(Uart_Rec_String,"?") == 0)
	{
		switch(Sport_State)
		{
			case 0:
				printf("Idle");
			break;
			
			case 1:
				printf("Busy");
			break;
			
			case 2:
				printf("Wait");
			break;
		}
	}
	else if(strcmp(Uart_Rec_String,"#") == 0)
	{
		printf("(%d,%d)",X_Current,Y_Current);
	}
	else
	{
		printf("Error");
	}
		
	
	/*----- 数据处理区 -----*/
	
	memset(Uart_Rec_String,0,Uart_Index);
	Uart_Index = 0;
}

/*------ 串口数据处理 ------*/

/*------ 定时器初始化 ------*/
void Timer1_Init(void)		//1毫秒@12.000MHz
{
	AUXR |= 0x40;			//定时器时钟1T模式
	TMOD &= 0x0F;			//设置定时器模式
	TL1 = 0x20;				//设置定时初始值
	TH1 = 0xD1;				//设置定时初始值
	TF1 = 0;				//清除TF1标志
	TR1 = 1;				//定时器1开始计时
	ET1 = 1;				//使能定时器1中断
	EA = 1;
}

void Timer0_Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0x7F;			//定时器时钟12T模式
	TMOD &= 0xF0;			//设置定时器模式
	TMOD |= 0x05;			//设置定时器模式
	TL0 = 0x00;				//设置定时初始值
	TH0 = 0x00;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
}


/*------ 主函数运行区 ------*/
void main()
{
	System_Init();
	Uart1_Init();
	
	Timer1_Init();
	Timer0_Init();
	while(1)
	{
		Key_Proc();
		Seg_Proc();
		Uart_Proc();
	}
}
/*------ 主函数运行区 ------*/

/*------ 串口中断区 ------*/
void Uart1_Isr(void) interrupt 4
{
	if (RI)				//检测串口1接收中断
	{
		Uart_Tick = 0;
		Uart_Rec_String[Uart_Index++] = SBUF;
		RI = 0;			//清除串口1接收中断请求位
	}
}
/*------ 串口中断区 ------*/

/*------ 定时器运行区 ------*/
void Timer1_Isr(void) interrupt 3
{
	Key_Slow_Down++;
	Seg_Slow_Down++;
	Uart_Tick++;
	
	/*----- 数码管显示 -----*/
	if(++Seg_Disp_Pos == 8) Seg_Disp_Pos = 0;
	if(Seg_Disp_Buff[Seg_Disp_Pos] > 20)
		Seg_Disp(Seg_Disp_Pos + 1,Seg_Disp_Buff[Seg_Disp_Pos] - ',',1);
	else
		Seg_Disp(Seg_Disp_Pos + 1,Seg_Disp_Buff[Seg_Disp_Pos] , 0);
	
	/*----- 频率获取 -----*/
	if(++Timer200ms > 198)
	{
		Timer200ms = 0;
		Freq = ((TH0 << 8) |TL0);
		Freq *= 5;
		TH0 = TL0 = 0;
	}
	
	/*----- LED闪烁 -----*/
	if(Led1_Flash_Flag)
	{
		if(++Led1_Flash_Timer100ms == 100)
		{
			Led1_Flash_Timer100ms = 0;
			ucLed[0] = !ucLed[0];
		}
	}
	
	if(Led3_Glow_Flag)
	{
		if(++Led3_Glow_Timer3s == 3000)
		{
			Led3_Glow_Flag = 0;
			Led3_Glow_Timer3s = 0;
			ucLed[2] = 0;
		}
	}

	/*----- 运动计算 -----*/
	if(Sport_State == 1)
	{
		X_Current1000x += Sport_V10x * X_Cos /10;
		Y_Current1000x += Sport_V10x * Y_Sin /10;
		
		X_Current = X_Current1000x/1000;
		Y_Current = Y_Current1000x/1000;
		if((long)(X_Current-X_PurPose)*(X_Current-X_PurPose) +(long)(Y_Current-Y_PurPose)*(Y_Current-Y_PurPose) <=1)
		{
			X_Current = X_PurPose;
			Y_Current = Y_PurPose;
			
			Arrive_Flag = 1;
			PurPose_Flag = 0;
			Sport_State = 0;
			
			X_Current1000x = (long)X_PurPose * 1000;
			Y_Current1000x = (long)Y_PurPose * 1000;
		}
	}
	
}
/*------ 定时器运行区 ------*/
