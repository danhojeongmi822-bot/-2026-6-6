#include "GPIO.h"
#include <STC15F2K60S2.H>
#include "stdio.h"
void Init(void)
{
	P0 = 0xff;
	P2 = P2&0x1f|0x80;
	P2&=0x1f;
	
	P0 = 0x00;
	P2 = P2&0x1f|0xa0;
	P2&=0x1f;
}

unsigned char led_temp;
unsigned char led_temp_old;

void Led_Loop(unsigned char *ucled)
{
	led_temp =  ucled[0] << 0 |
				ucled[1] << 1 |
				ucled[2] << 2 |
				ucled[3] << 3 |
				ucled[4] << 4 |
				ucled[5] << 5 |
				ucled[6] << 6 |
				ucled[7] << 7;
	if(led_temp!=led_temp_old)
	{
		P0 = ~led_temp;
		P2 = P2&0x1f|0x80;
		P2&=0x1f;
		led_temp_old = led_temp;
	}
}

code unsigned char seg_dula[] = 
{
0xc0, //0
0xf9, //1
0xa4, //2
0xb0, //3
0x99, //4
0x92, //5
0x82, //6
0xf8, //7
0x80, //8
0x90, //9
0xff, //00
0xbf, // - 11 
0xc7, // L 12
0x86, // E 13
0x8c  // P 14
};

void Seg_Loop(unsigned char wela,unsigned char dula,bit point)
{
	P0 = 0xff;
	P2 = P2&0x1f|0xe0;
	P2 &=  0x1f;
	
	P0 = 0x01<<wela;
	P2 = P2&0x1f|0xc0;
	P2 &= 0x1f;
	
	P0 = seg_dula[dula];
	if(point)
		P0&=0x7f;
	P2 = P2&0x1f|0xe0;
	P2&=0x1f;
}

void Timer1_Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0xBF;			//定时器时钟12T模式
	TMOD &= 0x0F;			//设置定时器模式
	TL1 = 0x18;				//设置定时初始值
	TH1 = 0xFC;				//设置定时初始值
	TF1 = 0;				//清除TF1标志
	TR1 = 1;				//定时器1开始计时
	ET1 = 1;				//使能定时器1中断
	EA = 1;
}
unsigned char Key_Get(void)
{
	unsigned char temp = 0;
	P44 = 0; P42 = 1; P35 = 1;
	if(P33==0) temp = 4;
	if(P32==0) temp = 5;
	if(P31==0) temp = 6;
	if(P30==0) temp = 7;	
	P44 = 1; P42 = 0; P35 = 1;
	if(P33==0) temp = 8;
	if(P32==0) temp = 9;
	if(P31==0) temp = 10;
	if(P30==0) temp = 11;	
	P44 = 1; P42 = 1; P35 = 0;
	if(P33==0) temp = 12;
	if(P32==0) temp = 13;
	if(P31==0) temp = 14;
	if(P30==0) temp = 15;	

	P44 = 1; P42 = 1; P35 = 1;

	return temp;
}
extern char putchar (char ch)
{
	SBUF = ch;
	while(TI==0);
	TI = 0;
	return ch;
}

void Uart1_Init(void)
{
	SCON = 0x50;		//8位数据,可变波特率
	AUXR |= 0x01;		//串口1选择定时器2为波特率发生器
	AUXR &= 0xFB;		//定时器时钟12T模式
	T2L = 0xE6;			//设置定时初始值
	T2H = 0xFF;			//设置定时初始值
	AUXR |= 0x10;		//定时器2开始计时
	ES = 1;				//使能串口1中断
	EA = 1;
}
sbit tx = P1^0;
sbit rx = P1^1;
void Delay10us(void)	//@12.000MHz
{
	unsigned char data i;

	_nop_();
	_nop_();
	i = 27;
	while (--i);
}


void Delay12us(void)	//@12.000MHz
{
	unsigned char data i;

	_nop_();
	_nop_();
	i = 33;
	while (--i);
}

void wear_Init(void)
{
		unsigned char i;
	for(i = 0;i<8;i++)
	{
		tx = 1;
		Delay12us();
		tx = 0;
		Delay12us();		
	}

}

unsigned char wear_Get(void)
{
	unsigned int temp;
	CMOD = 0x00;
	CH = CL = 0;
	
	tx = 1;
	Delay12us();
	tx = 0;
//	wear_Init();
	CR = 1;
	while(CF==0&&rx==1);
	CR = 0;
	
	if(CF==0)
	{
		temp = CH<<8|CL;
		return temp*0.017;
	}else
	{
		CF = 0;
		return 0;
	}
}

void Timer0_Init(void)
{
	AUXR &= 0x7F;			//定时器时钟12T模式
	TMOD &= 0xF0;			//设置定时器模式
	TMOD |= 0x05;
	TL0 = 0;				//设置定时初始值
	TH0 = 0;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
}


