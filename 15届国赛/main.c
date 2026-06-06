#include <STC15F2K60S2.H>
#include "GPIO.h"
#include "iic.h"
#include "stdio.h"
#include "string.h"
#include "math.h"
pdata unsigned char ucled[] = {0,0,0,0,0,0,0,0};
pdata unsigned char Seg_idx = 0;
pdata unsigned char Seg_Buf[] = {10,10,10,10,10,10,1,1};
idata unsigned char Seg_Slow = 0,Key_Slow = 0;
idata unsigned char Key_Val = 0,Key_Dome = 0,Key_Up = 0,Key_Old = 0;
idata unsigned char uart_idx = 0;
idata unsigned char uart_buf[30] = {0};
idata unsigned char uart_tick = 0;
idata unsigned int NE555_Tick = 0;
idata unsigned int NE555_number = 100;

pdata unsigned char ADC_Guang = 0;
pdata unsigned char wear_CM = 0;
pdata unsigned char mode = 0; //0 空闲 1等待 2运行
pdata unsigned char ui = 0; //0坐标 1 速度 2 参数·

pdata int X_new = 0,Y_new = 0;//设备坐标
pdata int X_over = 0,Y_over = 0;//目的坐标
pdata unsigned int V_X10 = 0;
float S_XY = 0;//起始坐标到目标坐标的位置
bit S_XY_Flag;//总地址只算一次标志位

pdata char R_X10 = 10;
pdata char B_X1 = 0;
bit RMB = 0;
pdata unsigned char f100ms_Shan = 0;
bit ucled1_shan = 0;
unsigned long int Tick_XY = 0;
bit Tick_start = 0;
unsigned char dt;
unsigned long int Tick = 0;
unsigned char Uart_Over = 0;
bit Uart_Flag = 0;
bit Over_XY;
bit mode2_Flag = 0; //等待状态运行时转换标志位 由按键或者障碍物触发 
unsigned char mode_Slow = 0;//状态任务刷新时间 
bit SOS_Flag;//障碍物已清除标志位


unsigned int X_stat_cm = 0,Y_stat_cm = 0;



// 按键4按下led1以100ms周期闪3000ms
// 按键5按下led以200ms闪2000ms
bit led_1_flag = 0;
bit led_2_flag = 0;
unsigned char f100ms_led1;
unsigned int f3000ms_led1 = 0;
unsigned char f200ms_led2;
unsigned int f2000ms_led2;

//
unsigned int Changan_f1000ms;


bit duoji_falg = 0;
unsigned char f200ms = 0;
unsigned char cont = 0;
//执行运行逻辑
void mode_Proc(void)
{

	if(mode2_Flag)//如果有触发
		mode = 1;//切换等待状态


	//运行结束

	if(mode2_Flag)
		mode = 1;
}

