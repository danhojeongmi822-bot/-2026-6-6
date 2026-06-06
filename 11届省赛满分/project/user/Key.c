#include <STC15F2K60S2.H>

unsigned char Key_Get()
{
	unsigned char temp = 0;
	P34 = 0;P35 = 1;P43 = 1;P44 = 1;
	if(P33==0) temp = 16;
	if(P32==0) temp = 17;
	
	P34 = 1;P35 = 0;P43 = 1;P44 = 1;
	if(P33==0) temp = 12;
	if(P32==0) temp = 13;
	
	return temp;
}