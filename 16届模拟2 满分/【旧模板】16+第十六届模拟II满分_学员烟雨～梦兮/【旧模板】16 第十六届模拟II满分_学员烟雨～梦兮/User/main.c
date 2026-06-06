/* ===================================头文件声明==================================== */
#include <STC15F2K60S2.H>
#include "Led.h"
#include "Init.h"
#include "Key.h"
#include "Seg.h"
#include "Ds1302.h"
#include "I2C.h"


/* ====================================变量定义==================================== */
/* 核心变量 */
data unsigned char key_Val, key_Down, key_Up, key_Old, key_Scan_Slow;
data unsigned char seg_Scan_Slow, seg_Pos, seg_Buf[] = {10, 10, 10, 10, 10, 10, 10, 10};
data unsigned char led_Buf[] = {0, 0, 0, 0, 0, 0, 0, 0};

/* 状态标志 */
unsigned char seg_display_mode = 0; // 0-时间界面，1-数据界面，2-历史查询界面，3-触发界面
unsigned char time_display_index;// 历史查询界面子界面：0-1，1-2，2-3
unsigned char old_seg_display_mode;
unsigned char old_time_display_index;
bit ff_flag;

/* 相关变量 */
unsigned char rtc_time[3] = {23, 59, 50};
unsigned char ff_time[3][3], ff_time_index = 0;

float port1_voltage; // 光敏电阻电压值
float port3_voltage; // 电位器电压值

/* 计时变量 */
unsigned int timer3000ms; // 出发后 3s 返回

/* ====================================任务函数==================================== */
/* 按键处理函数 */
void Key_Proc()
{
	if(key_Scan_Slow) return;
	key_Scan_Slow = 1;
	
	key_Val = Key_Read();
	key_Down = key_Val & (key_Val ^ key_Old);
	key_Up = ~key_Val & (key_Val ^ key_Old);
	key_Old = key_Val;

	switch(key_Down)
	{
    case 4: // 主界面切换
      if(++seg_display_mode == 3) seg_display_mode = 0;
      time_display_index = 0;
      break;
    case 5: // 历史查询子界面切换
      if(seg_display_mode == 2 && ++time_display_index == 3) time_display_index = 0;
      break;
    case 8: // 清空
      ff_time_index = 0;
      break;
	}
}

/* 信息处理函数 */
void Seg_Proc()
{
	/* 信息读取处理区域 */
  switch(seg_Scan_Slow)
  {
    case 30:
      port3_voltage = AD_Read(1);
      break;
    case 60:
      port1_voltage = AD_Read(3);
      break;
    case 90:
      Read_Rtc(rtc_time);
      break;
  }

	/* 数据显示区域 */
  if(seg_Scan_Slow) return;
	seg_Scan_Slow = 1;
  
  switch(seg_display_mode)
  {
    case 0: // 时间界面
      seg_Buf[2] = seg_Buf[5] = 11;
    
      seg_Buf[0] = rtc_time[0] / 10 % 10;
      seg_Buf[1] = rtc_time[0] % 10;
      
      seg_Buf[3] = rtc_time[1] / 10 % 10;
      seg_Buf[4] = rtc_time[1] % 10;
      
      seg_Buf[6] = rtc_time[2] / 10 % 10;
      seg_Buf[7] = rtc_time[2] % 10;
      break;
    case 1: // 数据界面
      seg_Buf[0] = 12; // P
      seg_Buf[4] = 13; // U
    
      seg_Buf[1] = (unsigned char)port1_voltage % 10 + '.';
      seg_Buf[2] = (unsigned int)(port1_voltage * 10) % 10;
      seg_Buf[3] = (unsigned int)(port1_voltage * 100) % 10;
      
      seg_Buf[5] = (unsigned char)port3_voltage % 10 + '.';
      seg_Buf[6] = (unsigned int)(port3_voltage * 10) % 10;
      seg_Buf[7] = (unsigned int)(port3_voltage * 100) % 10;
      break;
    case 2: // 历史查询界面
      seg_Buf[0] = 14; // A
      seg_Buf[1] = time_display_index + 1;
    
      seg_Buf[2] = time_display_index < ff_time_index ? ff_time[time_display_index][0] / 10 % 10 : 11;
      seg_Buf[3] = time_display_index < ff_time_index ? ff_time[time_display_index][0] % 10 : 11;
      
      seg_Buf[4] = time_display_index < ff_time_index ? ff_time[time_display_index][1] / 10 % 10 : 11;
      seg_Buf[5] = time_display_index < ff_time_index ? ff_time[time_display_index][1] % 10 : 11;
      
      seg_Buf[6] = time_display_index < ff_time_index ? ff_time[time_display_index][2] / 10 % 10 : 11;
      seg_Buf[7] = time_display_index < ff_time_index ? ff_time[time_display_index][2] % 10 : 11;
      break;
    case 3: // 触发界面
      seg_Buf[0] = seg_Buf[1] = 15;
    
      seg_Buf[2] = ff_time[0][0] / 10 % 10;
      seg_Buf[3] = ff_time[0][0] % 10;
      
      seg_Buf[4] = ff_time[0][1] / 10 % 10;
      seg_Buf[5] = ff_time[0][1] % 10;
      
      seg_Buf[6] = ff_time[0][2] / 10 % 10;
      seg_Buf[7] = ff_time[0][2] % 10;
      break;
  }
}

