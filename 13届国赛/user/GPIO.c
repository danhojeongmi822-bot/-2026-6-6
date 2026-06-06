#include "GPIO.h"

unsigned char Led_Time = 0x00;
unsigned char Led_Time_Old = 0xff;

void Led_Loop(unsigned char * ucled)
{
	Led_Time =   ucled[0]<<0|
				 ucled[1]<<1|
				 ucled[2]<<2|
				 ucled[3]<<3|
				 ucled[4]<<4|
				 ucled[5]<<5|
				 ucled[6]<<6|
				 ucled[7]<<7;
	
	if(Led_Time!=Led_Time_Old)
	{
		P0 = ~Led_Time;
		P2 = P2&0x1f|0x80;
		P2&=0x1f;
		Led_Time = Led_Time_Old;
	}
	
}

unsigned char Rtcey_Temp;
unsigned char Rtcey_Temp_Old;

unsigned char  Rtcey(bit eerey)
{
	unsigned char temp;
	
	if(eerey)
		Rtcey_Temp |= 0x10;
	else
		Rtcey_Temp &= (~0x10);
	
	if(Rtcey_Temp!=Rtcey_Temp_Old)
	{
		P0 = Rtcey_Temp;
		
		P2 = P2&0x1f|0xa0;
		P2&=0x1f;
		
		Rtcey_Temp_Old = Rtcey_Temp;
		
		temp = 1;
	}else temp = 0;
	
	
	return temp;

}



void moter(bit eerey)
{
	
	if(eerey)
		Rtcey_Temp |= 0x20;
	else
		Rtcey_Temp &= (~0x20);
	
	if(Rtcey_Temp!=Rtcey_Temp_Old)
	{
		P0 = Rtcey_Temp;
		
		P2 = P2&0x1f|0xa0;
		P2&=0x1f;
		
		Rtcey_Temp_Old = Rtcey_Temp;
		
		
	}
	


}