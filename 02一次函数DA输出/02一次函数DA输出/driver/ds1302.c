/*============================================================
 *  ds1302.c - DS1302 实时时钟芯片驱动实现
 *  芯片：DS1302（三线串行接口）
 *  接线：SCK=P1^7, SDA=P2^3, RST=P1^3
 *  说明：所有寄存器均按 BCD 码存放，读写时需做 BCD ←→ 十进制转换
 *============================================================*/
#include <STC15F2K60S2.H>
#include "intrins.h"

sbit SCK = P1^7;        /* 串行时钟 */
sbit SDA = P2^3;        /* 串行数据 */
sbit RST = P1^3;        /* 复位/片选 */

/*------------------------------------------------------------
 *  Write_Ds1302
 *  功能：向 DS1302 写入一个字节（LSB 先发）
 *  参数：temp-待写入字节
 *------------------------------------------------------------*/
void Write_Ds1302(unsigned char temp)
{
	unsigned char i;
	for (i = 0; i < 8; i++)
	{
		SCK = 0;
		SDA = temp & 0x01;
		temp >>= 1;
		SCK = 1;
	}
}

/*------------------------------------------------------------
 *  Write_Ds1302_Byte
 *  功能：向 DS1302 指定地址写入一个字节
 *  参数：address-寄存器地址；dat-待写数据（BCD 码）
 *------------------------------------------------------------*/
void Write_Ds1302_Byte(unsigned char address, unsigned char dat)
{
	RST = 0;	_nop_();
	SCK = 0;	_nop_();
	RST = 1;	_nop_();
	Write_Ds1302(address);
	Write_Ds1302(dat);
	RST = 0;
}

/*------------------------------------------------------------
 *  Read_Ds1302_Byte
 *  功能：从 DS1302 指定地址读出一个字节
 *  参数：address-寄存器地址
 *  返回：读取到的字节（BCD 码）
 *------------------------------------------------------------*/
unsigned char Read_Ds1302_Byte(unsigned char address)
{
	unsigned char i, temp = 0x00;
	RST = 0;	_nop_();
	SCK = 0;	_nop_();
	RST = 1;	_nop_();
	Write_Ds1302(address);
	for (i = 0; i < 8; i++)
	{
		SCK = 0;
		temp >>= 1;
		if (SDA) temp |= 0x80;
		SCK = 1;
	}
	RST = 0;	_nop_();
	SCK = 0;	_nop_();
	SCK = 1;	_nop_();
	SDA = 0;	_nop_();
	SDA = 1;	_nop_();
	return temp;
}



/*------------------------------------------------------------
 *  rtc_set
 *  功能：设置时分秒
 *  参数：ucrtc[0]=时(00-23), ucrtc[1]=分(00-59), ucrtc[2]=秒(00-59)
 *------------------------------------------------------------*/
void rtc_set(unsigned char *ucrtc)
{
	Write_Ds1302_Byte(0x8e, 0x00);                                  /* 关闭写保护 */

	Write_Ds1302_Byte(0x80, ucrtc[2] / 10 * 16 + ucrtc[2] % 10);    /* 秒 */
	Write_Ds1302_Byte(0x82, ucrtc[1] / 10 * 16 + ucrtc[1] % 10);    /* 分 */
	Write_Ds1302_Byte(0x84, ucrtc[0] / 10 * 16 + ucrtc[0] % 10);    /* 时 */

	Write_Ds1302_Byte(0x8e, 0x80);                                  /* 启用写保护 */
}

/*------------------------------------------------------------
 *  rtc_read
 *  功能：读取时分秒（自动适配 12/24 小时制）
 *  参数：ucrtc[0]=时, ucrtc[1]=分, ucrtc[2]=秒
 *  说明：连续读两次进行结果比对，保证数据稳定
 *------------------------------------------------------------*/
void rtc_read(unsigned char *ucrtc)
{
	unsigned char temp1[3];
	unsigned char temp2[3];

	do
	{
		temp1[0] = Read_Ds1302_Byte(0x85);
		temp1[1] = Read_Ds1302_Byte(0x83);
		temp1[2] = Read_Ds1302_Byte(0x81);

		temp2[0] = Read_Ds1302_Byte(0x85);
		temp2[1] = Read_Ds1302_Byte(0x83);
		temp2[2] = Read_Ds1302_Byte(0x81);
	} while ((temp1[0] != temp2[0]) || (temp1[1] != temp2[1]) || (temp1[2] != temp2[2]));

	/* 小时：需区分 12/24 小时制（Bit7=1 为 12 小时制） */
	if (temp2[0] & 0x80)
	{
		/* 12 小时制：仅 Bit4 为十位，Bit3-0 为个位 */
		ucrtc[0] = ((temp2[0] & 0x10) >> 4) * 10 + (temp2[0] & 0x0F);
	}
	else
	{
		/* 24 小时制：Bit5-4 为十位，Bit3-0 为个位 */
		ucrtc[0] = ((temp2[0] & 0x30) >> 4) * 10 + (temp2[0] & 0x0F);
	}
	ucrtc[1] = temp2[1] / 16 * 10 + temp2[1] % 16;
	ucrtc[2] = temp2[2] / 16 * 10 + temp2[2] % 16;
}

