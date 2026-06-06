#include "GPIO.h"

u8 Temp_1 = 0x00;
u8 Temp_1_Old = 0xff;

void Led_Loop(u8* ucled)
{
	u8 temp;
	Temp_1 = (ucled[0]<<0) | (ucled[1]<<1) | (ucled[2]<<2) | (ucled[3]<<3) 
			| (ucled[4]<<4) | (ucled[5]<<5) | (ucled[6]<<6) | (ucled[7]<<7);
	
	if(Temp_1 != Temp_1_Old)
	{
		P0 = ~Temp_1;
		temp = P2&0x1f;
		temp = temp | 0x80;
		P2 = temp;
		temp = P2 & 0x1f;
		P2 = temp;
	}
	Temp_1_Old = Temp_1;
}