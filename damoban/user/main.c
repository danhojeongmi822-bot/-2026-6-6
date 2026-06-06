#include <STC15F2K60S2.H>

#include "led.h"

unsigned char ucled[8]={0,1,0,1,0,1,0,1};

void main()
{
	while(1)
	{
		Led_Disp(ucled);
		Led_OFF();
		Beep(1);
		Motor(1);
		Relay(1);
	}
	
}