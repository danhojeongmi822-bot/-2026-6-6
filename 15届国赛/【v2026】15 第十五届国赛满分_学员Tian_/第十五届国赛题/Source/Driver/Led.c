#include "Led.h"

idata unsigned char temp_1 = 0x00;
idata unsigned char temp_1_old = 0xff;

void Led_Disp(unsigned char *ucLed)
{
	temp_1 = 0x00;
	temp_1 = (ucLed[0]<<0)|
					 (ucLed[1]<<1)|
					 (ucLed[2]<<2)|
					 (ucLed[3]<<3)|
					 (ucLed[4]<<4)|	 
					 (ucLed[5]<<5)|
					 (ucLed[6]<<6)|
					 (ucLed[7]<<7);
	
	if(temp_1 != temp_1_old)
	{
		P0 = ~temp_1;
		P2 = P2 & 0x1f | 0x80;
		P2 &= 0x1f;
		
		temp_1_old = temp_1;
	}
}

void Led_Off()
{
	P0 = 0xff;
	P2 = P2 & 0x1f | 0x80;
	P2 &= 0x1f;
	
	temp_1_old = 0x00;
}

idata unsigned char temp_2 = 0x00;
idata unsigned char temp_2_old = 0xff;

void Beep(bit enable)
{
	if(enable) temp_2 |= 0x40;
	else temp_2 &= ~0x40;
	
	if(temp_2 != temp_2_old)
	{
		P0 = temp_2;
		P2 = P2 & 0x1f | 0xa0;
		P2 &= 0x1f;
		
		temp_2_old = temp_2;
	}
}

void Motor(bit enable)
{
	if(enable) temp_2 |= 0x20;
	else temp_2 &= ~0x20;
	
	if(temp_2 != temp_2_old)
	{
		P0 = temp_2;
		P2 = P2 & 0x1f | 0xa0;
		P2 &= 0x1f;
		
		temp_2_old = temp_2;
	}
}

void Relay(bit enable)
{
	if(enable) temp_2 |= 0x10;
	else temp_2 &= ~0x10;
	
	if(temp_2 != temp_2_old)
	{
		P0 = temp_2;
		P2 = P2 & 0x1f | 0xa0;
		P2 &= 0x1f;
		
		temp_2_old = temp_2;
	}
}

