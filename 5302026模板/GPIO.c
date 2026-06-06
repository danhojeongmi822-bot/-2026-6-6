#include "GPIO.h"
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

idata unsigned char temp_led = 0x00;
idata unsigned char temp_led_Old = 0xff;


void Led_Loop(unsigned char *ucled)
{
	temp_led = ucled[0] << 0 |
			   ucled[1] << 1 |
			   ucled[2] << 2 |
	           ucled[3] << 3 |
			   ucled[4] << 4 |
			   ucled[5] << 5 |
			   ucled[6] << 6 |
			   ucled[7] << 7;
	if(temp_led != temp_led_Old)
	{
		P0 = ~temp_led;
			P2 = P2&0x1f|0x80;
			P2&=0x1f;
		temp_led_Old = temp_led;
	}
}

unsigned char temp_2;
unsigned char temp_2_old;
void Relay(bit einaber)
{
	 if(einaber)
		 temp_2|=0x10;
	 else
		 temp_2&=~(0x10);
	 if(temp_2!=temp_2_old)
	 {
			P0 = temp_2;
			P2 = P2&0x1f|0xa0;
			P2&=0x1f;
		 temp_2_old = temp_2;
	 }
}

void motor(bit einaber)
{
	 if(einaber)
		 temp_2|=0x20;
	 else
		 temp_2&=~(0x20);
	 if(temp_2!=temp_2_old)
	 {
			P0 = temp_2;
			P2 = P2&0x1f|0xa0;
			P2&=0x1f;
		 temp_2_old = temp_2;
	 }
}

void beep(bit einaber)
{
	 if(einaber)
		 temp_2|=0x40;
	 else
		 temp_2&=~(0x40);
	 if(temp_2!=temp_2_old)
	 {
			P0 = temp_2;
			P2 = P2&0x1f|0xa0;
			P2&=0x1f;
		 temp_2_old = temp_2;
	 }
}


unsigned int key_Get(void)
{
	unsigned int temp = 0;
	P44 = 0; P42 = 1; P35 = 1;P34 = 1;
	if(P33==0) temp|=(1<<0);
	if(P32==0) temp|=(1<<1);
	if(P31==0) temp|=(1<<2);
	if(P30==0) temp|=(1<<3);

	P44 = 1; P42 = 0; P35 = 1;P34 = 1;
	if(P33==0) temp|=(1<<4);
	if(P32==0) temp|=(1<<5);
	if(P31==0) temp|=(1<<6);
	if(P30==0) temp|=(1<<7);
	
	P44 = 1; P42 = 1; P35 = 0;P34 = 1;
	if(P33==0) temp|=(1<<8);
	if(P32==0) temp|=(1<<9);
	if(P31==0) temp|=(1<<10);
	if(P30==0) temp|=(1<<11);
	
	P44 = 1; P42 = 1; P35 = 1;P34 = 0;
	if(P33==0) temp|=(1<<12);
	if(P32==0) temp|=(1<<13);
	if(P31==0) temp|=(1<<14);
	if(P30==0) temp|=(1<<15);

	P44 = 1; P42 = 1; P35 = 1;P34 = 1;


	return temp;
}

code unsigned char Seg_dula[] = {0xc0, 0xf9, 0xa4, 0xb0, 0x99, 0x92, 0x82, 0xf8, 0x80, 0x90,0xff};

void Seg_Loop(unsigned char wela,unsigned char dula,bit point)
{
	P0 = 0xff;
	P2 = P2&0x1f|0xe0;
	P2&= 0x1f;
	
	P0 = 0x01<<wela;
	P2 = P2&0x1f|0xc0;
	P2&= 0x1f;
	
	P0 = Seg_dula[dula];
	if(point) P0&=0x7f;
	P2 = P2&0x1f|0xe0;
	P2&= 0x1f;
}


void Uart1_Init(void)	//9600bps@12.000MHz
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

//void ultr_Init()
//{
//	unsigned char i;
//	for(i = 0;i<8;i++)
//	{
//		tx = 1;
//		Delay10us();
//		tx = 0;
//	}
//}
unsigned int ultr_read()
{
	unsigned int time;
	
	CMOD = 0x00;
	CH = CL = 0;
	tx = 1;
	Delay10us();
	tx = 0;
	CR = 1;
	while(rx==1 && CF==0);
	CR = 0;
	
	if(CF ==0 )
	{
		time = CH <<8 | CL;
		return time * 0.017f;
	}else
	{
		CF = 0;
		return 0;
		
	}
		
	
	
	
	
	
	
}



void Timer1_Init(void)
{
	AUXR |= 0x40;			//定时器时钟1T模式
	TMOD &= 0x0F;			//设置定时器模式
	TL1 = 0x20;				//设置定时初始值
	TH1 = 0xD1;				//设置定时初始值
	TF1 = 0;				//清除TF1标志
	TR1 = 1;				//定时器1开始计时
	ET1 = 1;				//使能定时器1中断
	EA  = 1;
}


