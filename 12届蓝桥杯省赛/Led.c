#include <STC15F2K60S2.H>

unsigned char Led_temp1 = 0x00;
unsigned char Led_temp1_old = 0xff;

void Led_Rst(unsigned char *ucled)
{
	unsigned char temp;
	Led_temp1 = 0x00;
	Led_temp1 = (ucled[0]<<0)|(ucled[1]<<1)|(ucled[2]<<2)|(ucled[3]<<3)|(ucled[4]<<4)|(ucled[5]<<5)|(ucled[6]<<6)|(ucled[7]<<7);
	if(Led_temp1!=Led_temp1_old)
	{
		P0 = ~Led_temp1;
		
		temp = P2&0x1f;
		temp = temp|0x80;
		P2 = temp;
		temp = P2&0x1f;
		P2 = temp;
		
		Led_temp1_old = Led_temp1;
		
	}
}


void Led_OFF()
{
	unsigned char temp;
	
	P0 = 0xff;
	P0 = ~Led_temp1;
	
	temp = P2&0x1f;
	temp = temp|0x80;
	P2 = temp;
	temp = P2&0x1f;
	P2 = temp;
	
	Led_temp1_old = 0x00;
}