#include <STC15F2K60S2.H>

//COL1 P44
//COL2 P43
//COl3 P35
//COL4 P34
//ROW1 P30
//ROW2 P31
//ROW3 P32
//ROW4 P33

unsigned char Key_Get()
{
	
	unsigned char temp = 0;
	P44 = 1; P43 = 1; P35 = 0; P34 = 1;
	if(P33==0) temp = 12;
	if(P32==0) temp = 13;
	
	P44 = 1; P43 = 1; P35 = 1; P34 = 0;
	if(P33==0) temp = 16;
	if(P32==0) temp = 17;
	
	return temp;
}