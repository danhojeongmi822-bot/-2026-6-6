#include "wear.h"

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

void wear_Init()
{
	unsigned char i;
	
	for(i = 0;i<8;i++)
	{
		Tx = 1;
		Delay12us();
		Tx = 0;
		Delay12us();
	}
}


unsigned int wear_Read()
{
	unsigned int temp;
	CMOD = 0;
	CH = CL = 0;
	
	
	EA = 0;
	wear_Init();
	EA = 1;
	
	CR = 1;
	
	while(Rx==1&&CF==0);
	CR = 0;
	
	if(CF==0)
	{
		temp  = CH<<8|CL;
		return temp*0.017;
	}else
	{
		CF = 0;
		return 0;
	}
	
}