/*------------------------------------------------------------
 *  rtc_set_date
 *  功能：设置年月日和星期
 *  参数：ucrtc[0]=年(00-99), ucrtc[1]=月(01-12)
 *        ucrtc[2]=日(01-31), ucrtc[3]=星期(1-7)
 *------------------------------------------------------------*/
void rtc_set_date(unsigned char *ucrtc)
{
	Write_Ds1302_Byte(0x8e, 0x00);                                  /* 关闭写保护 */

	Write_Ds1302_Byte(0x8c, ucrtc[0] / 10 * 16 + ucrtc[0] % 10);    /* 年 */
	Write_Ds1302_Byte(0x88, ucrtc[1] / 10 * 16 + ucrtc[1] % 10);    /* 月 */
	Write_Ds1302_Byte(0x86, ucrtc[2] / 10 * 16 + ucrtc[2] % 10);    /* 日 */
	Write_Ds1302_Byte(0x8a, ucrtc[3] / 10 * 16 + ucrtc[3] % 10);    /* 星期 */

	Write_Ds1302_Byte(0x8e, 0x80);                                  /* 启用写保护 */
}

/*------------------------------------------------------------
 *  rtc_read_date
 *  功能：读取年月日和星期
 *  参数：ucrtc[0]=年, ucrtc[1]=月, ucrtc[2]=日, ucrtc[3]=星期
 *------------------------------------------------------------*/
void rtc_read_date(unsigned char *ucrtc)
{
	unsigned char temp[4];

	temp[0] = Read_Ds1302_Byte(0x8d);   /* 年 */
	temp[1] = Read_Ds1302_Byte(0x89);   /* 月 */
	temp[2] = Read_Ds1302_Byte(0x87);   /* 日 */
	temp[3] = Read_Ds1302_Byte(0x8b);   /* 星期 */

	ucrtc[0] = temp[0] / 16 * 10 + temp[0] % 16;
	ucrtc[1] = temp[1] / 16 * 10 + temp[1] % 16;
	ucrtc[2] = temp[2] / 16 * 10 + temp[2] % 16;
	ucrtc[3] = temp[3] / 16 * 10 + temp[3] % 16;
}

/*------------------------------------------------------------
 *  rtc_set_hour_format
 *  功能：在 12/24 小时制之间切换（自动转换当前小时值）
 *  参数：mode=0 → 24 小时制；mode=1 → 12 小时制
 *  说明：12 小时制下 Bit5(AM/PM)：0=AM, 1=PM
 *------------------------------------------------------------*/
void rtc_set_hour_format(unsigned char mode)
{
	unsigned char hour_reg, hour_dec;
	unsigned char is_pm = 0;
	unsigned char is_12_now;

	hour_reg  = Read_Ds1302_Byte(0x85);
	is_12_now = (hour_reg & 0x80) ? 1 : 0;

	/* 读取当前小时（十进制） */
	if (is_12_now)
	{
		is_pm    = (hour_reg & 0x20) ? 1 : 0;
		hour_dec = ((hour_reg & 0x10) >> 4) * 10 + (hour_reg & 0x0F);
	}
	else
	{
		hour_dec = ((hour_reg & 0x30) >> 4) * 10 + (hour_reg & 0x0F);
	}

	Write_Ds1302_Byte(0x8e, 0x00);      /* 关闭写保护 */

	if (mode == 1)
	{
		/* 目标：12 小时制 */
		if (!is_12_now)                 /* 24 → 12 转换 */
		{
			if      (hour_dec == 0)     { hour_dec = 12; is_pm = 0; }
			else if (hour_dec <  12)    { is_pm = 0; }
			else if (hour_dec == 12)    { is_pm = 1; }
			else                        { hour_dec -= 12; is_pm = 1; }
		}
		Write_Ds1302_Byte(0x84, 0x80 | (is_pm ? 0x20 : 0x00)
		                       | (hour_dec / 10 * 16 + hour_dec % 10));
	}
	else
	{
		/* 目标：24 小时制 */
		if (is_12_now)                  /* 12 → 24 转换 */
		{
			if (is_pm)
			{
				if (hour_dec != 12) hour_dec += 12;
			}
			else
			{
				if (hour_dec == 12) hour_dec = 0;
			}
		}
		Write_Ds1302_Byte(0x84, hour_dec / 10 * 16 + hour_dec % 10);
	}

	Write_Ds1302_Byte(0x8e, 0x80);      /* 启用写保护 */
}
