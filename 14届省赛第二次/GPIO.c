#include <STC15F2K60S2.H>

unsigned char temp_Led;
unsigned char temp_Led_Old;

void Led_Loop(unsigned char *ucled)
{
	temp_Led =  ucled[0]<<0 |
				ucled[1]<<1 |
				ucled[2]<<2 |
				ucled[3]<<3 |
				ucled[4]<<4 |
				ucled[5]<<5 |
				ucled[6]<<6 |
				ucled[7]<<7;
	
	if(temp_Led!=temp_Led_Old)
	{
		P0 = ~temp_Led;
		P2 = P2&0x1f|0x80;
		P2&=0x1f;
		temp_Led_Old = temp_Led;
	}
}

void Init()
{
	P0 = 0x00;
		P2 = P2&0x1f|0xa0;
		P2&=0x1f;

	P0 = 0xff;
		P2 = P2&0x1f|0x80;
		P2&=0x1f;
}