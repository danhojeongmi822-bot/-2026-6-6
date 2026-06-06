#include "GPIO.h"
#include "stdio.h"
#include "string.h"


void Init(void)
{
	P0 = 0xff;
	P2 = P2&0x1f|0x80;
	P2&=0x1f;
	
	P0 = 0x00;
	P2 = P2&0x1f|0xa0;
	P2&=0x1f;
	
}

unsigned char temp_led;
unsigned char temp_led_old;

void Led_Loop(unsigned char *ucled)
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
		P2&=0x1f;	
		temp_led_old = temp_led;
	}

}


void Timer1_Init(void)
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
void Timer0_Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0x7F;			//定时器时钟12T模式
	TMOD &= 0xF0;			//设置定时器模式
	TMOD |= 0x05;
	TL0 = 0;				//设置定时初始值
	TH0 = 0;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
}

unsigned char Seg_dula[] = 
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
0xbf,
0x8c,//P 12
0x86,//E 13
0x88, //A
0x83, //b
0xc6, //C
0xa1, //d
0x86, //E
0x8e 
};


void Seg_Loop(unsigned char wela,unsigned char dula,bit point)
{
	P0 = 0xff;
	P2 = P2&0x1f|0xe0;
	P2&=0x1f;
	
	P0 = 0x01<<wela;
	P2 = P2&0x1f|0xc0;
	P2&=0x1f;
	
	P0 = Seg_dula[dula];
	if(point)
		P0&=0x7f;
	P2 = P2&0x1f|0xe0;
	P2&=0x1f;
}

unsigned char Key_Get(void)
{
	unsigned char temp = 0;
	P44 = 0;P42 = 1;P35 = 1;
	if(P33==0) temp = 4;
	if(P32==0) temp = 5;
	
	P44 = 1;P42 = 0;P35 = 1;
	if(P33==0) temp = 8;
	if(P32==0) temp = 9;

	P44 = 1;P42 = 1;P35 = 1;

	return temp;
}


//串口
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
	EA  = 1;
}

unsigned char temp_relay;
unsigned char temp_relay_old;

void Relay(bit erraber)
{
	if(erraber)
		temp_relay|=0x10;
	else
		temp_relay&= ~0x10;
	if(temp_relay!=temp_relay_old)
	{
		P0 = temp_relay;
		P2 = P2&0x1f|0xa0;
		P2&=0x1f;
		temp_relay_old = temp_relay;
	}
}
void Delay12us(void)	//@12.000MHz
{
	unsigned char data i;

	_nop_();
	_nop_();
	i = 33;
	while (--i);
}


sbit tx = P1^0;
sbit rx = P1^1;
unsigned char wela_Get(unsigned int V_Sheng)
{
	unsigned  char i;
	unsigned int temp;
	CMOD = 0x00;
	CH = CL = 0;
	
	for(i = 0;i<8;i++)
	{
		tx = 1;
		Delay12us();
		tx = 0;
		Delay12us();
	}
	
	CR = 1;
	while(CF==0&&rx==1);
	CR = 0;
	if(CF==0)
	{
		temp = CH<<8|CL;
		return (float)V_Sheng * 100.0f / 1000000.0f / 2.0f * (float)temp ;//S = V T V_Sheng*100*temp2
	}else
	{
		CF = 0;
		return 0;
	}
	
	
	
}



