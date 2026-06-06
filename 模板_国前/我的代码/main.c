#include <STC15F2K60S2.H>
#include "GPIO.h"
#include "stdio.h"
#include "string.h"
#include "ds1302.h"
#include "iic.h"
#include "onewire.h"
#include "math.h"

idata unsigned char ucled[] = {1,0,0,0,0,0,0,0};
idata unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
idata unsigned char Seg_idx = 0;
idata unsigned char Seg_Slow = 0;
idata unsigned char Key_Slow = 0;
idata unsigned char Key_Val = 0,Key_Dome = 0;Key_Up = 0,Key_Old = 0;
idata unsigned char uart_tick = 0;
idata unsigned char uart_buf[20] = {0};
idata unsigned char uart_idx = 0;
idata unsigned char ucRtc[3] = {23,59,59};
idata unsigned char ucrtc_data[4] = {1,1,3,26};
idata unsigned int Guang_ADC_5X100 = 0;
idata unsigned char numbre = 0;
idata unsigned int EEPROM_temp_number = 999;
idata unsigned int T_X10;
idata unsigned char wear;
idata unsigned char wear_data;
idata unsigned int NE555_number = 0;
idata unsigned int f1000ms_NE555 =0;
idata unsigned char f200ms_NE555 = 0;
idata unsigned int NE555_PCG = 0;



idata unsigned char ui = 0;
pdata unsigned char Shengyv_tick = 5;
pdata unsigned char Tick_Chanshu = 5;
pdata unsigned char Zhedang_Flag;
pdata unsigned int f1000ms = 0;
pdata unsigned int f3000ms = 0;
bit tingliu1_Flag = 0;
idata bit Gongzuo_Falg = 0;
bit f3000ms_Stater_Flag = 0;
bit f1000ms_tingzhi_Flag;
bit Flag = 0;
bit Mode3_f3000ms_Falg;
unsigned int Mode3_f3000ms = 0;
bit f3000ms_mode4_Flag = 1;
unsigned int f3000ms_mode4 = 0;


unsigned char mode;// 0 :欢迎状态 1 工作倒计时状态 2 等待三秒状态 3 计时结束继续停留三秒状态 4 设置状态 



void Seg_Proc(void)
{
	if(Seg_Slow<80) return;
	Seg_Slow = 0;
	
	ds1302_Read(ucRtc);
	ds1302_Read_data(ucrtc_data);
	Guang_ADC_5X100 = ADC_Read(0x41)/51.0f*100;
	printf("%u,%bu,%bu\r\n",Guang_ADC_5X100,(unsigned char)Flag,(unsigned char)tingliu1_Flag);
	/**********************************************************/
	//信号处理

//		Zhedang_Flag = 1;
//	else
//		Zhedang_Flag = 0;

	/*********************************************************/
	
	switch(ui)
	{
		case 0:
			Seg_Buf[0] = 11; 
			Seg_Buf[1] = 12;
			Seg_Buf[2] = 13;
			Seg_Buf[3] = 13;
			Seg_Buf[4] = 0;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = 10;
			break;
		case 1:
			Seg_Buf[0] = 14; 
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = Shengyv_tick/10;
			Seg_Buf[7] = Shengyv_tick%10;
			break;
		case 2:
			Seg_Buf[0] = 12; 
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = Tick_Chanshu/10;
			Seg_Buf[7] = Tick_Chanshu%10;
			break;
	}

	ucled[0] = (ui==0);
	ucled[1] = (ui==1);
	ucled[2] = (ui==2);

	
	switch(mode)
	{
		case 0:
			ui = 0;
			Relay(0);
			if(Guang_ADC_5X100<120)
			{
				mode = 1;
				Shengyv_tick = Tick_Chanshu;
				f1000ms = 0;
			}
			break;
		case 1:
			ui =1;
			f1000ms_tingzhi_Flag = 1;
			Relay(1);
			Mode3_f3000ms = 0;
			if(Guang_ADC_5X100>120)
			{
				f3000ms = 0;
				f3000ms_Stater_Flag = 1;
				mode = 2;
			}else
			if(Shengyv_tick==0)
			{
				f1000ms_tingzhi_Flag = 0;
				Relay(0);
				mode = 3;
				Mode3_f3000ms = 0;
				Mode3_f3000ms_Falg = 1;
			}
			break;
		case 2:
			Relay(0);
			ui = 1;
			f1000ms_tingzhi_Flag = 0;
			if(f3000ms<3000)
			{
				if(Guang_ADC_5X100<120)
				{
					f3000ms_Stater_Flag = 0;
					f1000ms = 0;
					Relay(1);
					f1000ms_tingzhi_Flag = 1;
					mode = 1;
				}
			}else
			{
				mode = 0;
				f3000ms_Stater_Flag = 0;
			}
			break;
		case 3:
			ui = 1;
			Relay(0);
			if(Mode3_f3000ms>3000)
			{
				f3000ms_Stater_Flag = 0;
				mode = 0;
				Mode3_f3000ms = 0;
			}
				
			break;
		case 4:
			ui = 2;
			f3000ms_mode4_Flag = 1;
			if(f3000ms_mode4>3000)
			{
				f3000ms_mode4 = 0;
				f3000ms_mode4_Flag = 0;
				mode = 0;
			}
				
			break;
	}
}

