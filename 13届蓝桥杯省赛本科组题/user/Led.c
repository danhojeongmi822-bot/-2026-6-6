#include "Led.h"

unsigned char Led_Temp_1 = 0x00;
unsigned char Led_Temp_1_Old = 0xff;

void Led_Loop(unsigned char* ucled)
{
	unsigned char temp;

    Led_Temp_1 = 0x00;
    Led_Temp_1 = ucled[0]<<0 | ucled[1]<<1 | ucled[2]<<2 | ucled[3]<<3 | ucled[4]<<4 | 
                 ucled[5]<<5 | ucled[6]<<6 | ucled[7]<<7;
    if(Led_Temp_1 != Led_Temp_1_Old)
    {
        P0 = ~Led_Temp_1;
        
        temp = P2 & 0x1f;
        temp = temp | 0x80;
        P2 = temp;
        temp = P2&0x1f;
        P2 = temp;

        Led_Temp_1_Old = Led_Temp_1;

    }

}

void Led_OFF()
{
    unsigned char temp;

    P0 = 0xff;//消隐

        temp = P2 & 0x1f;
        temp = temp | 0x80;
        P2 = temp;
        temp = P2&0x1f;
        P2 = temp;

    Led_Temp_1_Old = 0x00;

}


unsigned char Temp_2 = 0x00;
unsigned char Temp_2_Old = 0xff;

void Relay(bit uclay)
{
    unsigned char temp;

    if(uclay)
    Temp_2 |= 0x10;
    else
    Temp_2 &= 0x10;

    if(Temp_2 != Temp_2_Old)
    {
        P0 = Temp_2;

        temp = P2 & 0x1f;
        temp = temp | 0xa0;
        P2 = temp;
        temp = P2&0x1f;
        P2 = temp;

        Temp_2_Old = Temp_2;
    }
}
