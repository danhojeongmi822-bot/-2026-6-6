#include <STC15F2K60S2.H>
#include "stdio.h"

extern char putchar (char ch)
{
	SBUF = ch;
	while(TI==0);
	TI = 1;
	return ch;
}


unsigned char Rx_Buf[] = {10};
unsigned char Rx_Pro;
unsigned char Rx_Temp;
unsigned char Rx_Flag;

void Uart_Isp(void)
{
	if(RI==1)
	{
		Rx_Temp = 0;
		Rx_Flag = 1;
		Rx_Buf[Rx_Pro++] = SBUF;
		
		RI==0;
		
		if(Rx_Pro>10)
		{
			Rx_Pro = 0;
			memset(0,0,10);
		}
	}
}

void Uart_Proc()
{
	if(Rx_Pro==0)
		return;
	if(Rx_Temp>10)
	{
		Rx_Flag = 0;
		Rx_Temp = 0;
		//处理
		memset(Rx_Buf,0,10);
		Rx_Flag = 0;
	}
}