void Sge_Proc(void)
{				
	if(Seg_Slow<80) return;
		Seg_Slow = 0;
	 /******************************/
	wear_CM = wear_Get();
//	if(wear_CM < 30) mode2_Flag = 1;
//	ADC_Guang = ADC_Read(0x43);//题目要求光敏 先用滑变测试
//	V_X10 = (3.14f * R_X10 / 10.0f * NE555_number / 100.0f + B_X1)*10;
//	
//	if(S_XY_Flag == 1)
//	{
//		S_XY = sqrt((X_over-X_stat_cm)*(X_over-X_stat_cm) + (Y_over - Y_stat_cm)*(Y_over - Y_stat_cm));//自动计算两地直线距离	
//		S_XY_Flag = 0;//只执行一次
//		return;
//	}
	printf("%bu,%bu\r\n",wear_CM,wear_CM);
	
	 /******************************/
	
	switch(ui)
	{
		case 0://坐标界面
			if(mode==1||mode==2)//等待||运行
			{
				Seg_Buf[0] = 12;//L
				Seg_Buf[1] = X_over<100?10:X_over/100;
				Seg_Buf[2] = X_over<10?10:X_over/10%10;
				Seg_Buf[3] = X_over%10;
				Seg_Buf[4] = 11;//-
				Seg_Buf[5] = Y_over<100?10:Y_over/100;
				Seg_Buf[6] = Y_over<10?10:Y_over/10%10;
				Seg_Buf[7] = Y_over%10;
			}else//空闲
			{
				Seg_Buf[0] = 12;
				Seg_Buf[1] = X_new<100?10:X_new/100;
				Seg_Buf[2] = X_new<10?10:X_new/10%10;
				Seg_Buf[3] = X_new%10;
				Seg_Buf[4] = 11;
				Seg_Buf[5] = Y_new<100?10:Y_new/100;;
				Seg_Buf[6] = Y_new<10?10:Y_new/10%10;
				Seg_Buf[7] = Y_new%10;
			}

			break;
		case 1://速度界面
			switch(mode)
			{
				case 0:		//空闲
					Seg_Buf[0] = 13;//E
					Seg_Buf[1] = 2;
					Seg_Buf[2] = 10;
					Seg_Buf[3] = 11;
					Seg_Buf[4] = 11;
					Seg_Buf[5] = 11;
					Seg_Buf[6] = 11;
					Seg_Buf[7] = 11;
				break;
				case 1://等待
					Seg_Buf[0] = 13;//E
					Seg_Buf[1] = 3;
					Seg_Buf[2] = 10;
					Seg_Buf[3] = 10;
					Seg_Buf[4] = 10;
					Seg_Buf[5] = 10;
					Seg_Buf[6] = 10;
					Seg_Buf[7] = 10;
				break;
				case 2://运行
					Seg_Buf[0] = 13;//E
					Seg_Buf[1] = 1;
					Seg_Buf[2] = 10;
					Seg_Buf[3] = V_X10<10000?10:V_X10/10000;
					Seg_Buf[4] = V_X10<1000?10 :V_X10/1000%10;
					Seg_Buf[5] = V_X10<100?10:V_X10/100%10;
					Seg_Buf[6] = V_X10<10?10:V_X10/10%10;
					Seg_Buf[7] = V_X10%10;
				break;
			}

			break;
		case 2://参数界面	
			Seg_Buf[0] = 14;//P
			Seg_Buf[1] = 10;
			Seg_Buf[2] = R_X10 / 10+',';
			Seg_Buf[3] = R_X10 % 10;
			Seg_Buf[4] = 10;
		    Seg_Buf[5] = B_X1 < 0 && B_X1 <= -10 ? 11 : 10;
		if(B_X1 < 0 && B_X1 > -10)
		{
			Seg_Buf[6] = 11;
			Seg_Buf[7] = -B_X1 % 10;
		}else if(B_X1 < 0 && B_X1 <= -10)
				{
					Seg_Buf[6] = -B_X1 / 10;
					Seg_Buf[7] = -B_X1 % 10;
				}else
			{
				Seg_Buf[6] = B_X1 / 10;
				Seg_Buf[7] = B_X1 % 10;
			}

			break;
	}
	
	/***********************************/
	switch(mode)
	{
		case 0:
			ucled[0] = 0;
			f100ms_Shan = 0;
		break;
		case 1:
			ucled[0] = 1;
			f100ms_Shan = 0;
		break;
		case 2:
			ucled[0] = ucled1_shan;
		break;
	}

}

unsigned char PWM_cont  = 0;
unsigned char PWM_cmpt = 6;


void Key_Proc(void)
{
	if(Key_Slow < 10) return;
		Key_Slow = 0;
	if(P30==0) return;
	Key_Val = Key_Get();
	if(P30==0) return;

	Key_Dome = Key_Val & (Key_Val^Key_Old);
	Key_Up = ~Key_Val & (Key_Val^Key_Old);
	Key_Old = Key_Val;
	/*****************************/

	
	
	if(Key_Up==8)
	{
		if(Changan_f1000ms>1000)
		{
			ucled[7] = ~ucled[7];
		}
		Changan_f1000ms = 0;
	}
	
	if(Key_Dome==9)
	{
		f200ms = 0;
		cont++;	
		duoji_falg  = 1;
	}
	
	if(f200ms>200)
	{
		if(cont==2)
			ucled[5] = ~ucled[5];
		duoji_falg = 0;
		cont = 0;
	}
	
//	switch(Key_Dome)
//	{
//		case 4:
//			if(Over_XY&&mode==0)
//			{
//				X_stat_cm = X_new; //记录起始位置
//				Y_stat_cm = Y_new;
//				mode = 2;//切换到运行状态 
//				S_XY_Flag = 1;//启动标志
//			}
//			if(mode==2)
//			{

//			}
//			if(mode==1)//等待状态下
//			{
//				if(SOS_Flag==1&&wear_CM>30)//如果障碍物已清除而且
//				{
//					mode2_Flag = 0;
//					mode = 2;//运行状态					
//				}
//			}
//			break;
//		case 5:
//			if(mode==0)
//				X_new = Y_new = 0;
//			break;
//		case 8:
//			RMB = 0;
//			ui = ++ui % 3;
//			break;
//		case 9:
//			if(ui==2)
//				RMB = !RMB;
//			break;
//		case 12:
//			if(ui==2&&RMB==0)
//				R_X10 = R_X10 >= 20 ? 20 :R_X10+1;
//			if(ui==2&&RMB==1)
//				B_X1 = B_X1 >= 90 ? 90 :B_X1+5;
//			break; 
//		case 13:			
//			if(ui==2&&RMB==0)
//				R_X10 = R_X10 <= 10 ? 10 :R_X10-1;
//			if(ui==2&&RMB==1)
//				B_X1 = B_X1 <= -90 ? -90 :B_X1-5;
//			break;
//	}
//	


if(Key_Dome==4)
	led_1_flag =1;
	
if(Key_Dome==12)
{
	PWM_cmpt = ++PWM_cmpt%10;
}
}


