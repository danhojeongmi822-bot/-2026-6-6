#include <STC15F2K60S2.H>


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

unsigned char wear_Read(float V)
{
	unsigned int temp;
	
	CMOD = 0x00;
	CH = CL = 0;
//	EA = 0;
	wear_Init();
//	EA = 1;
	CR = 1;
	while(Rx == 1&& CF==0);
	CR = 0;
	
	if(!CF)
	{
		temp = CH<<8|CL;
		return (float)temp*(V*100.0f/1000000.0f)/2.0f;
	}else
	{
		CF = 0;
		return 0;
	}
}
