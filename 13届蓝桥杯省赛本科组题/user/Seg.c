#include <STC15F2K60S2.H>
#include "Seg.h"
unsigned char Seg_Dula[] = {0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f,0x00,0x71,0x76,0x77,0x73};
unsigned char Seg_Wela = 0x01;

unsigned char Seg_Loop(unsigned char wela, unsigned char dula, unsigned char point)
{
    unsigned char temp; 
    
    P0 = 0xff;
    temp = P2 & 0x1f;
    temp = temp | 0xe0;
    P2 = temp;
    temp = P2&0x1f;
    P2 = temp;

    P0 = (Seg_Dula[dula]);
    if(point) P0 |=0x80;
    temp = P2 & 0x1f;
    temp = temp | 0xe0;
    P2 = temp;
    temp = P2&0x1f;
    P2 = temp;

    P0 = ~(Seg_Wela << wela);
    temp = P2 & 0x1f;
    temp = temp | 0xc0;
    P2 = temp;
    temp = P2&0x1f;
    P2 = temp;
}