/*============================================================
 *  main.c - 蓝桥杯 STC15F2K60S2 大模板（V2026）
 *  日期：2026_04_27发布，后续更新以最新日期为准
 *  作者：米醋电子工作室
 *  说明：综合演示程序，演示 LED / 数码管 / 矩阵键盘 /
 *        DS1302 时钟 / DS18B20 温度 / 超声波 /
 *        AD&DA(PCF8591) / EEPROM(AT24C02) / 串口 / PWM。
 *
 *  按键 S4 ：循环切换以下显示模式
 *    模式 0：DS1302 时分秒
 *           （在该模式下：S8 切换 24 小时制，S9 切换 12 小时制）
 *    模式 1：DS1302 年月日 + 星期
 *    模式 2：AD 采集电压（左 = 通道 1 光敏，右 = 通道 3 滑变）
 *    模式 3：DA 输出电压（S9 加 +0.5V，S8 减 -0.5V）
 *    模式 4：温度 + 距离（左 = 距离，右 = 温度）
 *    模式 5：EEPROM 读取数组
 *           （S8 读取，S9 写入数组 1，S10 写入数组 2）
 *    模式 6：PWM 调光等级（S9 +1，S8 -1）
 *    模式 7：NE555计数频率显示（5Hz 分辨率，200ms 闸门）
 *   串口功能验证：单片机会将接收到的数据存储到数组，接收完毕立马发送
 *============================================================*/

/*--------------------- 头文件引用区 ---------------------*/
#include <STC15F2K60S2.H>
#include "intrins.h"
#include "stdio.h"
#include "string.h"
#include "init.h"
#include "seg.h"
#include "led.h"
#include "ds1302.h"
#include "onewire.h"
#include "ultrasound.h"
#include "iic.h"
#include "uart.h"

/*--------------------- 全局变量声明区 ---------------------*/
pdata unsigned char led_buf[]    = {1, 0, 0, 0, 0, 0, 0, 0};            /* LED 显示数组 */
pdata unsigned char seg_buf[]    = {16, 16, 16, 16, 16, 16, 16, 16};    /* 数码管显示数组（16 = 熄灭） */

pdata unsigned char eep_write1[8] = {1, 2, 3, 4, 5, 6, 7, 8};           /* EEPROM 写入数组 1 */
pdata unsigned char eep_write2[8] = {0};                                /* EEPROM 写入数组 2 */
pdata unsigned char eep_read[8]   = {0};                                /* EEPROM 读取缓冲 */

pdata unsigned char ucrtc[3] = {23, 59, 50};                            /* DS1302 时分秒 */
pdata unsigned char date[4]  = {26, 4, 19, 7};                          /* DS1302 年月日星期 */

pdata unsigned char uart_rec_string[60] = {0};                          /* 串口接收缓冲数组 */
pdata unsigned char uart_index = 0;                                     /* 串口接收索引 */
pdata unsigned char uart_tick  = 0;                                     /* 串口超时计时变量 */

pdata unsigned char key_slow_down = 0;                                  /* 按键扫描减速变量 */
pdata unsigned char seg_slow_down = 0;                                  /* 数码管处理减速变量 */
pdata unsigned char seg_pos       = 0;                                  /* 数码管动态刷新位变量 */
pdata unsigned int  key_val = 0, key_down = 0, key_up = 0, key_old = 0; /* 按键状态变量
                                                                         * 注：考多键同时按下时需改为 unsigned int */

pdata unsigned int  temperature_100x = 0;                               /* 温度的 100 倍（保留 2 位小数） */

pdata unsigned int  ad1_100x = 0, ad3_100x = 0, da_out_100x = 250;      /* AD/DA 采样的 100 倍存储 */
pdata unsigned char distance = 0;                                       /* 超声波距离（cm） */

pdata unsigned char pwm_count   = 0;                                    /* PWM 计时变量（0~9） */
pdata unsigned char pwm_compare = 0;                                    /* PWM 比较值（占空比 = compare/10） */

pdata unsigned int  freq      = 0;                                      /* 测得的外部脉冲频率 */
pdata unsigned char time200ms = 0;                                      /* 200ms 闸门计数 */

pdata unsigned char ex_mode = 0;                                        /* 当前显示模式（0~7） */

unsigned int H1,H2,F,S;

