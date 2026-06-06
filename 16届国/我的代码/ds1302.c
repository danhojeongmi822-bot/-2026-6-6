/*	# 	DS1302代码片段说明
	1. 	本文件夹中提供的驱动代码供参赛选手完成程序设计参考。
	2. 	参赛选手可以自行编写相关代码或以该代码为基础，根据所选单片机类型、运行速度和试题
		中对单片机时钟频率的要求，进行代码调试和修改。
*/								
#include "ds1302.h"


sbit SDA = P2^3;
sbit RST = P1^3;
sbit SCK = P1^7;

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

void ds1302_read(unsigned char *ucrtc)
{
	unsigned char temp1[3];
	unsigned char temp2[3];
	
	do{
		temp1[0] = Read_Ds1302_Byte(0x85);
		temp1[1] = Read_Ds1302_Byte(0x83);
		temp1[2] = Read_Ds1302_Byte(0x81);

		temp2[0] = Read_Ds1302_Byte(0x85);
		temp2[1] = Read_Ds1302_Byte(0x83);
		temp2[2] = Read_Ds1302_Byte(0x81);
		
		
	}while(temp1[0]!=temp2[0] || temp1[1]!=temp2[1] || temp1[2]!=temp2[2]);
	
	ucrtc[0] = temp2[0]/16*10+temp2[0]%16;
	ucrtc[1] = temp2[1]/16*10+temp2[1]%16;
	ucrtc[2] = temp2[2]/16*10+temp2[2]%16;

}

void ds1302_wrist(unsigned char *ucrtc)
{
	Write_Ds1302_Byte(0x8e,0x00);
	
	Write_Ds1302_Byte(0x80,ucrtc[2]/10*16 + ucrtc[2]%10);
	Write_Ds1302_Byte(0x82,ucrtc[1]/10*16 + ucrtc[1]%10);
	Write_Ds1302_Byte(0x84,ucrtc[0]/10*16 + ucrtc[0]%10);

	
	Write_Ds1302_Byte(0x8e,0x80);
}


