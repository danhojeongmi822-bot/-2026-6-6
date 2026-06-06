#include <STC15F2K60S2.H>
#include "key.h"
#include "led.h"
#include "seg.h"
#include "init.h"
#include "iic.h"
#include "ultrasound.h"
#include "filtering.h"

/* 变量 */
idata unsigned long int uwTick = 0;	 // 定时器
idata unsigned int Time_1s_Freq = 0; // 测频计时1s
// 按键
idata unsigned char Key_Val, Key_Old, Key_Down, Key_Up;
// LED
pdata unsigned char ucLed[8] = {0, 0, 0, 0, 0, 0, 0, 0};
// 数码管
pdata unsigned char Seg_Buf[8] = {10, 10, 10, 10, 10, 10, 10, 10};
idata unsigned char Seg_Pos = 0;
// 频率
idata unsigned int Freq_Value = 0; // 采集频率

idata unsigned char Seg_Show_Mode = 0;	// 界面显示 0 频率 1 湿度 2 测距 3 参数
idata bit Freq_Show_Mode = 0;			// 频率单位 0 Hz 1 kHz
idata bit Distance_Show_Mode = 0;		// 距离单位 0 cm 1 m
idata unsigned char Para_Show_Mode = 0; // 参数界面 0 频率 1 湿度 2 距离

idata unsigned char Humidity_Value = 0;			  // 湿度数据
idata unsigned char Distance_Value = 0;			  // 距离数据
idata unsigned char Freq_Para_Khz_10x = 90;		  // 频率参数(kHz)的十倍 10~120 步进5
idata unsigned char Humidity_Para = 40;			  // 湿度参数 10~60 步进10
idata unsigned char Distance_Para_M_10x = 6;	  // 距离参数(m)的十倍 1~12 步进1
idata unsigned char Freq_Para_Khz_Ctrl_10x = 0;	  // 频率参数(kHz)控制值的十倍 10~120 步进5
idata unsigned char Humidity_Para_Ctrl = 0;		  // 湿度参数控制值 10~60 步进10
idata unsigned char Distance_Para_M_Ctrl_10x = 0; // 距离参数(m)控制值的十倍 1~12 步进1

idata unsigned char Pwm_Period = 0;	 // pwm调光周期 10就是1ms
idata unsigned char Pwm_Compare = 2; // pwm 调光比较值 0 就是 0% 1 就是 10%

idata unsigned char Time_100Ms_Freq_Show = 0;	  // 100ms闪烁 频率界面
idata unsigned char Time_100Ms_Humidity_Show = 0; // 100ms闪烁 湿度界面
idata unsigned char Time_100Ms_Distance_Show = 0; // 100ms闪烁 距离界面
idata bit Led_Freq_Light = 0;					  // 频率界面闪烁标志
idata bit Led_Humidity_Light = 0;				  // 湿度界面闪烁标志
idata bit Led_Distance_Light = 0;				  // 距离界面闪烁标志

idata unsigned char Relay_Num = 0; // 继电器开关次数(只需要写入)

idata unsigned int Time_1s_Press = 0; // 检测长按的1s
idata bit Long_Press_Flag = 0;		  // 长按标志

