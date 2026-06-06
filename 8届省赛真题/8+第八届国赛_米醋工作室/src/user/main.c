#include <STC15F2K60S2.H>
#include "key.h"
#include "led.h"
#include "seg.h"
#include "init.h"
#include "iic.h"
#include "ultrasound.h"

/* 变量 */
idata unsigned long int uwTick = 0; // 定时变量
// 按键
idata unsigned char Key_Val, Key_Old, Key_Down, Key_Up;
// 数码管
idata unsigned char Seg_Pos = 0;
pdata unsigned char Seg_Buf[8] = {10, 10, 10, 10, 10, 10, 10, 10};
// LED
pdata unsigned char ucLed[8] = {0, 0, 0, 0, 0, 0, 0, 0};

idata unsigned char Seg_Show_Mode = 0;			  // 界面显示 0 测距 1 回显 3 参数
idata bit Work_Mode = 0;						  // 工作计算方式 0 上一次 1 这一次+上一次
idata unsigned char Distance_Value, Distance_Old; // 这一次测量 上一次测量

idata unsigned char Distance_Array[10] = {0}; // 测距数组
idata unsigned char Distance_Array_Index = 0; // 测量编号
idata unsigned char Distance_Show_Index = 0;  // 显示编号

idata unsigned char Blind_Area = 0;		 // 测量盲区
idata unsigned char Blind_Area_Ctrl = 0; // 测量盲区控制值

idata bit Led_Measure_Success = 0;	   // LED闪烁标志
idata unsigned char Led_Light_Num = 0; // LED闪烁计数亮灭10=20
idata unsigned char Time_200Ms = 0;	   // 闪烁定时

idata unsigned char EEPROM_Lock_Blind = 5; // 加两个锁，因为要写两次，盲区和测量值
idata unsigned char EEPROM_Lock_Distance = 5;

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
		/* 测距  */
		if (Key_Down == 4)
		{
			Led_Measure_Success = 1;
			Distance_Value = Ut_Wave_Data();
			Distance_Array[Distance_Array_Index] = Distance_Value;
			if (Distance_Array_Index == 0)
				Distance_Old = Distance_Array[9];
			else
				Distance_Old = Distance_Array[Distance_Array_Index - 1];
			Distance_Array_Index = (++Distance_Array_Index) % 10; // 0~9
			EEPROM_Write(Distance_Array, 0, 10);
			EEPROM_Write(&Distance_Array_Index, 12, 1);
			EEPROM_Write(&EEPROM_Lock_Distance, 16, 1);
		}
		if (Key_Down == 7)
			Work_Mode ^= 1;
		if (Key_Down == 5)
			Seg_Show_Mode = 1;
		if (Key_Down == 6)
		{
			Seg_Show_Mode = 2;
			Blind_Area_Ctrl = Blind_Area;
		}
		break;
	case 1:
		/* 回显  */
		if (Key_Down == 5)
			Seg_Show_Mode = 0;
		if (Key_Down == 7)
			Distance_Show_Index = (++Distance_Show_Index) % 10;
		break;
	case 2:
		/* 参数  */
		if (Key_Down == 6)
		{
			Seg_Show_Mode = 0;
			Blind_Area = Blind_Area_Ctrl;
			EEPROM_Write(&Blind_Area, 11, 1);
			EEPROM_Write(&EEPROM_Lock_Blind, 17, 1);
		}
		if (Key_Down == 7)
			Blind_Area_Ctrl = (Blind_Area_Ctrl == 90) ? 0 : Blind_Area_Ctrl + 10;
		break;
	}
}

