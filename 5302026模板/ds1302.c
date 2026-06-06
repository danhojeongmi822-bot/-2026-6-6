/*	# 	DS1302代码片段说明
	1. 	本文件夹中提供的驱动代码供参赛选手完成程序设计参考。
	2. 	参赛选手可以自行编写相关代码或以该代码为基础，根据所选单片机类型、运行速度和试题
		中对单片机时钟频率的要求，进行代码调试和修改。
*/								
#include "ds1302.h"
sbit SCK = P1^7;
sbit SDA = P2^3;
sbit RST = P1^3;

//
void Write_Ds1302(unsigned  char temp) 
{
	unsigned char i;
	for (i=0;i<8;i++)     	
	{ 
		SCK = 0;
		SDA = temp&0x01;
		temp>>=1; 
		SCK=1;
	}
}   

//
void Write_Ds1302_Byte( unsigned char address,unsigned char dat )     
{
 	RST=0;	_nop_();
 	SCK=0;	_nop_();
 	RST=1; 	_nop_();  
 	Write_Ds1302(address);	
 	Write_Ds1302(dat);		
 	RST=0; 
}

//
unsigned char Read_Ds1302_Byte ( unsigned char address )
{
 	unsigned char i,temp=0x00;
 	RST=0;	_nop_();
 	SCK=0;	_nop_();
 	RST=1;	_nop_();
 	Write_Ds1302(address);
 	for (i=0;i<8;i++) 	
 	{		
		SCK=0;
		temp>>=1;	
 		if(SDA)
 		temp|=0x80;	
 		SCK=1;
	} 
 	RST=0;	_nop_();
 	SCK=0;	_nop_();
	SCK=1;	_nop_();
	SDA=0;	_nop_();
	SDA=1;	_nop_();
	return (temp);			
}

void rtc_sand(unsigned char *ucrtc)
{
	Write_Ds1302_Byte(0x8e,0x00);
	
	Write_Ds1302_Byte(0x80,ucrtc[2]/10*16 + ucrtc[2]%10);
	Write_Ds1302_Byte(0x82,ucrtc[1]/10*16 + ucrtc[1]%10);
	Write_Ds1302_Byte(0x84,ucrtc[0]/10*16 + ucrtc[0]%10);
	
	Write_Ds1302_Byte(0x8e,0x80);
}

void rtc_read(unsigned char *ucrtc)
{
	unsigned char temp_1[3];
	unsigned char temp_2[3];
	
	do
	{
		temp_1[0] = Read_Ds1302_Byte(0x85);
		temp_1[1] = Read_Ds1302_Byte(0x83);
		temp_1[2] = Read_Ds1302_Byte(0x81);
		
		temp_2[0] = Read_Ds1302_Byte(0x85);
		temp_2[1] = Read_Ds1302_Byte(0x83);
		temp_2[2] = Read_Ds1302_Byte(0x81);

		
	} while(temp_1[0]!=temp_2[0]  ||  temp_1[1]!=temp_2[1]   ||   temp_1[2]!=temp_2[2]);
	
	ucrtc[0] = temp_2[0] / 16 * 10 + temp_2[0] % 16;
	ucrtc[1] = temp_2[1] / 16 * 10 + temp_2[1] % 16;
	ucrtc[2] = temp_2[2] / 16 * 10 + temp_2[2] % 16;
}

//ucrtc[0] 年 1 月 2 日 3 星期


void rtc_sand_data(unsigned char *ucrtc)
{
	Write_Ds1302_Byte(0x8e,0x00);
	
	Write_Ds1302_Byte(0x8c,ucrtc[0] / 10 * 16 + ucrtc[0] %10 );
	Write_Ds1302_Byte(0x88,ucrtc[1] / 10 * 16 + ucrtc[1] %10 );
	Write_Ds1302_Byte(0x86,ucrtc[2] / 10 * 16 + ucrtc[2] %10 );
	Write_Ds1302_Byte(0x8a,ucrtc[3] / 10 * 16 + ucrtc[3] %10 );

	Write_Ds1302_Byte(0x8e,0x80);

}

void rtc_read_data(unsigned char *ucrtc)
{
	unsigned char temp[4];
	
	temp[0] = Read_Ds1302_Byte(0x8d);
	temp[1] = Read_Ds1302_Byte(0x89);
	temp[2] = Read_Ds1302_Byte(0x87);
	temp[3] = Read_Ds1302_Byte(0x8b);
	

	ucrtc[0] = temp[0] / 16 * 10 + temp[0] % 16;
	ucrtc[1] = temp[1] / 16 * 10 + temp[1] % 16;
	ucrtc[2] = temp[2] / 16 * 10 + temp[2] % 16;
	ucrtc[3] = temp[3] / 16 * 10 + temp[3] % 16;

	
}



