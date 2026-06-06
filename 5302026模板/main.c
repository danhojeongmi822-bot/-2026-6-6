#include <STC15F2K60S2.H>
#include "GPIO.h"
#include "string.h"
#include "ds1302.h"
#include "onewire.h"
#include "iic.h"
#include "stdio.h"

pdata unsigned char ucled[8] = {1,0,1,1,0,0,0,0};
pdata unsigned char Seg_Buf[] = {10,10,10,10,1,2,3,4};
pdata unsigned char Seg_idx = 0;
pdata unsigned char ucrtc[] = {13,12,34};
pdata unsigned char ucrtc_data[] = {26,4,19,7};
pdata unsigned char Seg_Slow = 0,Key_Slow = 0,Uart_Slow = 0;
pdata unsigned char uart_tick = 0;
pdata unsigned char uart_idx = 0;
pdata unsigned char uart_rec_buf[30] = {0};
idata unsigned int Key_Val = 0,Key_Dome = 0,Key_Up = 0,Key_Old = 0;
pdata unsigned int Guang_AD_X100 = 0,Hua_AD_X100 = 0;



unsigned char ui = 0;
unsigned char da_key_X100 = 0;
unsigned int wead_cm;



void Key_Proc(void)
{
	if(Key_Slow<10) return ;
	Key_Slow = 0;
	if(P30 == 0) return ;
	Key_Val = key_Get();
	if(P30 == 0) return ;
	Key_Dome = Key_Val & (Key_Val^ Key_Old);
	Key_Up =  ~Key_Val & (Key_Val^ Key_Old);
	Key_Old = Key_Val;

/***************************************************/
	if(Key_Dome==1)
		ui = ++ui%4;
	if(Key_Dome==16)
		da_key_X100+=50;
	if(Key_Dome==32)
		da_key_X100-=50;
	
}
void Seg_Proc(void)
{
	if(Seg_Slow<100) return;
	Seg_Slow = 0;
	/*************************************************/
	rtc_read(ucrtc);
	rtc_read_data(ucrtc_data);
	Guang_AD_X100 = iic_read(0x41) / 51.0f * 100 ;
	Hua_AD_X100   = iic_read(0x43) / 51.0f * 100 ;
	
	da_sand(da_key_X100/100.0f*51.0f);
	wead_cm = ultr_read();
	
	
	printf("%u\r\n",wead_cm);
	
	
	/*************************************************/
	
	switch(ui)
	{
		case 0:
			Seg_Buf[0] = ucrtc[0]/10;
			Seg_Buf[1] = ucrtc[0]%10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = ucrtc[1]/10;
			Seg_Buf[4] = ucrtc[1]%10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = ucrtc[2]/10;
			Seg_Buf[7] = ucrtc[2]%10;

			break;
		case 1:
			Seg_Buf[0] = ucrtc_data[0]/10;
			Seg_Buf[1] = ucrtc_data[0]%10;
			Seg_Buf[2] = ucrtc_data[1]/10;
			Seg_Buf[3] = ucrtc_data[1]%10;
			Seg_Buf[4] = ucrtc_data[2]/10;
			Seg_Buf[5] = ucrtc_data[2]%10;
			Seg_Buf[6] = ucrtc_data[3]/10;
			Seg_Buf[7] = ucrtc_data[3]%10;
			break;
		case 2:
			Seg_Buf[0] = Guang_AD_X100/100;
			Seg_Buf[1] = Guang_AD_X100/10%10;
			Seg_Buf[2] = Guang_AD_X100%10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = Hua_AD_X100/100;
			Seg_Buf[6] = Hua_AD_X100/10%10;
			Seg_Buf[7] = Hua_AD_X100%10;
			break;
		case 3:
			Seg_Buf[0] = wead_cm/100;
			Seg_Buf[1] = wead_cm/10%10;
			Seg_Buf[2] = wead_cm%10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = 10;
			break;
	}
	
	
	
}


void Uart_Proc(void)
{
	if(uart_tick < 10) return;
	if(uart_idx==0) return;
	
	printf("%s",uart_rec_buf);
	memset(uart_rec_buf,0,uart_idx);
	uart_idx = 0;
	
}

void Uart1_Isr(void) interrupt 4
{
	
	if (RI)				//检测串口1接收中断
	{
		uart_tick = 0;
		uart_rec_buf[uart_idx++] = SBUF;
		RI = 0;			//清除串口1接收中断请求位
	}
}

void Timer1_Isr(void) interrupt 3
{
	Seg_Slow++;Key_Slow++;Uart_Slow++;
	uart_tick++;
	Seg_idx = ++Seg_idx%8;
	if(Seg_Buf[Seg_idx] > 20)
		Seg_Loop(Seg_idx,Seg_Buf[Seg_idx] - ',',1);
	else
		Seg_Loop(Seg_idx,Seg_Buf[Seg_idx],0);
	
	Led_Loop(ucled);
	
}


void main(void)
{
	Init();
	Uart1_Init();
	Timer1_Init();
	rtc_sand(ucrtc);
	rtc_sand_data(ucrtc_data);
	while(1)
	{
		Key_Proc();
		Seg_Proc();
		Uart_Proc();
	}
}
