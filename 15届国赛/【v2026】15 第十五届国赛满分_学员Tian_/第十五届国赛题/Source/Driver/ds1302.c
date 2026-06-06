/*	# 	DS1302代码片段说明
	1. 	本文件夹中提供的驱动代码供参赛选手完成程序设计参考。
	2. 	参赛选手可以自行编写相关代码或以该代码为基础，根据所选单片机类型、运行速度和试题
		中对单片机时钟频率的要求，进行代码调试和修改。
*/								
#include "ds1302.h"

sbit SCK = P1^7; 
sbit SDA = P2^3;
sbit RST = P1^3;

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

void Rtc_Set(unsigned char *ucRtc)
{
	Write_Ds1302_Byte(0x8e,0x00);
	
	Write_Ds1302_Byte(0x80,ucRtc[2]/10*16 + ucRtc[2]%10);
	Write_Ds1302_Byte(0x82,ucRtc[1]/10*16 + ucRtc[1]%10);
	Write_Ds1302_Byte(0x84,ucRtc[0]/10*16 + ucRtc[0]%10);
	
	Write_Ds1302_Byte(0x8e,0x80);
}

void Rtc_Read(unsigned char *ucRtc)
{
	unsigned char temp1[3];
	unsigned char temp2[3];
	
	do
	{
		temp1[2] = Read_Ds1302_Byte(0x81);
		temp1[1] = Read_Ds1302_Byte(0x83);
		temp1[0] = Read_Ds1302_Byte(0x85);
		
		temp2[2] = Read_Ds1302_Byte(0x81);
		temp2[1] = Read_Ds1302_Byte(0x83);
		temp2[0] = Read_Ds1302_Byte(0x85);
	}while((temp1[0]!=temp2[0])||(temp1[1]!=temp2[1])||(temp1[2]!=temp2[2]));
	
	if(temp2[0] & 0x80)
		ucRtc[0] = ((temp2[0] & 0x10) >> 4) *10 + (temp2[0] &0x0F);
	else
		ucRtc[0] = ((temp2[0] & 0x30) >> 4) *10 + (temp2[0] &0x0F);
	
	ucRtc[1] = temp2[1]/16 *10 + temp2[1]%16;
	ucRtc[2] = temp2[2]/16 *10 + temp2[2]%16;
}

void Rtc_Set_Date(unsigned char *ucRtc) //年· 月 ·日· 星期
{
	Write_Ds1302_Byte(0x8e,0x00);
	
	Write_Ds1302_Byte(0x8c,ucRtc[0]/10 *16 + ucRtc[0]%10);
	Write_Ds1302_Byte(0x88,ucRtc[1]/10 *16 + ucRtc[1]%10);
	Write_Ds1302_Byte(0x86,ucRtc[2]/10 *16 + ucRtc[2]%10);
	Write_Ds1302_Byte(0x8a,ucRtc[3]/10 *16 + ucRtc[3]%10);
	
	Write_Ds1302_Byte(0x8e,0x80);
}

void Rtc_Read_Date(unsigned char *ucRtc)
{
	unsigned char temp[4];
	
	temp[0] = Read_Ds1302_Byte(0x8D);
	temp[1] = Read_Ds1302_Byte(0x89);
	temp[2] = Read_Ds1302_Byte(0x87);
	temp[3] = Read_Ds1302_Byte(0x8B);
	
	ucRtc[0] = temp[0]/16 *10 + temp[0]%16;
	ucRtc[1] = temp[1]/16 *10 + temp[1]%16;
	ucRtc[2] = temp[2]/16 *10 + temp[2]%16;
	ucRtc[3] = temp[3]/16 *10 + temp[3]%16;
	
}

void Rtc_Set_Hour_Format(unsigned char mode) //0-24小时进制 1-12小时进制
{
	unsigned char hour_reg,hour_dec;  //寄存器源码 十进制码
	unsigned char is_pm; //判断是否是下午
	unsigned char is_12_now; //判断是否是十二小时进制
	
	hour_reg = Read_Ds1302_Byte(0x85); // 提取寄存器源码
	is_12_now = (hour_reg & 0x80) ? 1:0; 
	
	if(is_12_now) //如果是十二小时进制 判断是否是下午 提取十二小时进制时间
	{
		is_pm =  (hour_reg & 0x20) ? 1:0;
		hour_dec = ((hour_reg & 0x10)>>4) *10 + (hour_reg & 0x0F);
	}
	else //如果不是十二小时进制 提取二十四小时进制时间
		hour_dec = ((hour_reg & 0x30)>>4) *10 + (hour_reg & 0x0F);
	
	Write_Ds1302_Byte(0x8E,0x00); //关闭写保护
	
	if(mode == 1)
	{
		/*--- 目标12小时进制 ---*/
	  if(!is_12_now)
		{
			if(hour_dec == 0) {is_pm = 0; hour_dec = 12;}
			else if(hour_dec <12) {is_pm = 0;}
			else if(hour_dec == 12) {is_pm = 1;}
			else {is_pm = 1;hour_dec-=12;}
		}
		Write_Ds1302_Byte(0x84,(0x80) | (is_pm ? 0x20:0x00) | (hour_dec/10 *16 + hour_dec % 10));
	}
	else
	{
		/*--- 目标24小时进制 ---*/
		if(is_12_now)
		{
			if(is_pm) {if(hour_dec != 12) hour_dec += 12;}
			else {if(hour_dec == 12) hour_dec = 0;}
		}
		Write_Ds1302_Byte(0x84,hour_dec/10 *16 + hour_dec % 10);
	}
	
	Write_Ds1302_Byte(0x8E,0x80);
}


