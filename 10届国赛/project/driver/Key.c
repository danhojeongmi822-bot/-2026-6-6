#include <STC15F2K60S2.H>


unsigned char Key_Get()
{
	unsigned char temp = 0;;
	
	
	P33 = 0; P32 = 1;
	if(P35==0) temp = 12;
	if(P34==0) temp = 16;
	
	P33 = 1; P32 = 0;
	if(P35==0) temp = 13;
	if(P34==0) temp = 17;
	
	return temp;
}