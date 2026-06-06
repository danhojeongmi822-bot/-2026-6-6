#include <STC15F2K60S2.H>
sbit Tx = P1^0;
sbit Rx = P1^1;

void Delay12us()		//@12.000MHz
{
	unsigned char i;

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

unsigned int Wear_wirst()
{
	unsigned int temp;
	
	CMOD = 0;
	CH = CL = 0;
	
	wear_Init();
	
	CR = 1;
	
	while(Rx == 1&&CF == 0);
	CR = 0;
	
	if(CF==0)
		return (CH<<8|CL)*0.017;
	else
	{
		CF = 0;
		return 0;
	}
		
	
}