/*------------------------------------------------------------
 *  key_proc - 按键处理
 *  采样减速：约每 10ms 处理一次按键
 *  策略：先扫一次再二次确认（消抖），通过 key_old 提取边沿
 *------------------------------------------------------------*/
void key_proc(void)
{
	if (key_slow_down < 10) return;
	key_slow_down = 0;


	
	if (P30 == 0) return;          /* 串口和P30相关按键同时考到时启用 */
	key_val = key_read(); 
	if (P30 == 0) return;          /* 串口和P30相关按键同时考到时启用 */

	key_down = key_val & (key_val ^ key_old);   /* 下降沿 */
	key_up   = ~key_val & (key_val ^ key_old);  /* 上升沿 */
	key_old  = key_val;
	

	

	/* S4：循环切换显示模式 */
	if (key_down == 1)
	{
		if (++ex_mode == 8) ex_mode = 0;
	}

	/* 各模式下的功能键处理 */
	switch (ex_mode)
	{
		case 0:
			if (key_down == 16) rtc_set_hour_format(0);     /* S8：24 小时制 */
			if (key_down == 32) rtc_set_hour_format(1);     /* S9：12 小时制 */
			break;

		case 3:
			if (key_down == 16) da_out_100x -= 50;          /* S8：DA 输出 -0.5V */
			if (key_down == 32) da_out_100x += 50;          /* S9：DA 输出 +0.5V */
			break;

		case 5:
			EA = 0;                                         /* EEPROM 读写期间禁中断 */
			if (key_down == 16) eeprom_read (eep_read,   0x00, 8);
			if (key_down == 32) eeprom_write(eep_write1, 0x00, 8);
			if (key_down == 64) eeprom_write(eep_write2, 0x00, 8);
			EA = 1;
			break;

		case 6:
			if (key_down == 16) pwm_compare -= 1;           /* S8：减小占空比 */
			if (key_down == 32) pwm_compare += 1;           /* S9：增大占空比 */
			break;
	}
}

/*------------------------------------------------------------
 *  uart_proc - 串口接收处理
 *  策略：接收完整后超过 10ms 无新数据 → 视为帧结束并回显
 *------------------------------------------------------------*/

float get_num(const char* string)
{
	char* p1=NULL;
	float temp=0;
	
	p1=strstr(uart_rec_string,string);
	if(p1==NULL)return -99;
	
	sscanf(p1+strlen(string),"%f",&temp);
	return temp;
}


unsigned char state=88;
void uart_proc(void)
{
	float temp=0;

	if (uart_index == 0) return;
	if (uart_tick  < 10) return;

	
	
	
	
	temp=get_num("H1:");
	if(temp!=-99)
	{
		H1=temp*10;
		state=0;
	}
	
	temp=get_num("H2:");
	if(temp!=-99)
	{
		H2=temp*10;
		state=0;
	}
	
	temp=get_num("F:");
	if(temp!=-99)
	{
		F=temp;
		state=0;
	}
	
	temp=get_num("S:");
	if(temp!=-99)
	{
		S=temp;
		state=0;
	}


	temp=get_num("T:");
	if(temp!=-99)
	{  
		ucrtc[0]=(unsigned long int)temp/10000%100;
		ucrtc[1]=(unsigned long int)temp/100%100;
		ucrtc[2]=(unsigned long int)temp%100;
		rtc_set(ucrtc);
		state=0;
	}
	
	if(  strstr(uart_rec_string,"H1,?")  !=NULL )
	{
		state=1;
	}
	
	if(  strstr(uart_rec_string,"H2,?")  !=NULL )
	{
		state=2;
	}
	if(  strstr(uart_rec_string,"F,?")  !=NULL )
	{
		state=3;
	}
	if(  strstr(uart_rec_string,"S,?")  !=NULL )
	{
		state=4;
	}
	
	
	switch(state)
	{
		case 0:
			printf("OK");
		
		break;
		case 1:
				printf("H1=%u\r\n",H1);
		
		break;
		case 2:
			
			printf("H2=%u\r\n",H2);
		break;
		case 3:
			printf("F=%u\r\n",F);
		
		break;
		case 4:
				printf("S=%u\r\n",S);
		
		break;
		
		
	}
	
	
	
	
  // printf("H1=%u\r\nH2=%u\r\nF=%u\r\nS=%u\r\n",H1,H2,F,S);
	
	
	memset(uart_rec_string, 0, uart_index);     /* 清空串口接收缓冲 */
	uart_index = 0;
	state=88;
}

