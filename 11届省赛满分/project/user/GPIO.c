#include <STC15F2K60S2.H>
unsigned char Led_Temp = 0x00;
unsigned char Led_Temp_Old = 0xff;

void Led_Loop(unsigned char *ucled)
{
	Led_Temp =  ucled[0]<<0 |
				ucled[1]<<1 |
				ucled[2]<<2 |
				ucled[3]<<3 |
				ucled[4]<<4 |
				ucled[5]<<5 |
				ucled[6]<<6 |
				ucled[7]<<7;
	if(Led_Temp!=Led_Temp_Old)
	{
		P0 = ~Led_Temp;
		P2 = P2&0x1f|0x80;
		P2&=0x1f;
		Led_Temp_Old = Led_Temp;
	}
}


unsigned char Relay_temp;
unsigned char Relay_temp_Old;
void Relay(bit on)
{
	if(on)
		Relay_temp|=0x10;
	else
		Relay_temp&=~(0x10);
	
	if(Relay_temp!=Relay_temp_Old)
	{
		P0 = Relay_temp;
		P2 = P2&0x1f|0xa0;
		P2&=0x1f;
		Relay_temp_Old = Relay_temp;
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