#include <STC15F2K60S2.H>

sbit col1 = P4^4;
sbit col2 = P4^2;
sbit col3 = P3^5;
sbit col4 = P3^4;

sbit row1 = P3^0;
sbit row2 = P3^1;
sbit row3 = P3^2;
sbit row4 = P3^3;

unsigned char Key_Get()
{
	unsigned char temp = 0;
	
//	col1 = 0;col2 = 1;col3 =1;// col4 = 1;
//	if(row4==0) temp = 4;
//	if(row3==0) temp = 5;
//	if(row2==0) temp = 6;
//	if(row1==0) temp = 7;

//	col1 = 1;col2 = 0;col3 =1;// col4 = 1;
//	if(row4==0) temp = 8;
//	if(row3==0) temp = 9;
//	if(row2==0) temp = 10;
//	if(row1==0) temp = 11;
//	
//	col1 = 1;col2 = 1;col3 =0;// col4 = 1;
//	if(row4==0) temp = 12;
//	if(row3==0) temp = 13;
//	if(row2==0) temp = 14;
//	if(row1==0) temp = 15;
	
//col1 = 1;col2 = 1;col3 =1; col4 = 0;
//if(row4==0) temp = 16;
//if(row3==0) temp = 17;
//if(row2==0) temp = 18;
//if(row1==0) temp = 19;
	

	if(row4==0) temp += 4;
	if(row3==0) temp += 5;
	if(row2==0) temp += 6;
	if(row1==0) temp += 7;
	

	return temp;
}

unsigned char Key_Get_num()
{
	unsigned char temp = 0;
	
	if(row4==0) temp = 4;
	if(row3==0) temp = 5;
	if(row2==0) temp = 6;
	if(row1==0) temp = 7;
	

	return temp;
}