/* 数码管 */
void Seg_Proc()
{
	unsigned int temp_show;
	switch (Seg_Show_Mode)
	{
	case 0:
		/* 测距  */
		Seg_Buf[0] = Work_Mode;
		Seg_Buf[1] = 10;
		// 显示 旧+新
		if (Work_Mode)
		{
			temp_show = Distance_Old + Distance_Value;
			Seg_Buf[2] = (temp_show / 100 % 10 == 0)
							 ? 10
							 : temp_show / 100 % 10;
			Seg_Buf[3] = ((temp_show / 10 % 10 == 0) && (Seg_Buf[2] == 10))
							 ? 10
							 : temp_show / 10 % 10;
			Seg_Buf[4] = temp_show % 10;
		}
		else
		{
			Seg_Buf[2] = (Distance_Old / 100 % 10 == 0)
							 ? 10
							 : Distance_Old / 100 % 10;
			Seg_Buf[3] = ((Distance_Old / 10 % 10 == 0) && (Seg_Buf[2] == 10))
							 ? 10
							 : Distance_Old / 10 % 10;
			Seg_Buf[4] = Distance_Old % 10;
		}
		Seg_Buf[5] = Distance_Value / 100 % 10;
		Seg_Buf[6] = Distance_Value / 10 % 10;
		;
		Seg_Buf[7] = Distance_Value % 10;
		break;
	case 1:
		/* 回显  */
		Seg_Buf[0] = (Distance_Show_Index + 1) / 10;
		Seg_Buf[1] = (Distance_Show_Index + 1) % 10;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;

		Seg_Buf[5] = Distance_Array[Distance_Show_Index] / 100 % 10;
		Seg_Buf[6] = Distance_Array[Distance_Show_Index] / 10 % 10;
		Seg_Buf[7] = Distance_Array[Distance_Show_Index] % 10;
		break;
	case 2:
		/* 参数  */
		Seg_Buf[0] = 11; // F
		Seg_Buf[1] = 10;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		Seg_Buf[5] = 10;
		Seg_Buf[6] = (Blind_Area_Ctrl / 10 % 10 == 0)
						 ? 10
						 : Blind_Area_Ctrl / 10 % 10;
		Seg_Buf[7] = Blind_Area_Ctrl % 10;
		break;
	}
}

/* LED */
void Led_Proc()
{
	ucLed[0] = Led_Measure_Success;
	ucLed[6] = (Seg_Show_Mode == 2);
	ucLed[6] = (Seg_Show_Mode == 1);
	Led_Disp(ucLed);
}

/* AD_DA */
void AD_DA()
{
	float temp_da;
	if (Distance_Value <= Blind_Area)
		Da_Write(0 * 51);
	else
	{
		temp_da = (float)(Distance_Value - Blind_Area) * 0.02;
		if (temp_da > 5)
			temp_da = 5;
		Da_Write(temp_da * 51);
	}
}

/* 定时器 */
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

void Timer1Isr() interrupt 3
{
	uwTick++;
	Seg_Pos = (++Seg_Pos) % 8;
	if (Seg_Buf[Seg_Pos] > 20)
		Seg_Disp(Seg_Pos, Seg_Buf[Seg_Pos] - ',', 1);
	else
		Seg_Disp(Seg_Pos, Seg_Buf[Seg_Pos], 0);
	// 如果测量完成
	if (Led_Measure_Success)
	{
		if (++Time_200Ms == 200)
		{
			Time_200Ms = 0;
			Led_Measure_Success ^= 1;
			if (++Led_Light_Num == 20)
			{
				Led_Light_Num = 0;
				Led_Measure_Success = 0;
			}
		}
	}
	else
	{
		Led_Light_Num = 0;
		Time_200Ms = 0;
		Led_Measure_Success = 0;
	}
}

/* 调度器 */
typedef struct
{
	void (*task_func)(void);   // 任务函数
	unsigned long int rate_ms; // 任务周期
	unsigned long int last_ms; // 任务最后一次执行的时间
} task_t;

idata task_t Scheduler_Task[] =
	{
		{Led_Proc, 1, 0},
		{Key_Proc, 10, 0},
		{Seg_Proc, 200, 0},
		{AD_DA, 160, 0}};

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
		if (now_time >= Scheduler_Task[i].last_ms + Scheduler_Task[i].rate_ms)
		{
			Scheduler_Task[i].last_ms = now_time;
			Scheduler_Task[i].task_func();
		}
	}
}

void main()
{
	unsigned char EEPROM_Read_Blind, EEPROM_Read_Distance;
	System_Init();
	Scheduler_Init();
	EEPROM_Read(&EEPROM_Read_Blind, 17, 1);
	EEPROM_Read(&EEPROM_Read_Distance, 16, 1);
	// 以前写入过测量数据，现在直接读取
	if (EEPROM_Read_Distance == EEPROM_Lock_Distance)
	{
		EEPROM_Read(Distance_Array, 0, 10);
		EEPROM_Read(&Distance_Array_Index, 12, 1);
		Distance_Old = Distance_Array[Distance_Array_Index]; // 关机前最后一次测量值
	}
	// 以前写入过盲区数据，现在直接读取
	if (EEPROM_Read_Blind == EEPROM_Lock_Blind)
	{
		EEPROM_Read(&Blind_Area, 11, 1);
	}
	Timer1Init();
	while (1)
	{
		Scheduler_Run();
	}
}