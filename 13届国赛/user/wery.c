#include "wery.h"

sbit Tx = P1^0;
sbit Rx = P1^1;

void Delay12us(void)	//@12.000MHz
{
	unsigned char data i;

	_nop_();
	_nop_();
	i = 33;
	while (--i);
}

void wery_Init()
{
	unsigned char i;
	
	EA = 0;
	for(i = 0;i<8;i++)
	{
		Delay12us();
		Tx = 1;
		Delay12us();
		Tx = 0;	
	}

	EA = 1;
}


unsigned int Wery_Texm()
{
	unsigned int temp;
	CMOD = 0x00;
	CH = CL = 0;
	wery_Init();
	CR = 1;
	
	while((Rx == 1)&&(CF==0));
	CR = 0;
	
	if(CF ==0 )
	{
		temp = CH<<8|CL;
		
		return (temp*0.017);
	}else
	{
		CF = 0;
		return 0;
	}
	
}