/*------------------------------------------------------------
 *  seg_proc - 数据采集 + 数码管显示组装
 *  采样减速：约每 100ms 处理一次
 *------------------------------------------------------------*/
void seg_proc(void)
{
	if (seg_slow_down < 100) return;
	seg_slow_down = 0;

	/*-------- 数据读取区 --------*/
	rtc_read(ucrtc);                                    /* 读取时钟 */
	rtc_read_date(date);                                /* 读取日期 */
	temperature_100x = 100 * temperature_read();        /* 读取温度 */
	distance         = ultrasound_read();               /* 读取超声波距离 */
	ad1_100x         = ad_read(0x41) / 51.0f * 100;     /* 通道 1 电压 */
	ad3_100x         = ad_read(0x43) / 51.0f * 100;     /* 通道 3 电压 */
	da_write(da_out_100x / 100.0f * 51);                /* DA 输出 */

	/*-------- 数据处理区 --------*/
	
	/*-------- 数据显示区 --------*/
    

	switch (ex_mode)
	{
		case 0:                             /* 时 - 分 - 秒 */
			seg_buf[0] = ucrtc[0] / 10;
			seg_buf[1] = ucrtc[0] % 10;
			seg_buf[2] = 17;
			seg_buf[3] = ucrtc[1] / 10;
			seg_buf[4] = ucrtc[1] % 10;
			seg_buf[5] = 17;
			seg_buf[6] = ucrtc[2] / 10;
			seg_buf[7] = ucrtc[2] % 10;
			break;

		case 1:                             /* 年月日星期 */
			seg_buf[0] = date[0] / 10;
			seg_buf[1] = date[0] % 10;
			seg_buf[2] = date[1] / 10;
			seg_buf[3] = date[1] % 10;
			seg_buf[4] = date[2] / 10;
			seg_buf[5] = date[2] % 10;
			seg_buf[6] = 17;
			seg_buf[7] = date[3];
			break;

		case 2:                             /* AD 采集电压 */
			seg_buf[0] = ad1_100x / 100      + ',';     /* ',' 标记小数点 */
			seg_buf[1] = ad1_100x / 10 % 10;
			seg_buf[2] = ad1_100x % 10;
			seg_buf[3] = 16;
			seg_buf[4] = 16;
			seg_buf[5] = ad3_100x / 100      + ',';
			seg_buf[6] = ad3_100x / 10 % 10;
			seg_buf[7] = ad3_100x % 10;
			break;

		case 3:                             /* DA 输出电压 */
			seg_buf[0] = da_out_100x / 100      + ',';
			seg_buf[1] = da_out_100x / 10 % 10;
			seg_buf[2] = da_out_100x % 10;
			seg_buf[3] = 16;
			seg_buf[4] = 16;
			seg_buf[5] = 16;
			seg_buf[6] = 16;
			seg_buf[7] = 16;
			break;

		case 4:                             /* 距离 + 温度 */
			seg_buf[0] = distance / 100;
			seg_buf[1] = distance / 10 % 10;
			seg_buf[2] = distance % 10;
			seg_buf[3] = 16;
			seg_buf[4] =  temperature_100x / 1000 % 10;
			seg_buf[5] = (temperature_100x / 100  % 10) + ',';
			seg_buf[6] =  temperature_100x / 10   % 10;
			seg_buf[7] =  temperature_100x        % 10;
			break;

		case 5:                             /* EEPROM 读取数组 */
			seg_buf[0] = eep_read[0];
			seg_buf[1] = eep_read[1];
			seg_buf[2] = eep_read[2];
			seg_buf[3] = eep_read[3];
			seg_buf[4] = eep_read[4];
			seg_buf[5] = eep_read[5];
			seg_buf[6] = eep_read[6];
			seg_buf[7] = eep_read[7];
			break;

		case 6:                             /* PWM 调光等级 */
			seg_buf[0] = pwm_compare / 10;
			seg_buf[1] = pwm_compare % 10;
			seg_buf[2] = 16;
			seg_buf[3] = 16;
			seg_buf[4] = 16;
			seg_buf[5] = 16;
			seg_buf[6] = 16;
			seg_buf[7] = 16;
			break;

		case 7:                             /* 频率显示（5Hz 分辨率） */
			seg_buf[0] =  freq / 10000;
			seg_buf[1] =  freq / 1000 % 10;
			seg_buf[2] =  freq / 100  % 10;
			seg_buf[3] =  freq / 10   % 10;
			seg_buf[4] =  freq        % 10;
			seg_buf[5] = 16;
			seg_buf[6] = 16;
			seg_buf[7] = 16;
			break;
	}
}

