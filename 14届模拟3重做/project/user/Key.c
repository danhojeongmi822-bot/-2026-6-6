#include <STC15F2K60S2.H>
unsigned char Key_Get()
{
	unsigned char temp = 0;
	
	if(P33==0) temp = 4;
	if(P32==0) temp = 5;
	return temp;
}