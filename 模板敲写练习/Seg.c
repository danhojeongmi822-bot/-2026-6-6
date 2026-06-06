
#include <STC15F2K60S2.H>
#include "Seg.h"
unsigned char seg_dula[] = {0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f,0x00,0x88};
//我的板子和蓝桥杯的不完全相同，经验证段选均正确
void Seg_Disp(unsigned char wela,dula,point)
{
	unsigned char temp;
	//消隐
	P0 = 0xff;
	
	temp = P2&0x1f;
	temp = temp|0xe0;
	P2 = temp;
	temp = P2&0x1f;
	P2 = temp;
	
	
	
	//位选
	P0 = ~(0x01<<wela);
	
	temp = P2&0x1f;
	temp = temp|0xc0;//位选0xc0
	P2 = temp;
	temp = P2&0x1f;
	P2 = temp;
	
	//段选

	P0 = seg_dula[dula];
	if(point==1) P0 |= 0x80;

	temp = P2&0x1f;
	temp = temp|0xe0;//位选0xe0
	P2 = temp;
	temp = P2&0x1f;
	P2 = temp;
}