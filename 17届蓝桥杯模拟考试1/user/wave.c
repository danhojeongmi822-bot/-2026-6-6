#include "wave.h"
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


void Ut_wave_Init()
{
	unsigned char i;
	for(i = 0; i < 8; i++)
	{
		Tx = 1;
		Delay12us();
		Tx = 0;
		Delay12us();
	}
}

float Ut_wave_Data()
{
	unsigned int time;
	CH = CL = 0;
	CF = 0;
	CMOD = 0x00;
	
	EA = 0;
	Ut_wave_Init();
	EA = 1;

	/* Lanqiao board: Rx usually stays high until echo; some modules output a high pulse. */
	if(Rx == 1)
	{
		CR = 1;
		while((Rx == 1) && (CF == 0));
		CR = 0;
	}
	else
	{
		CR = 1;
		while((Rx == 0) && (CF == 0));
		if(CF)
		{
			CR = 0;
			CF = 0;
			return 0.00;
		}
		CH = CL = 0;
		CF = 0;
		while((Rx == 1) && (CF == 0));
		CR = 0;
	}
	
	if(CF == 0)
	{
		time = (CH << 8) | CL;
		return (0.017f * time);
	}

	CF = 0;
	return 0.00;
}
