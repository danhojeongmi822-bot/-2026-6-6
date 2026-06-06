#include "GPIC.h"
unsigned char LED_Temp_1 = 0x00;
unsigned char LED_Temp_1_Old = 0xff;

void LED_LOOP(unsigned char* ucled)
{
	unsigned char temp;
	
	LED_Temp_1 = 0x00;
	LED_Temp_1 = (ucled[0]<<0) | (ucled[1]<<1) | (ucled[2]<<2) | (ucled[3]<<3) 
						| (ucled[4]<<4) | (ucled[5]<<5) | (ucled[6]<<6) | (ucled[7]<<7 );
	
	if(LED_Temp_1_Old != LED_Temp_1)
	{
		P0 = ~LED_Temp_1;
	
		temp = P2 & 0x1f;
		temp = temp | 0x80;
		P2 = temp;
		temp = P2 & 0x1f;
		P2 = temp;
			
		LED_Temp_1_Old = LED_Temp_1;
	}

}

unsigned char Buzz = 0x00;
unsigned char Buzz_Old = 0xff;

void Buzzer(bit buzz)
{
	unsigned char temp;
	
	if(buzz) 
		Buzz |=0x40;
	else 
		Buzz &= ~(0x40);
	
	if(Buzz_Old != Buzz)
	{
		P0 = Buzz;
	
		temp = P2 & 0x1f;
		temp = temp | 0xa0;
		P2 = temp;
		temp = P2 & 0x1f;
		P2 = temp;
			
		Buzz_Old = Buzz;
	}

}
void LED_ON()
{
	unsigned char temp;
	
	P0 = 0x00;
	temp = P2 & 0x1f;
	temp = temp | 0x80;
	P2 = temp;
	temp = P2 & 0x1f;
	P2 = temp;
}

