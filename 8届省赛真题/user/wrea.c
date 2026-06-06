#include "wrea.h"
sbit TX = P1^0;
sbit RX = P1^1;

void Delay12us(void)	//@12.000MHz
{
	unsigned char data i;

	_nop_();
	_nop_();
	i = 33;
	while (--i);
}

void wrea_Init()
{
	unsigned char i;
	for(i=0;i<8;i++)
	{
		Delay12us();
		TX = 1;
		Delay12us();
		TX = 0;
	}
}

float wrea_Data()
{
	unsigned int temp;
	
	CMOD = 0;
	CH=CL=0;
	

	
	wrea_Init();
	
	CR = 1;
	
	while(RX==1&&CF==0);
	
	CR =  0;
	
	if(CF==0)
	{
		temp = CH<<8|CL;
		return (temp * 0.017);
	}else
	{
		CF = 0;
		return 0;
	}
}