#include <STC15F2K60S2.H>
#include "key.h"
#include "led.h"
#include "seg.h"
#include "init.h"
#include "iic.h"
#include "onewire.h"
#include "ds1302.h"
#include "intrins.h"

/* 变量 */
idata unsigned long int uwTick = 0; // 计时器
idata unsigned int Time_1s = 0;		// 定时1s
// 按键
idata unsigned char Key_Val, Key_Old, Key_Down, Key_Up;
// LED
pdata unsigned char ucLed[8] = {0, 0, 0, 0, 0, 0, 0, 0};
// 数码管
idata unsigned char Seg_Pos = 0;
pdata unsigned char Seg_Buf[8] = {10, 10, 10, 10, 10, 10, 10, 10};
// 频率
idata unsigned int Freq = 0;
// 时钟
idata unsigned char ucRtc[3] = {0, 0, 0};

idata unsigned char Seg_Show_Mode = 0;	// 界面显示 0 时间 1 回显 2 参数
idata unsigned char Echo_Show_Mode = 0; // 回显界面 0 温度 1 湿度 2 时间
idata bit Triggered_Acquisition = 0;	// 触发采集 0 不触发 1 触发

idata unsigned char Temperature_Value = 0;		// 温度采集值
idata unsigned char Temperature_MAX = 0;		// 温度最大值
idata unsigned int Temperature_Average_10x = 0; // 温度平均值10倍
idata unsigned char Temperature_Para = 30;		// 温度参数
idata unsigned char Temperature_Para_Ctrl = 0;	// 温度参数控制值

idata unsigned char Humidity_Value = 0;			  // 湿度采集值
idata unsigned char Humidity_MAX = 0;			  // 湿度最大值
idata unsigned int Humidity_Average_10x = 0;	  // 湿度平均值10倍
idata unsigned char Triggered_Rtc[3] = {0, 0, 0}; // 采集时间

idata unsigned int Time_3s = 0;			 // 3s定时，采集界面
idata bit Humidity_Acquisitioned = 1;	 // 湿度采集完成
idata bit Temperature_Acquisitioned = 1; // 温度采集完成
idata bit Entry_Data = 0;				 // 数据录入完成
idata unsigned char Triggered_Num = 0;	 // 采集次数
idata bit Error_Acquisition_Flag = 0;	 // 无效采集 0 有效 1 无效
idata bit Hot_Temperature = 0;			 // 温度大于温度参数
idata bit Up_Temperature_Humidity = 0;	 // 温湿度均升高
idata unsigned char Time_100Ms = 0;		 // 100ms闪烁定时
idata bit Light_Flag = 0;				 // 闪烁标志

idata bit Long_Press_Flag = 0;	// 检测长按
idata unsigned int Time_2s = 0; // 2s定时

idata unsigned char Voltage_Light_Value_Old = 0; // 上次光敏电阻采集值

/* 按键 */
void Key_Proc()
{
	Key_Val = Key_Read();
	Key_Down = Key_Val & (Key_Val ^ Key_Old);
	Key_Up = ~Key_Val & (Key_Val ^ Key_Old);
	Key_Old = Key_Val;
	// 没有触发采集
	if (Triggered_Acquisition == 0)
	{
		if (Key_Down == 4)
		{
			// 时间界面，保证下一个是温度回显
			if (Seg_Show_Mode == 0)
				Echo_Show_Mode = 0;
			// 回显界面，真实给控制
			if (Seg_Show_Mode == 1)
				Temperature_Para_Ctrl = Temperature_Para;
			// 参数界面，控制给真实
			if (Seg_Show_Mode == 2)
				Temperature_Para = Temperature_Para_Ctrl;
			Seg_Show_Mode = (++Seg_Show_Mode) % 3;
		}
		if (Key_Down == 5)
		{
			Echo_Show_Mode = (++Echo_Show_Mode) % 3;
		}
		if (Seg_Show_Mode == 2)
		{
			if (Key_Down == 8)
				Temperature_Para_Ctrl = (Temperature_Para_Ctrl == 99) ? 0 : Temperature_Para_Ctrl + 1;
			if (Key_Down == 9)
				Temperature_Para_Ctrl = (Temperature_Para_Ctrl == 0) ? 99 : Temperature_Para_Ctrl - 1;
		}
		// 处于时间回显子页面
		if ((Seg_Show_Mode == 1) && (Echo_Show_Mode == 2))
		{
			if (Key_Down == 9)
				Long_Press_Flag = 1;
			if (Key_Up == 9)
			{
				if (Time_2s >= 2000)
				{
					Temperature_Value = 0;
					Temperature_Average_10x = 0;
					Temperature_MAX = 0;

					Humidity_Value = 0;
					Humidity_Average_10x = 0;
					Humidity_MAX = 0;

					Triggered_Rtc[0] = 0;
					Triggered_Rtc[1] = 0;
					Triggered_Rtc[2] = 0;

					Triggered_Num = 0;
				}
				Long_Press_Flag = 0;
			}
		}
	}
}

