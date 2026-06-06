#include <STC15F2K60S2.H>

unsigned char Led_temp;
unsigned char Led_temp_Old;

void Led_Loop(unsigned char *ucled)
{
	Led_temp = ucled[0]<<0 | 
			   ucled[1]<<1 | 
			   ucled[2]<<2 | 
		       ucled[3]<<3 | 
			   ucled[4]<<4 | 
			   ucled[5]<<5 | 
			   ucled[6]<<6 | 
			   ucled[7]<<7;

		if(Led_temp!=Led_temp_Old)
		{
			P0 = ~Led_temp;
			P2 = P2&0x1f|0x80;
			P2&=0x1f;
			Led_temp_Old = Led_temp;
		}
}