void Uart_Proc(void)
{
	unsigned int X_over_temp,Y_over_temp;
	unsigned char ccc[] = {'?'};

	if(uart_tick<10) return;
	if(uart_idx==0) return;

	
	Uart_Over = sscanf(uart_buf,"(%d,%d)",&X_over_temp,&Y_over_temp);
	if(Uart_Over==2&&X_over_temp<=999&&X_over_temp>=0&&Y_over_temp<=999&&Y_over_temp>=0)
	{
		X_over = X_over_temp;
		Y_over = Y_over_temp;
		printf("Got it");
		Over_XY = 1;//已设定目的坐标
	}
	if(strcmp(uart_buf,ccc)==0)
	{
		switch(mode)
		{
			case 0:
				printf("ldle");
				break;
			case 1:
				printf("Wait");
				break;
			case 2:
				printf("Busy");
				break;
		}
	}
	
	memset(uart_buf,0,uart_idx);
	uart_idx = 0;
	
}


void Uart1_Isr(void) interrupt 4
{

	if (RI)				//检测串口1接收中断
	{
		uart_tick = 0;
		uart_buf[uart_idx++] = SBUF;
		RI = 0;			//清除串口1接收中断请求位
	}
}
unsigned long X_new_mm;
unsigned long Y_new_mm;
bit Over_Flag = 0;//到达标志位
bit ccc;

void Timer1_Isr(void) interrupt 3
{
	Seg_Slow++; Key_Slow++;
	uart_tick++;mode_Slow++;
	Seg_idx = ++Seg_idx%8;
	if(Seg_Buf[Seg_idx]>20)
		Seg_Loop(Seg_idx,Seg_Buf[Seg_idx] - ',',1);
	else
		Seg_Loop(Seg_idx,Seg_Buf[Seg_idx],0);
	Led_Loop(ucled);
	
	NE555_Tick++;
	if(++NE555_Tick>=1000)
	{
		NE555_Tick = 0;
		NE555_number = TH0<<8|TL0;
		TH0 = TL0 =0;
	}

	
	if(mode==2)
		f100ms_Shan++;
	if(f100ms_Shan>=100)
	{
		f100ms_Shan = 0;
		ucled1_shan = !ucled1_shan;
	}
	
	
	///////////
	Tick++;
	
	
	//运动计算
	if(mode==2)
	{
		X_new += V_X10 / 10 * (X_over - X_stat_cm) / S_XY ;//*1ms
		Y_new += V_X10 / 10 * (Y_over - Y_stat_cm) / S_XY ;//*1ms
	}
	
	if(((X_new - X_over)*(X_new - X_over) + (Y_new - Y_over)*(Y_new - Y_over))<= 1)
	{
		X_new = X_over;
		Y_new = Y_over;
		Tick_XY = 0;
		mode = 0;//切换空闲
		Over_Flag = 1;
		Over_XY = 0;//没有接收坐标
	}
	
	ucled[0] = ccc;
	if(led_1_flag)
		if(f3000ms_led1++<3000)
		{
			if(f100ms_led1++>100)
			{
				ccc = !ccc;
				f100ms_led1 = 0;
			}
		}
	if(f3000ms_led1>3000)
	{
		led_1_flag = 0;
		f3000ms_led1 = 0;
		f100ms_led1 = 0;
		ccc = 0;
	}
	
	if(Key_Val==8)
	{
		Changan_f1000ms++;
		if(Changan_f1000ms>1000)
		{
			Changan_f1000ms = 1001;
			ucled[7] = 1;
		}
			
	}
	
	
	if(duoji_falg)
		f200ms++;
	else
		f200ms = 0;
	
	
	if(++PWM_cont==10)
		PWM_cont = 0;
	if(PWM_cont<PWM_cmpt)
		ucled[4] = 1;
	else
		ucled[4] = 0;
	
	
}


void main(void)
{
	Init();
	Timer1_Init();
	Uart1_Init();
	Timer0_Init();
	while(1)
	{
		Sge_Proc();
		Key_Proc();
		Uart_Proc();
		mode_Proc();

	}
}


