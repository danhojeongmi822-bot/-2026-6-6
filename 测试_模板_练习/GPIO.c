#include <GPIO.H>
#include "string.h"
#include "stdio.h"


void Init(void)
{
	P0 = 0xff;
	P2 = P2&0x1f|0x80;
	P2 &= 0x1f;
	
	P0 = 0x00;
	P2 = P2&0x1f|0xa0;
	P2 &= 0x1f;
}

unsigned char temp_led;
unsigned char temp_led_old;
void Led_Loop(unsigned char* ucled)
{
	temp_led =   ucled[0]<<0 | 
				 ucled[1]<<1 | 
				 ucled[2]<<2 | 
				 ucled[3]<<3 | 
				 ucled[4]<<4 | 
				 ucled[5]<<5 | 
				 ucled[6]<<6 | 
				 ucled[7]<<7;
		
	if(temp_led!=temp_led_old)
	{
		P0 = ~temp_led;
		P2 = P2&0x1f|0x80;
		P2 &= 0x1f;
		temp_led_old = temp_led;
	}
}

unsigned char seg_dula[] = 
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
0xff,
0x88, //A
0x83, //b
0xc6, //C
0xa1, //d
0x86, //E
0x8e //F
};

void Seg_Loop(unsigned char wela,unsigned char dula,bit point)
{
	P0 = 0xff;
	P2 = P2&0x1f|0xe0;
	P2 &= 0x1f;
		
	
	P0 = 1<<wela;
	P2 = P2&0x1f|0xc0;
	P2 &= 0x1f;
	
	P0 = seg_dula[dula];
	if(point)
		P0&=0x7f;
	P2 = P2&0x1f|0xe0;
	P2 &= 0x1f;
} 
void Delay10us(void)	//@12.000MHz
{
	unsigned char data i;

	_nop_();
	_nop_();
	i = 27;
	while (--i);
}

sbit tx = P1^0;
sbit rx = P1^1;
unsigned char waer_Get(void)
{
		unsigned int time;
		CMOD = 0x00; 
		CH = CL = 0;
		tx = 1; Delay10us(); tx = 0; 
		CR = 1; 
		while ((rx = 1) & (CF = 0)); 
		CR = 0; 
		if (CF == 0) { 
		time = CH < 8 | CL;
		return time * 0.017;
		} else {
		CF = 0;
		return 0; 
		}
			
}
void Uart1_Isr(void) interrupt 4
{

	if (RI)				//检测串口1接收中断
	{
		RI = 0;			//清除串口1接收中断请求位
	}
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

extern char putchar (char ch)
{
	 SBUF = ch;
	while(TI==0);
	TI = 0;
	return ch;
}





