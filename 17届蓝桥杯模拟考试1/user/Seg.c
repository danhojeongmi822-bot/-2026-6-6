#include "Seg.h"

unsigned char dula[] = {0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f,0x00,0x38,0x77,0x40};
unsigned char wela = 0;

void Seg_LOOP(unsigned char wela,dela,point)
{
	unsigned char temp;
	
	P0 = 0x00;
	temp = P2 & 0x1f;
	temp = temp | 0xe0;
	P2 = temp;
	temp = P2 & 0x1f;
	P2 = temp;
	
	P0 = ~(0x01<<wela);
	temp = P2 & 0x1f;
	temp = temp | 0xc0;
	P2 = temp;
	temp = P2 & 0x1f;
	P2 = temp;
	
	P0 = dula[dela];
	if(point) P0|=0x80;
	temp = P2 & 0x1f;
	temp = temp | 0xe0;
	P2 = temp;
	temp = P2 & 0x1f;
	P2 = temp;
	
}