/*============================================================
 *  onewire.c - DS18B20 单总线温度传感器驱动
 *  接线：DQ = P1^4
 *  典型用法：
 *    1) ds18b20_set_resolution(3);   // 上电时设一次
 *    2) t = temperature_read();      // 主循环中周期性读取
 *============================================================*/
#include <STC15F2K60S2.H>

sbit DQ = P1^4;

/*------------------------------------------------------------
 *  Delay_OneWire - 单总线时序软件延时
 *  说明：参数 t 越大延时越长，具体单位与晶振相关
 *------------------------------------------------------------*/
void Delay_OneWire(unsigned int t)
{
	unsigned char i;
	while (t--)
	{
		for (i = 0; i < 12; i++);
	}
}

/*------------------------------------------------------------
 *  Write_DS18B20 - 向 DS18B20 写入一个字节（LSB 先发）
 *------------------------------------------------------------*/
void Write_DS18B20(unsigned char dat)
{
	unsigned char i;
	for (i = 0; i < 8; i++)
	{
		DQ = 0;
		DQ = dat & 0x01;
		Delay_OneWire(5);
		DQ = 1;
		dat >>= 1;
	}
	Delay_OneWire(5);
}

/*------------------------------------------------------------
 *  Read_DS18B20 - 从 DS18B20 读取一个字节（LSB 先收）
 *------------------------------------------------------------*/
unsigned char Read_DS18B20(void)
{
	unsigned char i;
	unsigned char dat;

	for (i = 0; i < 8; i++)
	{
		DQ = 0;
		dat >>= 1;
		DQ = 1;
		if (DQ) dat |= 0x80;
		Delay_OneWire(5);
	}
	return dat;
}

/*------------------------------------------------------------
 *  init_ds18b20 - 复位并检测 DS18B20 是否在线
 *  返回：0=器件存在, 1=未检测到器件
 *------------------------------------------------------------*/
bit init_ds18b20(void)
{
	bit initflag = 0;

	DQ = 1;
	Delay_OneWire(12);
	DQ = 0;
	Delay_OneWire(80);
	DQ = 1;
	Delay_OneWire(10);
	initflag = DQ;
	Delay_OneWire(5);

	return initflag;
}

/*------------------------------------------------------------
 *  temperature_read - 读取并返回当前温度
 *  说明：连续读两次温度寄存器，结果一致才返回（抗抖动）
 *  返回：温度浮点值（℃）
 *------------------------------------------------------------*/
float temperature_read(void)
{
	unsigned char high1, low1, high2, low2;     /* 用于存放温度数据的两个字节 */

	/* 启动一次温度转换 */
	init_ds18b20();
	Write_DS18B20(0xcc);            /* 跳过 ROM */
	Write_DS18B20(0x44);            /* 启动温度转换 */

	/* 连续两次读取暂存器，确保数据稳定 */
	do
	{
		init_ds18b20();
		Write_DS18B20(0xcc);
		Write_DS18B20(0xbe);        /* 读暂存器 */
		low1  = Read_DS18B20();
		high1 = Read_DS18B20();

		init_ds18b20();
		Write_DS18B20(0xcc);
		Write_DS18B20(0xbe);
		low2  = Read_DS18B20();
		high2 = Read_DS18B20();
	} while ((high1 != high2) || (low1 != low2));

	return (float)(high1 << 8 | low1) * 0.0625;
}

/*------------------------------------------------------------
 *  ds18b20_set_resolution - 设置 DS18B20 转换精度
 *  参数：res=0(9位, 0.5℃), res=1(10位, 0.25℃)
 *        res=2(11位, 0.125℃), res=3(12位, 0.0625℃)
 *------------------------------------------------------------*/
void ds18b20_set_resolution(unsigned char res)
{
	unsigned char config;

	/* 根据分辨率生成配置寄存器值（bit4-0 必须保持为 1） */
	switch (res)
	{
		case 0:  config = 0x1F; break;  /* 9 位  (R1=0, R0=0) */
		case 1:  config = 0x3F; break;  /* 10 位 (R1=0, R0=1) */
		case 2:  config = 0x5F; break;  /* 11 位 (R1=1, R0=0) */
		default: config = 0x7F; break;  /* 12 位 (R1=1, R0=1, 默认) */
	}

	/* 1. 写入暂存器 */
	init_ds18b20();
	Write_DS18B20(0xcc);            /* 跳过 ROM */
	Write_DS18B20(0x4e);            /* 写暂存器指令 */
	Write_DS18B20(0x00);            /* TH 报警高字节（不用则填 0） */
	Write_DS18B20(0x00);            /* TL 报警低字节（不用则填 0） */
	Write_DS18B20(config);          /* 配置寄存器 */

	/* 2. 将配置写入 EEPROM（掉电后精度设置仍保存） */
	init_ds18b20();
	Write_DS18B20(0xcc);
	Write_DS18B20(0x48);            /* 复制暂存器到 EEPROM */
}