/* 数码管 */
void Seg_Proc()
{
	// 没有触发采集，正常显示
	if (Triggered_Acquisition == 0)
	{
		switch (Seg_Show_Mode)
		{
		case 0:
			/* 时间界面 */
			Seg_Buf[0] = ucRtc[0] / 10;
			Seg_Buf[1] = ucRtc[0] % 10;
			Seg_Buf[2] = 11; //-
			Seg_Buf[3] = ucRtc[1] / 10;
			Seg_Buf[4] = ucRtc[1] % 10;
			Seg_Buf[5] = 11; //-
			Seg_Buf[6] = ucRtc[2] / 10;
			Seg_Buf[7] = ucRtc[2] % 10;
			break;
		case 1:
			/* 回显界面 */
			switch (Echo_Show_Mode)
			{
			case 0:
				/* 温度回显界面 */
				Seg_Buf[0] = 12; // C
				Seg_Buf[1] = 10;
				// 如果采集次数为0，灭
				Seg_Buf[2] = (Triggered_Num == 0) ? 10 : Temperature_MAX / 10 % 10;
				Seg_Buf[3] = (Triggered_Num == 0) ? 10 : Temperature_MAX % 10;
				Seg_Buf[4] = (Triggered_Num == 0) ? 10 : 11; //-
				Seg_Buf[5] = (Triggered_Num == 0) ? 10 : Temperature_Average_10x / 100 % 10;
				Seg_Buf[6] = (Triggered_Num == 0) ? 10 : Temperature_Average_10x / 10 % 10 + ',';
				Seg_Buf[7] = (Triggered_Num == 0) ? 10 : Temperature_Average_10x % 10;
				break;
			case 1:
				/* 湿度回显界面 */
				Seg_Buf[0] = 13; // H
				Seg_Buf[1] = 10;
				// 如果采集次数为0，灭
				Seg_Buf[2] = (Triggered_Num == 0) ? 10 : Humidity_MAX / 10 % 10;
				Seg_Buf[3] = (Triggered_Num == 0) ? 10 : Humidity_MAX % 10;
				Seg_Buf[4] = (Triggered_Num == 0) ? 10 : 11; //-
				Seg_Buf[5] = (Triggered_Num == 0) ? 10 : Humidity_Average_10x / 100 % 10;
				Seg_Buf[6] = (Triggered_Num == 0) ? 10 : Humidity_Average_10x / 10 % 10 + ',';
				Seg_Buf[7] = (Triggered_Num == 0) ? 10 : Humidity_Average_10x % 10;
				break;
			case 2:
				/* 时间回显界面 */
				Seg_Buf[0] = 14; // F
				Seg_Buf[1] = Triggered_Num / 10 % 10;
				Seg_Buf[2] = Triggered_Num % 10;
				// 如果采集次数为0，灭
				Seg_Buf[3] = (Triggered_Num == 0) ? 10 : Triggered_Rtc[0] / 10;
				Seg_Buf[4] = (Triggered_Num == 0) ? 10 : Triggered_Rtc[0] % 10;
				Seg_Buf[5] = (Triggered_Num == 0) ? 10 : 11; //-
				Seg_Buf[6] = (Triggered_Num == 0) ? 10 : Triggered_Rtc[1] / 10;
				Seg_Buf[7] = (Triggered_Num == 0) ? 10 : Triggered_Rtc[1] % 10;
				break;
			}
			break;

		case 2:
			/* 参数界面 */
			Seg_Buf[0] = 15; // P
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = Temperature_Para_Ctrl / 10;
			Seg_Buf[7] = Temperature_Para_Ctrl % 10;
			break;
		}
	}
	// 采集触发
	else
	{
		Seg_Buf[0] = 16; // E
		Seg_Buf[1] = 10;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = Temperature_Value / 10 % 10;
		Seg_Buf[4] = Temperature_Value % 10;
		Seg_Buf[5] = 11; //-

		// 如果无效采集就显示17 A
		Seg_Buf[6] = (Error_Acquisition_Flag) ? 17 : Humidity_Value / 10 % 10;
		Seg_Buf[7] = (Error_Acquisition_Flag) ? 17 : Humidity_Value % 10;
	}
}