idata bit Relay_Work = 0; // 继电器是否工作
idata bit Relay_Work_Old = 0;
/* 按键 */
void Key_Proc()
{
	Key_Val = Key_Read();
	Key_Down = Key_Val & (Key_Val ^ Key_Old);
	Key_Up = ~Key_Val & (Key_Val ^ Key_Old);
	Key_Old = Key_Val;
	switch (Seg_Show_Mode)
	{
	case 0:
		/* 频率界面 */
		if (Key_Down == 4)
			Seg_Show_Mode = 1;
		if (Key_Down == 7)
			Freq_Show_Mode ^= 1;
		break;
	case 1:
		/* 湿度界面 */
		if (Key_Down == 4)
		{
			Seg_Show_Mode = 2;
			Distance_Show_Mode = 0; // 保证单位为cm
		}
		if (Key_Down == 7)
			Long_Press_Flag = 1;
		if (Key_Up == 7)
		{
			if (Time_1s_Press >= 1000)
			{
				Relay_Num = 0;
				EEPROM_Write(&Relay_Num, 0, 1);
			}
			Long_Press_Flag = 0;
		}
		break;
	case 2:
		/* 测距界面 */
		if (Key_Down == 4)
		{
			Seg_Show_Mode = 3;
			Para_Show_Mode = 0;
			Freq_Para_Khz_Ctrl_10x = Freq_Para_Khz_10x;
			Humidity_Para_Ctrl = Humidity_Para;
			Distance_Para_M_Ctrl_10x = Distance_Para_M_10x;
		}
		if (Key_Down == 6)
			Distance_Show_Mode ^= 1;
		break;
	case 3:
		/* 参数界面 */
		if (Key_Down == 4)
		{
			Seg_Show_Mode = 0;
			Freq_Show_Mode = 0; // 保证单位为Hz
			Freq_Para_Khz_10x = Freq_Para_Khz_Ctrl_10x;
			Humidity_Para = Humidity_Para_Ctrl;
			Distance_Para_M_10x = Distance_Para_M_Ctrl_10x;
		}
		if (Key_Down == 5)
			Para_Show_Mode = (++Para_Show_Mode) % 3;
		switch (Para_Show_Mode)
		{
		case 0:
			/* 频率参数 */
			if (Key_Down == 6)
				Freq_Para_Khz_Ctrl_10x = (Freq_Para_Khz_Ctrl_10x == 120)
											 ? 10
											 : Freq_Para_Khz_Ctrl_10x + 5;
			if (Key_Down == 7)
				Freq_Para_Khz_Ctrl_10x = (Freq_Para_Khz_Ctrl_10x == 10)
											 ? 120
											 : Freq_Para_Khz_Ctrl_10x - 5;
			break;
		case 1:
			/* 湿度参数 */
			if (Key_Down == 6)
				Humidity_Para_Ctrl = (Humidity_Para_Ctrl == 60)
										 ? 10
										 : Humidity_Para_Ctrl + 10;
			if (Key_Down == 7)
				Humidity_Para_Ctrl = (Humidity_Para_Ctrl == 10)
										 ? 60
										 : Humidity_Para_Ctrl - 10;
			break;
		case 2:
			/* 距离参数 */
			if (Key_Down == 6)
				Distance_Para_M_Ctrl_10x = (Distance_Para_M_Ctrl_10x == 12)
											   ? 1
											   : Distance_Para_M_Ctrl_10x + 1;
			if (Key_Down == 7)
				Distance_Para_M_Ctrl_10x = (Distance_Para_M_Ctrl_10x == 1)
											   ? 12
											   : Distance_Para_M_Ctrl_10x - 1;
			break;
		}
		break;
	}
}

/* 数码管 */
void Seg_Proc()
{
	switch (Seg_Show_Mode)
	{
	case 0:
		/* 频率界面 */
		Seg_Buf[0] = 11; // F
		Seg_Buf[1] = 10;
		Seg_Buf[2] = 10;
		// 显示单位Hz
		if (Freq_Show_Mode == 0)
		{
			Seg_Buf[3] = (Freq_Value / 10000 == 0)
							 ? 10
							 : Freq_Value / 10000;
			Seg_Buf[4] = ((Freq_Value / 1000 % 10 == 0) && (Seg_Buf[3] == 10))
							 ? 10
							 : Freq_Value / 1000 % 10;
			Seg_Buf[5] = ((Freq_Value / 100 % 10 == 0) && (Seg_Buf[4] == 10))
							 ? 10
							 : Freq_Value / 100 % 10;
			Seg_Buf[6] = ((Freq_Value / 10 % 10 == 0) && (Seg_Buf[5] == 10))
							 ? 10
							 : Freq_Value / 10 % 10;
			Seg_Buf[7] = Freq_Value % 10;
		}
		// 显示单位kHz
		else
		{
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = (Freq_Value / 10000 == 0)
							 ? 10
							 : Freq_Value / 10000;
			Seg_Buf[6] = Freq_Value / 1000 % 10 + ',';
			Seg_Buf[7] = Freq_Value / 100 % 10;
		}
		break;
	case 1:
		/* 湿度界面 */
		Seg_Buf[0] = 12; // H
		Seg_Buf[1] = 10;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		Seg_Buf[5] = 10;
		Seg_Buf[6] = Humidity_Value / 10 % 10;
		Seg_Buf[7] = Humidity_Value % 10;
		break;
	case 2:
		/* 测距界面 */
		Seg_Buf[0] = 13; // A
		Seg_Buf[1] = 10;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		// 单位为cm
		if (Distance_Show_Mode == 0)
		{
			Seg_Buf[5] = (Distance_Value / 100 == 0)
							 ? 10
							 : Distance_Value / 100;
			Seg_Buf[6] = ((Distance_Value / 10 % 10 == 0) && (Seg_Buf[5] == 10))
							 ? 10
							 : Distance_Value / 10 % 10;
			Seg_Buf[7] = Distance_Value % 10;
		}
		// 单位为m
		else
		{
			Seg_Buf[5] = Distance_Value / 100 + ',';
			Seg_Buf[6] = Distance_Value / 10 % 10;
			Seg_Buf[7] = Distance_Value % 10;
		}
		break;
	case 3:
		/* 参数界面 */
		Seg_Buf[0] = 14; // P
		Seg_Buf[1] = Para_Show_Mode + 1;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		switch (Para_Show_Mode)
		{
		case 0:
			/* 频率参数 */
			Seg_Buf[5] = (Freq_Para_Khz_Ctrl_10x / 100 == 0)
							 ? 10
							 : Freq_Para_Khz_Ctrl_10x / 100;
			Seg_Buf[6] = Freq_Para_Khz_Ctrl_10x / 10 % 10 + ',';
			Seg_Buf[7] = Freq_Para_Khz_Ctrl_10x % 10;

			break;
		case 1:
			/* 湿度参数 */
			Seg_Buf[5] = 10;
			Seg_Buf[6] = Humidity_Para_Ctrl / 10;
			Seg_Buf[7] = Humidity_Para_Ctrl % 10;
			break;
		case 2:
			/* 距离参数 */
			Seg_Buf[5] = 10;
			Seg_Buf[6] = Distance_Para_M_Ctrl_10x / 10 + ',';
			Seg_Buf[7] = Distance_Para_M_Ctrl_10x % 10;
			break;
		}
		break;
	}
}

