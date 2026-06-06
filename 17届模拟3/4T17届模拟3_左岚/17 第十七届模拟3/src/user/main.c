// 包含 STC15F2K60S2 单片机的头文件，提供了寄存器定义等
#include <STC15F2K60S2.H>

// 包含自定义的初始化、外设驱动和功能模块的头文件
#include "init.h" // 系统初始化
#include "led.h"  // LED 模块
#include "seg.h"  // 数码管模块
#include "key.h"  // 按键模块

#include "iic.h" // I2C 协议，用于 ADC/DAC 和 EEPROM

#define KEY_S7 0x01 // 二进制 0001
#define KEY_S6 0x02 // 二进制 0010
#define KEY_S5 0x04 // 二进制 0100
#define KEY_S4 0x08 // 二进制 1000

#define KEY_ALL (KEY_S4 | KEY_S5 | KEY_S6 | KEY_S7) // 二进制 1111

// 全局变量定义

// `idata` 存储在内部高速 RAM 中，访问速度快
// 系统滴答计时器，由 Timer1 中断每毫秒增加一次
idata unsigned long int uwTick;

// `pdata` 存储在外部 RAM 的分页区域，访问速度较快
// LED灯的状态数组，对应8个LED的亮灭
pdata unsigned char ucLed[8] = {0, 0, 0, 0, 0, 0, 0, 0};

// 数码管显示缓冲区，存储要在8位数码管上显示的数字或符号
pdata unsigned char Seg_Buf[8] = {10, 10, 10, 10, 10, 10, 10, 10}; // 10代表不显示
// 当前正在刷新的数码管位置索引 (0-7)
idata unsigned char Seg_Pos = 0;

// 按键状态变量
idata unsigned char Key_Val;  // 当前按键值
idata unsigned char Key_Old;  // 上一次的按键值，用于检测边沿
idata unsigned char Key_Up;	  // 按键抬起事件标志
idata unsigned char Key_Down; // 按键按下事件标志

// 光敏电阻值
idata unsigned int Light_100x;

// 数码管显示模式 0 准备界面 1 设置界面 2 比赛界面 3 结果界面
idata unsigned char Seg_Show_Mode;
idata unsigned char Para_Time = 5, Para_Time_Ctrl = 5; // 时间参数和控制值
idata unsigned char Remaining_Time;					   // 剩余时间
idata unsigned char Competition_Result;				   // 比赛结果

idata bit Light_Dark_Flag;	// 亮暗状态标志位 0-暗 1-亮
idata bit All_Key_Released; // 全部按键释放标志位
idata unsigned int Time_1s; // 1秒计时器
/**
 * @brief 按键处理函数
 * 检测按键的按下和抬起事件，并根据按键执行相应操作。
 */
void Key_Proc()
{
	Key_Val = Key_Read(); // 读取当前按key的状态
	// 使用异或运算检测按键状态变化，& Key_Val 检测下降沿（按下）
	Key_Down = Key_Val & (Key_Val ^ Key_Old);
	// 使用异或运算检测按键状态变化，& ~Key_Val 检测上降沿（抬起）
	Key_Up = ~Key_Val & (Key_Val ^ Key_Old);
	Key_Old = Key_Val; // 更新旧的按键值
	switch (Seg_Show_Mode)
	{
		// 准备界面
	case 0:
		// 暗状态
		if (Light_Dark_Flag == 0)
		{
			Seg_Show_Mode = 1; // 切换到设置界面
			Para_Time_Ctrl = Para_Time;
			return;
		}
		if ((Key_Val & KEY_ALL) == KEY_ALL)
		{
			Seg_Show_Mode = 2;			// 切换到比赛界面
			Remaining_Time = Para_Time; // 重置倒计时时间
			Competition_Result = 0;		// 清除比赛结果
		}
		break;
		// 设置界面
	case 1:
		// 亮状态
		if (Light_Dark_Flag == 1)
		{
			Seg_Show_Mode = 0; // 切换到设置界面
			Para_Time = Para_Time_Ctrl;
			return;
		}
		if (Key_Down & KEY_S6)
			Para_Time_Ctrl = (Para_Time_Ctrl > 0) ? Para_Time_Ctrl - 1
												  : Para_Time_Ctrl;
		if (Key_Down & KEY_S7)
			Para_Time_Ctrl = (Para_Time_Ctrl < 99) ? Para_Time_Ctrl + 1
												   : Para_Time_Ctrl;
		break;
		// 比赛界面
	case 2:
		if (Key_Up != 0) // 只要有任意按键抬起
		{
			// 判断是谁抬起的
			if (Key_Up & KEY_S4)
				Competition_Result = 4;
			else if (Key_Up & KEY_S5)
				Competition_Result = 5;
			else if (Key_Up & KEY_S6)
				Competition_Result = 6;
			else if (Key_Up & KEY_S7)
				Competition_Result = 7;
			Seg_Show_Mode = 3;	  // 立即切换至结果界面
			All_Key_Released = 0; // 进入结果界面，先标记为"还没松手"
		}
		break;
		// 结果界面
	case 3:
		if (Key_Val == 0)
		{
			All_Key_Released = 1; // 标记：大家都松手了，可以开始检测下一轮了
		}
		if (All_Key_Released == 1)
		{
			if (Key_Down != 0) // 任意键按下
			{
				Seg_Show_Mode = 0; // 回到准备界面
			}
		}
		break;
	}
}