/* LED */
void Led_Proc()
{
	ucLed[0] = (Seg_Show_Mode == 0) && (Triggered_Acquisition == 0);
	ucLed[1] = (Seg_Show_Mode == 1) && (Triggered_Acquisition == 0);
	ucLed[2] = Triggered_Acquisition;
	ucLed[3] = Light_Flag;
	ucLed[4] = Error_Acquisition_Flag;
	ucLed[5] = Up_Temperature_Humidity;
	Led_Disp(ucLed);
}

/* AD_DA */
void AD_DA()
{
	unsigned char temp_ad;
	temp_ad = Ad_Read(0x01);
	// 假设用80作为亮暗分割线
	if (Triggered_Acquisition == 0)
	{
		if ((temp_ad < 80) && (Voltage_Light_Value_Old > 80))
		{
			Triggered_Acquisition = 1;	   // 触发采集
			Temperature_Acquisitioned = 0; // 等待采集温度
			Humidity_Acquisitioned = 0;	   // 等待采集湿度
			Entry_Data = 0;				   // 等待数据录入
		}
	}
	Voltage_Light_Value_Old = temp_ad;
}

/* 温度 */
void Get_Temperature()
{
	float temp_temperature, temp_humidity;
	bit up_temperature = 0; // 温度升高标志
	temp_temperature = rd_temperature();
	temp_humidity = 80.0 * (float)(Freq - 200) / 1800.0 + 10;
	// 读取温度数据
	if (Temperature_Acquisitioned == 0)
	{
		Hot_Temperature = (temp_temperature > Temperature_Para);
		// 采集温度升高
		if (temp_temperature > Temperature_Value)
			up_temperature = 1;
		else
			up_temperature = 0;
		Temperature_Value = temp_temperature;
		Temperature_Acquisitioned = 1; // 读取完成
	}
	// 读取湿度数据
	if (Humidity_Acquisitioned == 0)
	{
		// 无效采集
		if ((Freq > 2000) || (Freq < 200))
			Error_Acquisition_Flag = 1;
		// 有效采集
		else
		{
			Triggered_Num = (++Triggered_Num) % 100;
			Error_Acquisition_Flag = 0;

			// 触发次数大于2
			if (Triggered_Num >= 2)
			{
				// 湿度升高，并且温度升高
				if ((temp_humidity > Humidity_Value) && (up_temperature))
					Up_Temperature_Humidity = 1;
				else
					Up_Temperature_Humidity=0;
				}
			Humidity_Value = temp_humidity;
			Humidity_Acquisitioned = 1; // 读取完成
		}
	}
	// 采集有效
	if (Error_Acquisition_Flag == 0)
	{
		if (Entry_Data == 0)
		{
			// 如果大于以前的最大值，那么就更新
			if (Temperature_Value > Temperature_MAX)
				Temperature_MAX = Temperature_Value;
			Temperature_Average_10x = (Temperature_Average_10x * (Triggered_Num - 1) + temp_temperature * 10) / Triggered_Num;
			if (Humidity_Value > Humidity_MAX)
				Humidity_MAX = Humidity_Value;
			Humidity_Average_10x = (Humidity_Average_10x * (Triggered_Num - 1) + temp_humidity * 10) / Triggered_Num;

			// 记录时间
			Triggered_Rtc[0] = ucRtc[0];
			Triggered_Rtc[1] = ucRtc[1];
			Triggered_Rtc[2] = ucRtc[2];
			Entry_Data = 1; // 数据录入完成
		}
	}
}

