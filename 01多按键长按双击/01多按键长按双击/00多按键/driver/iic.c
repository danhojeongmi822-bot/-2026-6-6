/*============================================================
 *  iic.c - 软件 I2C 协议 + PCF8591(AD/DA) + AT24C02(EEPROM)
 *  接线：SCL=P2^0, SDA=P2^1
 *  PCF8591 设备地址：写=0x90  读=0x91
 *  AT24C02 设备地址：写=0xA0  读=0xA1
 *============================================================*/
#include <STC15F2K60S2.H>
#include "intrins.h"

#define DELAY_TIME	10          /* I2C 时序延时 */

sbit scl = P2^0;
sbit sda = P2^1;

/*------------------------------------------------------------
 *  Delay5ms - 5ms 延时（用于 EEPROM 写周期等待）@12MHz
 *------------------------------------------------------------*/
void Delay5ms(void)
{
	unsigned char data i, j;

	i = 59;
	j = 90;
	do
	{
		while (--j);
	} while (--i);
}

/*------------------------------------------------------------
 *  I2C_Delay - I2C 时序延时（n*15 个 NOP）
 *------------------------------------------------------------*/
static void I2C_Delay(unsigned char n)
{
	do
	{
		_nop_(); _nop_(); _nop_(); _nop_(); _nop_();
		_nop_(); _nop_(); _nop_(); _nop_(); _nop_();
		_nop_(); _nop_(); _nop_(); _nop_(); _nop_();
	} while (n--);
}

/*------------------------------------------------------------
 *  I2CStart - 产生起始信号（SCL 高时 SDA 由 1→0）
 *------------------------------------------------------------*/
void I2CStart(void)
{
	sda = 1;
	scl = 1;
	I2C_Delay(DELAY_TIME);
	sda = 0;
	I2C_Delay(DELAY_TIME);
	scl = 0;
}

/*------------------------------------------------------------
 *  I2CStop - 产生停止信号（SCL 高时 SDA 由 0→1）
 *------------------------------------------------------------*/
void I2CStop(void)
{
	sda = 0;
	scl = 1;
	I2C_Delay(DELAY_TIME);
	sda = 1;
	I2C_Delay(DELAY_TIME);
}

/*------------------------------------------------------------
 *  I2CSendByte - 发送一个字节（MSB 先发）
 *  参数：byt-待发送字节
 *------------------------------------------------------------*/
void I2CSendByte(unsigned char byt)
{
	unsigned char i;

	for (i = 0; i < 8; i++)
	{
		scl = 0;
		I2C_Delay(DELAY_TIME);
		if (byt & 0x80)
		{
			sda = 1;
		}
		else
		{
			sda = 0;
		}
		I2C_Delay(DELAY_TIME);
		scl = 1;
		byt <<= 1;
		I2C_Delay(DELAY_TIME);
	}
	scl = 0;
}

/*------------------------------------------------------------
 *  I2CReceiveByte - 接收一个字节（MSB 先收）
 *  返回：接收到的字节
 *------------------------------------------------------------*/
unsigned char I2CReceiveByte(void)
{
	unsigned char da;
	unsigned char i;

	for (i = 0; i < 8; i++)
	{
		scl = 1;
		I2C_Delay(DELAY_TIME);
		da <<= 1;
		if (sda) da |= 0x01;
		scl = 0;
		I2C_Delay(DELAY_TIME);
	}
	return da;
}

/*------------------------------------------------------------
 *  I2CWaitAck - 等待并读取从机应答位
 *  返回：0=ACK, 1=NACK
 *------------------------------------------------------------*/
unsigned char I2CWaitAck(void)
{
	unsigned char ackbit;

	scl = 1;
	I2C_Delay(DELAY_TIME);
	ackbit = sda;
	scl = 0;
	I2C_Delay(DELAY_TIME);

	return ackbit;
}

/*------------------------------------------------------------
 *  I2CSendAck - 主机发送应答位
 *  参数：ackbit=0 → 发送 ACK；ackbit=1 → 发送 NACK
 *------------------------------------------------------------*/
