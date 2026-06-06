#include <STC15F2K60S2.H>

unsigned char Led_Temp;
unsigned char Led_Temp_Old;

void Led_Loop(unsigned char *ucled)
{
	Led_Temp =  ucled[0]<<0|
				ucled[1]<<1|
				ucled[2]<<2|
				ucled[3]<<3|
				ucled[4]<<4|
				ucled[5]<<5|
				ucled[6]<<6|
				ucled[7]<<7;
	if(Led_Temp!=Led_Temp_Old)
	{
		P0 = ~Led_Temp;
		P2 = P2 & 0x1f | 0x80;
		P2 &= 0x1f;
		Led_Temp_Old = Led_Temp;
	}
}

void Init()
{
	P0 = 0xff;
	P2 = P2&0x1f|0x80;
	P2&=0x1f;
	
	P0 = 0x00;
	P2 = P2&0x1f|0xa0;
	P2&=0x1f;
}

unsigned char Enabor_temp;
unsigned char Enabor_Old;

void Enabor(bit on)
{
	if(on)
		Enabor_temp |= 0x40;
	else
		Enabor_temp &= ~(0x40);
	
	if(Enabor_temp!=Enabor_Old)
	{
		P0 = Enabor_temp;
		P2 = P2&0x1f|0xa0;
		P2 &= 0x1f;
		Enabor_Old = Enabor_temp;
	}
}