/* 时间 */
void Get_Time()
{
	Read_Rtc(ucRtc);
}

/* 定时器 */
void Timer0Init(void) //@12.000MHz
{
	AUXR &= 0x7F; // 定时器时钟12T模式
	TMOD &= 0xF0; // 设置定时器模式
	TMOD |= 0x05;
	TL0 = 0; // 设置定时初值
	TH0 = 0; // 设置定时初值
	TF0 = 0; // 清除TF0标志
	TR0 = 1; // 定时器0开始计时
}

void Timer1Init(void) // 1毫秒@12.000MHz
{
	AUXR &= 0xBF; // 定时器时钟12T模式
	TMOD &= 0x0F; // 设置定时器模式
	TL1 = 0x18;	  // 设置定时初值
	TH1 = 0xFC;	  // 设置定时初值
	TF1 = 0;	  // 清除TF1标志
	TR1 = 1;	  // 定时器1开始计时
	ET1 = 1;
	EA = 1;
}

void Timer1Isr(void) interrupt 3
{
	uwTick++;
	Seg_Pos = (++Seg_Pos) % 8;
	if (Seg_Buf[Seg_Pos] > 20)
		Seg_Disp(Seg_Pos, Seg_Buf[Seg_Pos] - ',', 1);
	else
		Seg_Disp(Seg_Pos, Seg_Buf[Seg_Pos], 0);
	if (++Time_1s == 1000)
	{
		Time_1s = 0;
		Freq = TH0 << 8 | TL0;
		TH0 = TL0 = 0;
	}
	// 高温，闪烁
	if (Hot_Temperature)
	{
		if (++Time_100Ms == 100)
		{
			Time_100Ms = 0;
			Light_Flag ^= 1;
		}
	}
	else
	{
		Time_100Ms = 0;
		Light_Flag = 0;
	}
	// 如果没有触发采集
	if (Triggered_Acquisition == 0)
	{
		// 检测到长按标志
		if (Long_Press_Flag)
		{
			if (++Time_2s >= 2000)
				Time_2s = 2001;
		}
		else
			Time_2s = 0;
	}
	// 触发采集
	else
	{
		Long_Press_Flag = 0;
		Time_2s = 0;
		// 触发3s，清空标志
		if (++Time_3s == 3000)
		{
			Time_3s = 0;
			Triggered_Acquisition = 0;
		}
	}
}

/* 调度器 */
typedef struct
{
	void (*task_func)(void);   // 任务函数
	unsigned long int rate_ms; // 任务执行周期
	unsigned long int last_ms; // 任务最后执行的时间
} task_t;

idata task_t Scheduler_Task[] =
	{
		{Led_Proc, 1, 0},
		{Key_Proc, 10, 0},
		{Seg_Proc, 100, 0},
		{AD_DA, 160, 0},
		{Get_Temperature, 300, 0},
		{Get_Time, 100, 0}};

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
		if (now_time > Scheduler_Task[i].last_ms + Scheduler_Task[i].rate_ms)
		{
			Scheduler_Task[i].last_ms = now_time;
			Scheduler_Task[i].task_func();
		}
	}
}

void Delay750ms() //@12.000MHz
{
	unsigned char i, j, k;

	_nop_();
	_nop_();
	i = 35;
	j = 51;
	k = 182;
	do
	{
		do
		{
			while (--k)
				;
		} while (--j);
	} while (--i);
}

void main()
{
	System_Init();
	rd_temperature();
	Delay750ms();
	Set_Rtc(ucRtc);
	Timer0Init();
	Scheduler_Init();
	Timer1Init();
	while (1)
	{
		Scheduler_Run();
	}
}