/*------------------------------------------------------------
 *  timer1_isr - 定时器 1 中断（1ms 节拍）
 *  职责：
 *    1) 维护按键 / 数码管 / 串口 减速计数
 *    2) 200ms 闸门统计 T0 外部脉冲数 → 频率
 *    3) PWM 软件调光（10 级，0~9）
 *    4) 数码管 1ms/位 动态刷新
 *------------------------------------------------------------*/
void timer1_isr() interrupt 3
{
	key_slow_down++;
	seg_slow_down++;
	uart_tick++;
	

	/* 200ms 闸门：读取 T0 计数并换算为 Hz */
	if (++time200ms > 198)
	{
		freq      = (TH0 << 8) | TL0;
		time200ms = 0;
		freq     *= 5;          /* 1s 内脉冲数 = 200ms 计数 × 5 */
		TH0 = TL0 = 0;
	}

	/* PWM 软件调光：10 级（0=全灭，10=全亮） */
	if (++pwm_count == 10) pwm_count = 0;
	if (pwm_count < pwm_compare)
	{
		led_disp(led_buf);      /* 点亮指定 LED */
	}
	else
	{
		led_off();              /* 熄灭全部 LED */
	}

	/* 数码管动态刷新（1ms / 位） */
	if (++seg_pos == 8) seg_pos = 0;
	if (seg_buf[seg_pos] >= ',')
		seg_disp(seg_pos, seg_buf[seg_pos] - ',', 1);   /* 带小数点 */
	else
		seg_disp(seg_pos, seg_buf[seg_pos], 0);
}

/*------------------------------------------------------------
 *  Timer1Init - 定时器 1 初始化（1ms 节拍 @12.000MHz）
 *------------------------------------------------------------*/
void Timer1Init(void)
{
	AUXR &= 0xBF;       /* 定时器时钟 12T 模式 */
	TMOD &= 0x0F;       /* 设置 T1 为模式 0（16 位自动重载） */
	TL1   = 0x18;       /* 定时初值（低 8 位） */
	TH1   = 0xFC;       /* 定时初值（高 8 位） */
	TF1   = 0;
	TR1   = 1;
	EA    = 1;
	ET1   = 1;
}

/*------------------------------------------------------------
 *  Timer0_Init - 定时器 0 初始化（外部脉冲计数 @P3.4）
 *  模式 1：16 位计数器，C/T=1（计数 T0 引脚外部脉冲）
 *------------------------------------------------------------*/
void Timer0_Init(void)
{
	AUXR &= 0x7F;       /* 定时器时钟 12T 模式 */
	TMOD &= 0xF0;       /* 清除 T0 模式位 */
	TMOD |= 0x05;       /* T0 = 模式 1 + 计数器（C/T=1） */
	TL0   = 0x00;
	TH0   = 0x00;
	TF0   = 0;
	TR0   = 1;
}

/*------------------------------------------------------------
 *  uart1_isr - 串口 1 接收中断
 *  约定：每收到一个字节存入缓冲区；10ms 内无新数据视为帧结束
 *------------------------------------------------------------*/
void uart1_isr() interrupt 4
{
	if (RI)
	{
		uart_tick = 0;                              /* 收到数据后超时计时器清零 */
		uart_rec_string[uart_index++] = SBUF;       /* 数据存入缓冲 */
		RI = 0;
	}
}

/*------------------------------------------------------------
 *  main - 程序主入口
 *------------------------------------------------------------*/
void main(void)
{
	system_init();                  /* 系统外设初始化（关 LED / 蜂鸣器 / 继电器） */
	ds18b20_set_resolution(3);      /* DS18B20 设置为 12 位精度 */
	Uart1_Init();                   /* 串口 1 初始化 */
	rtc_set(ucrtc);                 /* 写入初始时分秒 */
	rtc_set_date(date);             /* 写入初始年月日星期 */
	Timer1Init();                   /* 1ms 节拍 */
	Timer0_Init();                  /* 频率计 */

	while (1)
	{
		uart_proc();                /* 串口处理 */
		key_proc();                 /* 按键处理 */
		seg_proc();                 /* 数据采集与显示 */
	}
}