void I2CSendAck(unsigned char ackbit)
{
	scl = 0;
	sda = ackbit;
	I2C_Delay(DELAY_TIME);
	scl = 1;
	I2C_Delay(DELAY_TIME);
	scl = 0;
	sda = 1;
	I2C_Delay(DELAY_TIME);
}

/*------------------------------------------------------------
 *  ad_read - 读取 PCF8591 指定通道的 AD 转换结果
 *  参数：addr-控制字（0x40~0x43 对应通道 0~3）
 *  返回：AD 值（0~255）
 *  说明：连续读两次比对，结果一致才返回（抗抖动）
 *  在双通道读取，滑变0V的时候，光敏有可能跳0V，这个问题目前补影响4T评分，待后续更新补丁
 *------------------------------------------------------------*/
unsigned char ad_read(unsigned char addr)
{
	unsigned char temp1, temp2;

	do
	{
		I2CStart();
		I2CSendByte(0x90);          /* 写设备地址 */
		I2CWaitAck();
		I2CSendByte(addr);          /* 控制字（指定通道） */
		I2CWaitAck();

		I2CStart();
		I2CSendByte(0x91);          /* 读设备地址 */
		I2CWaitAck();

		temp1 = I2CReceiveByte();
		I2CSendAck(1);              /* NACK：单字节读取结束 */
		I2CStop();

		I2CStart();
		I2CSendByte(0x90);
		I2CWaitAck();
		I2CSendByte(addr);
		I2CWaitAck();

		I2CStart();
		I2CSendByte(0x91);
		I2CWaitAck();

		temp2 = I2CReceiveByte();
		I2CSendAck(1);
		I2CStop();
	} while (temp1 != temp2);

	return temp1;
}

/*------------------------------------------------------------
 *  da_write - PCF8591 DA 输出
 *  参数：dat-输出值（0~255）
 *  说明：控制字 0x41 → bit6=1 使能 DA，bit[1:0]=01 选择 AD 通道 1
 *------------------------------------------------------------*/
void da_write(unsigned char dat)
{
	I2CStart();                     /* 启动 I2C 总线 */
	I2CSendByte(0x90);              /* 写设备地址 */
	I2CWaitAck();
	I2CSendByte(0x41);              /* 控制字：使能 DA + 选 AD 通道 1 */
	I2CWaitAck();
	I2CSendByte(dat);               /* DA 输出值 */
	I2CWaitAck();
	I2CStop();
}



/*------------------------------------------------------------
 *  eeprom_write - 向 AT24C02 写入数据
 *  参数：str-数据源指针，addr-起始地址，num-字节数
 *  注意：AT24C02 单次写入不能跨页（每页 8 字节）
 *------------------------------------------------------------*/
void eeprom_write(unsigned char *str, unsigned char addr, unsigned char num)
{
	I2CStart();
	I2CSendByte(0xa0);              /* 写设备地址 */
	I2CWaitAck();
	I2CSendByte(addr);              /* 起始内部地址 */
	I2CWaitAck();

	while (num--)
	{
		I2CSendByte(*str++);        /* 发送一个字节 */
		I2CWaitAck();
		I2C_Delay(200);             /* 简单延时等待写入 */
	}
	I2CStop();

	Delay5ms();                     /* 等待 EEPROM 内部写周期完成 */
}

/*------------------------------------------------------------
 *  eeprom_read - 从 AT24C02 读取数据
 *  参数：str-接收缓冲区，addr-起始地址，num-字节数
 *  说明：先“虚拟写”设置内部地址指针，再以重复起始进入读模式
 *------------------------------------------------------------*/
void eeprom_read(unsigned char *str, unsigned char addr, unsigned char num)
{
	/* 1. 虚拟写：设置 EEPROM 内部地址指针 */
	I2CStart();
	I2CSendByte(0xa0);
	I2CWaitAck();
	I2CSendByte(addr);
	I2CWaitAck();

	/* 2. 重复起始信号，切换到读模式 */
	I2CStart();
	I2CSendByte(0xa1);
	I2CWaitAck();

	while (num--)
	{
		*str++ = I2CReceiveByte();  /* 接收一字节 */
		if (num)
		{
			I2CSendAck(0);          /* ACK：继续接收 */
		}
		else
		{
			I2CSendAck(1);          /* NACK：结束接收 */
		}
	}
	I2CStop();
}
