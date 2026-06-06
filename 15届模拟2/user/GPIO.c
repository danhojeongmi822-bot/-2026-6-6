#include "GPIO.h"

unsigned char Led_State = 0;
unsigned char Led_State_Old = 0xff;

void Led_Loop(unsigned char *ucled)
{
    unsigned char temp = 0;

    Led_State = (ucled[0]<<0) | (ucled[1]<<1) | (ucled[2]<<2) | (ucled[3]<<3) | (ucled[4]<<4) | (ucled[5]<<5) | (ucled[6]<<6) | (ucled[7]<<7);
    if(Led_State != Led_State_Old)
    {
        P0 = ~Led_State;
        temp = P2 & 0x1f; // 0b00011111
        temp |= 0x80; // 0b11100000
        P2 = temp;
        temp = P2 & 0x1f; // 0b00011111
        P2 = temp;
        Led_State_Old = Led_State;
    }
}