void Key_Proc(void)
{
	if(Key_Slow<10) return;
	Key_Slow = 0;
	
	if(P30==0) return;
	Key_Val = Key_Get();
	if(P30==0) return;
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	
	if(Key_Dome==4)
	{
		switch(mode)
		{
			case 0:
				mode = 4;
				break;
			case 4:
				Tick_Chanshu = Tick_Chanshu >= 30  ?  5 : Tick_Chanshu+5;
				f3000ms_mode4 = 0;
				break;
		}
	}
	
}
void Uart_Proc(void)
{
	if(uart_tick<10) return;
	if(uart_idx==0) return;
	
	
	
	printf("%s\r\n",uart_buf);
	memset(uart_buf,0,uart_idx);
	uart_idx = 0;
}



void main(void)
{

	Init();
	Timer0_Init();	
//	Guang_ADC_5X100 = ADC_Read(0x41)/51.0f*100;
	Uart1_Init();
	Timer1_Init();
	while(1)
	{		
		Seg_Proc();
		Key_Proc();
		Uart_Proc();
		Mode_Proc();
	}
}


void Timer1_Isr(void) interrupt 3
{
	Key_Slow++;Seg_Slow++;uart_tick++;
	Seg_idx = ++Seg_idx%8;
	if(Seg_Buf[Seg_idx] > 20)
		Seg_Loop(Seg_idx,Seg_Buf[Seg_idx]-',',1);
	else
		Seg_Loop(Seg_idx,Seg_Buf[Seg_idx],0);
	Led_Loop(ucled);
	
//	if(++f1000ms_NE555>1000)
//	{
//		f1000ms_NE555 = 0;
//		NE555_number = TH0<<8|TL0;
//		TH0 = TL0 = 0;
//	}
	if(++f200ms_NE555>200)
	{
		f200ms_NE555 = 0;
		NE555_PCG = TH0<<8|TL0;
		NE555_PCG *= 5;
		TH0 = TL0 = 0;
	}
	
	if(f1000ms_tingzhi_Flag)
	{
		if(f1000ms++>1000)
		{
			f1000ms = 0;
			Shengyv_tick--;
		}
	}else
	{
		f1000ms = 0;
		
	}
	
	if(f3000ms_Stater_Flag)
	{
		f3000ms++;
//		if(++f3000ms>3000)
//		{
//		}
	}
	if(Mode3_f3000ms_Falg)
	{
		Mode3_f3000ms++;
	}

	if(f3000ms_mode4_Flag)
		f3000ms_mode4++;

}
void Uart1_Isr(void) interrupt 4
{
	if(RI)
	{
		uart_tick = 0;
		uart_buf[uart_idx++]  = SBUF;
		RI = 0;
	}
}