/* LED */
void Led_Proc()
{
	// 如果在参数界面
	if (Seg_Show_Mode == 3)
	{
		ucLed[0] = Led_Freq_Light;
		ucLed[1] = Led_Humidity_Light;
		ucLed[2] = Led_Distance_Light;
	}
	// 如果不在参数界面
	else
	{
		ucLed[0] = (Seg_Show_Mode == 0);
		ucLed[1] = (Seg_Show_Mode == 1);
		ucLed[2] = (Seg_Show_Mode == 2);
	}
	ucLed[3] = (Freq_Value > Freq_Para_Khz_10x * 100);
	ucLed[4] = (Humidity_Value > Humidity_Para);
	ucLed[5] = (Distance_Value > Distance_Para_M_10x * 10);
	Led_Disp(ucLed);
	Relay_Work = (Distance_Value > Distance_Para_M_10x * 10);
	if (Relay_Work != Relay_Work_Old)
	{
		Relay(Relay_Work);
		Relay_Num++;
		EEPROM_Write(&Relay_Num, 0, 1);
		Relay_Work_Old = Relay_Work;
	}
}

/* AD_DA */
void AD_DA()
{
	unsigned char temp;
	float da_temp;
	temp = Ad_Read(0x43);
	Humidity_Value = 100 * temp / 255;
	if (Humidity_Para > Humidity_Value)
		Da_Write(1 * 51);
	else if (Humidity_Value > 80)
		Da_Write(5 * 51);
	else
	{
		da_temp = 4 * (float)(80 - Humidity_Value) / (float)(80 - Humidity_Para);
		Da_Write(da_temp * 51);
	}
}

/* 超声波 */
void Get_Distance()
{
	unsigned char temp;
	temp=Ut_Wave_Data();
	if (temp != 0)
		Distance_Value = Moving_Average_Filter(temp);
}

/* 定时器 */
void Timer0_Init(void) //@12.000MHz
{
	AUXR &= 0x7F; // 定时器时钟12T模式
	TMOD &= 0xF0; // 设置定时器模式
	TMOD |= 0x05;
	TL0 = 0; // 设置定时初始值
	TH0 = 0; // 设置定时初始值
	TF0 = 0; // 清除TF0标志
	TR0 = 1; // 定时器0开始计时
}

void Timer1_Init(void) // 1毫秒@12.000MHz
{
	AUXR &= 0xBF; // 定时器时钟12T模式
	TMOD &= 0x0F; // 设置定时器模式
	TL1 = 0x18;	  // 设置定时初始值
	TH1 = 0xFC;	  // 设置定时初始值
	TF1 = 0;	  // 清除TF1标志
	TR1 = 1;	  // 定时器1开始计时
	ET1 = 1;	  // 使能定时器1中断
	EA = 1;
}

