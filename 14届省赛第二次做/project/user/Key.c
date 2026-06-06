#include "Key.h"
unsigned char Key_Get()
{
	unsigned char Keynum = 0;
	P44 = 0; P42 = 1;
	if(P33==0) Keynum = 4;
	if(P32==0) Keynum = 5;
	P44 = 1; P42 = 0;
	if(P33==0) Keynum = 8;
	if(P32==0) Keynum = 9;
	
	return Keynum;
}