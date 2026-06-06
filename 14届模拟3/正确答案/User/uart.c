#include "uart.h"

bit start = 0;
bit rxover = 0;
char rxbuf[10];
unsigned char rxcnt = 0;
char send_buf[20];
/*
*/
void initUart1(void)		//9600bps@12.000MHz
{
	SCON = 0x50;		//8位数据,可变波特率
	AUXR |= 0x40;		//定时器时钟1T模式
	AUXR &= 0xFE;		//串口1选择定时器1为波特率发生器
	TMOD &= 0x0F;		//设置定时器模式
	TL1 = 0xC7;		//设置定时初始值
	TH1 = 0xFE;		//设置定时初始值
	ET1 = 0;		//禁止定时器1中断
	TR1 = 1;		//定时器1开始计时

	ES = 1;
	
}


//串口发送函数
void uartSendString(char *str)
{
	do{
		SBUF = *str;
		while(TI == 0);
		TI = 0;
		str++;
	}while(*str != 0);
}

//串口中断服务函数
void uartISR(void) interrupt 4
{
	if(RI == 1){
		RI = 0;
		if(start == 1){
			rxbuf[rxcnt++] = SBUF;	//缓存数据
			rxover = 1;
			ms_rx = 0;
		}
	}
}