void Timer1_Isr(void) interrupt 3
{
	uwTick++;
	Seg_Pos = (++Seg_Pos) % 8;
	if (Seg_Buf[Seg_Pos] > 20)
		Seg_Disp(Seg_Pos, Seg_Buf[Seg_Pos] - ',', 1);
	else
		Seg_Disp(Seg_Pos, Seg_Buf[Seg_Pos], 0);
	if (++Time_1s_Freq == 1000)
	{
		Time_1s_Freq = 0;
		Freq_Value = TH0 << 8 | TL0;
		TH0 = TL0 = 0;
		if (Freq_Value > Freq_Para_Khz_10x * 100)
			Pwm_Compare = 8;
		else
			Pwm_Compare = 2;
	}
	if (Long_Press_Flag)
	{
		if (++Time_1s_Press >= 1000)
			Time_1s_Press = 1001;
	}
	else
		Time_1s_Press = 0;

	if (Seg_Show_Mode == 3)
	{
		switch (Para_Show_Mode)
		{
		case 0:
			/* 频率界面 */
			Time_100Ms_Humidity_Show = 0;
			Time_100Ms_Distance_Show = 0;
			Led_Humidity_Light = 0;
			Led_Distance_Light = 0;
			if (++Time_100Ms_Freq_Show == 100)
			{
				Led_Freq_Light ^= 1;
				Time_100Ms_Freq_Show = 0;
			}
			break;
		case 1:
			/* 湿度界面 */
			Time_100Ms_Freq_Show = 0;
			Time_100Ms_Distance_Show = 0;
			Led_Freq_Light = 0;
			Led_Distance_Light = 0;
			if (++Time_100Ms_Humidity_Show == 100)
			{
				Led_Humidity_Light ^= 1;
				Time_100Ms_Humidity_Show = 0;
			}
			break;
		case 2:
			/* 距离界面 */
			Time_100Ms_Humidity_Show = 0;
			Time_100Ms_Freq_Show = 0;
			Led_Humidity_Light = 0;
			Led_Freq_Light = 0;
			if (++Time_100Ms_Distance_Show == 100)
			{
				Led_Distance_Light ^= 1;
				Time_100Ms_Distance_Show = 0;
			}
			break;
		}
	}
	else
	{
		Time_100Ms_Freq_Show = 0;
		Time_100Ms_Humidity_Show = 0;
		Time_100Ms_Distance_Show = 0;
		Led_Freq_Light = 0;
		Led_Humidity_Light = 0;
		Led_Distance_Light = 0;
	}
}

void Timer2_Init(void) // 100微秒@12.000MHz
{
	AUXR &= 0xFB; // 定时器时钟12T模式
	T2L = 0x9C;	  // 设置定时初始值
	T2H = 0xFF;	  // 设置定时初始值
	AUXR |= 0x10; // 定时器2开始计时
	IE2 |= 0x04;  // 使能定时器2中断
	EA = 1;
}

void Timer2_Isr(void) interrupt 12
{
	Pwm_Period = (++Pwm_Period) % 10; // 0~9
	Motor(Pwm_Period < 10 - Pwm_Compare);
}

/* 调度器 */
typedef struct
{
	void (*task_func)(void);   // 任务函数
	unsigned long int rate_ms; // 任务周期
	unsigned long int last_ms; // 任务最后运行的时间
} task_t;

idata task_t Scheduler_Task[] =
	{
		{Led_Proc, 1, 0},
		{Key_Proc, 10, 0},
		{Seg_Proc, 180, 0},
		{AD_DA, 160, 0},
		{Get_Distance, 100, 0}};

idata unsigned char task_num;

void Scheduler_Init()
{
	task_num = sizeof(Scheduler_Task) / sizeof(task_t);
}

void Scheduler_Run()
{
	unsigned char i;
	for (i = 0; i < task_num; i++)
	{
		unsigned long int now_time = uwTick;
		if (now_time >= Scheduler_Task[i].rate_ms + Scheduler_Task[i].last_ms)
		{
			Scheduler_Task[i].last_ms = now_time;
			Scheduler_Task[i].task_func();
		}
	}
}

void main()
{
	System_Init();
	Timer0_Init();
	Scheduler_Init();
	Timer2_Init();
	Timer1_Init();
	while (1)
	{
		Scheduler_Run();
	}
}