/**
 * @brief 数码管显示处理函数
 * 根据当前的 Seg_Show_Mode，准备要显示在数码管上的数据。
 */
void Seg_Proc()
{
	switch (Seg_Show_Mode)
	{
		// 准备界面
	case 0:
		Seg_Buf[0] = 11; // H
		Seg_Buf[1] = 12; // E
		Seg_Buf[2] = 13; // L
		Seg_Buf[3] = 13; // L
		Seg_Buf[4] = 0;	 // 0
		Seg_Buf[5] = 10; // 灭
		Seg_Buf[6] = 10; // 灭
		Seg_Buf[7] = 10; // 灭
		break;
		// 设置界面
	case 1:
		Seg_Buf[0] = 14; // U
		Seg_Buf[1] = 10; // 灭
		Seg_Buf[2] = 10; // 灭
		Seg_Buf[3] = 10; // 灭
		Seg_Buf[4] = 10; // 灭
		Seg_Buf[5] = 10; // 灭

		Seg_Buf[6] = Para_Time_Ctrl / 10 % 10; // 十位
		Seg_Buf[7] = Para_Time_Ctrl % 10;	   // 个位
		break;
		// 比赛界面
	case 2:
		Seg_Buf[0] = 15; // A
		Seg_Buf[1] = 10; // 灭
		Seg_Buf[2] = 10; // 灭
		Seg_Buf[3] = 10; // 灭
		Seg_Buf[4] = 10; // 灭
		Seg_Buf[5] = 10; // 灭

		Seg_Buf[6] = Remaining_Time / 10 % 10; // 十位
		Seg_Buf[7] = Remaining_Time % 10;	   // 个位
		break;
		// 结果界面
	case 3:
		Seg_Buf[0] = 12; // E
		Seg_Buf[1] = 10; // 灭
		Seg_Buf[2] = 10; // 灭
		Seg_Buf[3] = 10; // 灭
		Seg_Buf[4] = 10; // 灭
		Seg_Buf[5] = 10; // 灭
		// 没有选手淘汰
		if (Competition_Result == 0)
		{
			Seg_Buf[6] = 12; // E
			Seg_Buf[7] = 12; // E
		}
		// 有选手淘汰
		else
		{
			Seg_Buf[6] = 10;
			Seg_Buf[7] = Competition_Result % 10;
		}
		break;
	}
}

/**
 * @brief LED处理函数
 * 设置LED的状态，这里是固定的交替亮灭模式。
 */
void Led_Proc()
{
	ucLed[0] = (Seg_Show_Mode == 0); // 准备
	ucLed[1] = (Seg_Show_Mode == 1); // 设置
	ucLed[2] = (Seg_Show_Mode == 2); // 比赛
	ucLed[3] = (Seg_Show_Mode == 3); // 结果
	Led_Disp(ucLed);
}

