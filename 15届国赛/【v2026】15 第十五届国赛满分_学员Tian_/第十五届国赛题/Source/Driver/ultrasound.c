#include "ultrasound.h"
#include "intrins.h"

sbit US_TX = P1^0;
sbit US_RX = P1^1;

void Delay10us(void)	//@12.000MHz
{
	unsigned char data i;

	_nop_();
	_nop_();
	i = 27;
	while (--i);
}


unsigned char Ultrasound_Read()
{
	unsigned int time;
	
	CMOD = 0x00;
	CL = CH = 0;
	
	US_TX = 1;Delay10us();US_TX = 0;
	
	CR = 1;
	while((US_RX == 1) && (CF == 0));
	CR = 0;
	
	if(CF == 0)
	{
		time = (CH << 8)| CL;
		return time *0.017;
	}
	else
	{
		CF = 0;
		return 0;
	}
}