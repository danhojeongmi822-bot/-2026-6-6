#include "GPIO.h"
idata unsigned char Led_Temp = 0x00;
idata unsigned char Led_Temp_Old = 0xff;

void Led_Loop(unsigned char *ucled)
{
	Led_Temp = ucled[0]<<0|ucled[1]<<1|ucled[2]<<2|ucled[3]<<3|ucled[4]<<4
	|ucled[7]<<7|ucled[6]<<6|ucled[5]<<5;
	
	if(Led_Temp!=Led_Temp_Old)
	{
		P0 = ~Led_Temp;
		P2 = P2&0x1f|0x80;
		P2 &= 0x1f;
		
		Led_Temp_Old = Led_Temp;
	}
}
unsigned char Unsi_Timp = 0x00;
unsigned char Unsi_Timp_Old = 0x00;


void Unsi(bit ON)
{
	if(ON)
	{
		Unsi_Timp |= 0x10;
	}else Unsi_Timp &= ~(0x10);
	
	if(Unsi_Timp!=Unsi_Timp_Old)
	{
		P0 = Unsi_Timp;
		P2 = P2&0x1f|0xa0;
		P2 &= 0x1f;
		
		Unsi_Timp_Old = Unsi_Timp;
	}
		
}
void BUZZER(bit ON)
{
	if(ON)
	{
		Unsi_Timp |= 0x40;
	}else Unsi_Timp &= ~(0x40);
	
	if(Unsi_Timp!=Unsi_Timp_Old)
	{
		P0 = Unsi_Timp;
		P2 = P2&0x1f|0xa0;
		P2 &= 0x1f;
		
		Unsi_Timp_Old = Unsi_Timp;
	}
		
}

