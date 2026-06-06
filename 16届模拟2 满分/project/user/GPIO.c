#include <STC15F2K60S2.H>

unsigned char Temp_Led;
unsigned char Temp_Led_Old;

void Led_Loop(unsigned char *ucled)
{
	Temp_Led =  ucled[0]<<0 |
				ucled[1]<<1 |
				ucled[2]<<2 |
				ucled[3]<<3 |
				ucled[4]<<4 |
				ucled[5]<<5 |
				ucled[6]<<6 |
				ucled[7]<<7;
	
	if(Temp_Led!=Temp_Led_Old)
	{
		P0 = ~Temp_Led;
		P2 = P2&0x1f|0x80;
		P2 &= 0x1f;
		Temp_Led_Old = Temp_Led;
	}
}
void Init()
{
	P0 = 0xff;
	P2 = P2&0x1f|0x80;
	P2 &= 0x1f;
	
	P0 = 0x00;
	P2 = P2&0x1f|0xa0;
	P2 &= 0x1f;
}