/* 其他处理函数 */
void Led_Proc()
{
  unsigned char i;
  
  for(i = 0; i < 3; i++)
    led_Buf[i] = (i == seg_display_mode);
  
  led_Buf[7] = (seg_display_mode == 3);
  
  if(port1_voltage >= port3_voltage)
    ff_flag = 1;
  else if(seg_display_mode != 3 && ff_flag == 1)
  {
    ff_flag = 0;
    old_seg_display_mode = seg_display_mode;
    old_time_display_index = time_display_index;
    timer3000ms = 0;
    seg_display_mode = 3;
    
    if(ff_time_index != 0) // 向右移动
    {
      ff_time[2][0] = ff_time[1][0];
      ff_time[2][1] = ff_time[1][1];
      ff_time[2][2] = ff_time[1][2];
      
      ff_time[1][0] = ff_time[0][0];
      ff_time[1][1] = ff_time[0][1];
      ff_time[1][2] = ff_time[0][2];
    }
      
    
    ff_time[0][0] = rtc_time[0];
    ff_time[0][1] = rtc_time[1];
    ff_time[0][2] = rtc_time[2];
    
    if(++ff_time_index >= 3) ff_time_index = 3;
  }
}

/* 定时器 1 初始化函数 */
void Timer1_Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0xBF;			//定时器时钟12T模式
	TMOD &= 0x0F;			//设置定时器模式
	TL1 = 0x18;				//设置定时初始值
	TH1 = 0xFC;				//设置定时初始值
	TF1 = 0;				//清除TF1标志
	TR1 = 1;				//定时器1开始计时
	EA = 1;
	ET1 = 1;
}

/* 定时器 1 中断处理函数 */
void Timer1_Server() interrupt 3
{
	if(++key_Scan_Slow == 10) key_Scan_Slow = 0;
	if(++seg_Scan_Slow == 100) seg_Scan_Slow = 0;
  
  if(seg_display_mode == 3 && ++timer3000ms == 3000)
  {
    seg_display_mode = old_seg_display_mode;
    time_display_index = old_time_display_index;
  }
	
	if(++seg_Pos == 8) seg_Pos = 0;
	if(seg_Buf[seg_Pos] > 20) // 判断有无小数点，ASCII 为 46
		Seg_Display(seg_Pos, seg_Buf[seg_Pos] - '.', 1);
	else
		Seg_Display(seg_Pos, seg_Buf[seg_Pos], 0);
	
	Led_Display(led_Buf, 1);
}

/* ====================================主循环函数=================================== */
void main(void)
{
  
	/* 初始化区域 */
	System_Init();
  port3_voltage = AD_Read(1);
  port1_voltage = AD_Read(3);
  Set_Rtc(rtc_time);
	Timer1_Init();

	/* 主循环 */
	while (1)
	{
		Key_Proc();
		Seg_Proc();
		Led_Proc();
	}
}
