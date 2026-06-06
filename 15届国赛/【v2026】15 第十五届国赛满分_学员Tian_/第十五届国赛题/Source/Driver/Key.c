#include "Key.h"

/*----  考NE555的情况下 ----*/
unsigned int Key_Read()
{
	unsigned int Key_State = 0;
	
	P44 = 0; P42 = 1; P35 = 1;
	if(P33 == 0) Key_State |= (0x01<<0);
	if(P32 == 0) Key_State |= (0x01<<1);
	if(P31 == 0) Key_State |= (0x01<<2);
	if(P30 == 0) Key_State |= (0x01<<3);
	
	P44 = 1; P42 = 0; P35 = 1;
	if(P33 == 0) Key_State |= (0x01<<4);
	if(P32 == 0) Key_State |= (0x01<<5);
	if(P31 == 0) Key_State |= (0x01<<6);
	if(P30 == 0) Key_State |= (0x01<<7);
	
	P44 = 1; P42 = 1; P35 = 0;
	if(P33 == 0) Key_State |= (0x01<<8);
	if(P32 == 0) Key_State |= (0x01<<9);
	if(P31 == 0) Key_State |= (0x01<<10);
	if(P30 == 0) Key_State |= (0x01<<11);
	
	P44 = 1; P42 = 1; P35 =1;
	
	return Key_State;
}

/*----  不考NE555的情况下 ----
unsigned int Key_Read()
{
	unsigned int Key_State = 0;

	P44 = 0; P42 = 1; P35 = 1; P34 =1;
	if(P33 == 0) Key_State |= (0x01<<0);
	if(P32 == 0) Key_State |= (0x01<<1);
	if(P31 == 0) Key_State |= (0x01<<2);
	if(P30 == 0) Key_State |= (0x01<<3);
	
	P44 = 1; P42 = 0; P35 =1; P34 =1;
	if(P33 == 0) Key_State |= (0x01<<4);
	if(P32 == 0) Key_State |= (0x01<<5);
	if(P31 == 0) Key_State |= (0x01<<6);
	if(P30 == 0) Key_State |= (0x01<<7);
	
	P44 = 1; P42 = 1; P35 =0; P34 =1;
	if(P33 == 0) Key_State |= (0x01<<8);
	if(P32 == 0) Key_State |= (0x01<<9);
	if(P31 == 0) Key_State |= (0x01<<10);
	if(P30 == 0) Key_State |= (0x01<<11);
	
	P44 = 1; P42 = 1; P35 =1; P34 =0;
	if(P33 == 0) Key_State |= (0x01<<12);
	if(P32 == 0) Key_State |= (0x01<<13);
	if(P31 == 0) Key_State |= (0x01<<14);
	if(P30 == 0) Key_State |= (0x01<<15);
	
	P44 = 1; P42 = 1; P35 =1; P34 =1;
	
	return Key_State;
}
*/


/*---- 考查独立按键 ----
unsigned int Key_Read()
{
	unsigned int Key_State = 0;

	P44 = 0; P42 = 1; P35 = 1; P34 = 1;
	if(P33 == 0) Key_State |= (0x01<<4);
	if(P32 == 0) Key_State |= (0x01<<5);
	if(P31 == 0) Key_State |= (0x01<<6);
	if(P30 == 0) Key_State |= (0x01<<7);
	
	P44 = 1; P42 = 1; P35 = 1; P34 = 1;
	
	return Key_State;
}
*/
	