/**
 * @brief ADC/DAC处理函数
 * 读取光敏电阻。
 */
void AD_DA()
{
	// 这里是由第十五届国赛中的1.2分割来的，没说其实可以随便写
	Light_Dark_Flag = (Ad_Read(0x01) > 1.2 * 51);
}

/**
 * @brief 定时器1初始化函数
 * 配置为1ms中断的定时器，作为系统的心跳。
 */
void Timer1_Init(void) // 1毫秒@12.000MHz
{
	AUXR &= 0xBF; // 定时器时钟12T模式
	TMOD &= 0x0F; // 设置定时器模式 (清空T1的设置)
	TL1 = 0x18;	  // 设置定时初始值 (65536-1000) -> FC18H
	TH1 = 0xFC;	  // 设置定时初始值
	TF1 = 0;	  // 清除TF1溢出标志
	TR1 = 1;	  // 定时器1开始计时
	ET1 = 1;	  // 使能定时器1中断
	EA = 1;		  // 开启总中断
}

/**
 * @brief 定时器1中断服务函数
 * 每1ms执行一次，处理需要定时执行的任务。
 */
void Timer1_Isr(void) interrupt 3
{
	uwTick++; // 系统滴答计时器加1

	// 数码管动态扫描
	Seg_Pos = (++Seg_Pos) % 8; // 切换到下一位数码管
	// 判断显示缓冲区的值是否需要显示小数点
	// (通过给数字加上一个大偏移量','作为标志)
	if (Seg_Buf[Seg_Pos] > 20)
		// 显示数字，并点亮小数点
		Seg_Disp(Seg_Pos, Seg_Buf[Seg_Pos] - ',', 1);
	else
		// 显示数字，不点亮小数点
		Seg_Disp(Seg_Pos, Seg_Buf[Seg_Pos], 0);
	// 比赛界面
	if (Seg_Show_Mode == 2)
	{
		Time_1s++; // 1s计时器加1
		if (Time_1s >= 1000)
		{
			Time_1s = 0;
			if (Remaining_Time > 0)
				Remaining_Time--;
			else
			{
				// 正常结束，跳转
				Competition_Result = 0;
				Seg_Show_Mode = 3;
			}
		}
	}
	else
		Time_1s = 0;
}

// 简单任务调度器结构体定义
typedef struct
{
	void (*task_func)(void);   // 任务函数指针
	unsigned long int rate_ms; // 任务执行周期（毫秒）
	unsigned long int last_ms; // 上次执行的时间戳
} task_t;

// 任务列表
idata task_t Scheduler_Task[] = {
	{Led_Proc, 1, 0},  // LED任务，每1ms
	{Key_Proc, 10, 0}, // 按键任务，每10ms
	{Seg_Proc, 20, 0}, // 数码管任务，每20ms
	{AD_DA, 150, 0},   // AD/DA任务，每150ms
};

idata unsigned char task_num; // 任务数量

/**
 * @brief 调度器初始化
 * 计算任务列表中的任务数量。
 */
void Scheduler_Init()
{
	task_num = sizeof(Scheduler_Task) / sizeof(task_t);
}

/**
 * @brief 调度器运行函数
 * 循环检查每个任务是否到达执行时间。
 */
void Scheduler_Run()
{
	unsigned char i;
	for (i = 0; i < task_num; i++)
	{
		unsigned long int now_time = uwTick; // 获取当前时间
		// 判断是否到达任务执行时间 (当前时间 >= 上次执行时间 + 周期)
		if (now_time >= (Scheduler_Task[i].rate_ms + Scheduler_Task[i].last_ms))
		{
			Scheduler_Task[i].last_ms = now_time; // 更新上次执行时间
			Scheduler_Task[i].task_func();		  // 执行任务函数
		}
	}
}

/**
 * @brief 主函数
 */
void main()
{
	System_Init(); // 系统底层初始化

	// 各模块初始化
	Scheduler_Init(); // 任务调度器初始化
	Timer1_Init();	  // 定时器1（系统心跳）初始化

	// 主循环
	while (1)
	{
		Scheduler_Run(); // 循环执行任务调度器
	}
}