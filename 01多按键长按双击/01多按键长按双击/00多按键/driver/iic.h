/*============================================================
 *  iic.h - 软件 I2C / PCF8591(AD/DA) / AT24C02(EEPROM) 接口
 *============================================================*/
#ifndef _IIC_H_
#define _IIC_H_

/* PCF8591：从指定通道读取 AD 转换值（addr：0x40~0x43）*/
unsigned char ad_read(unsigned char addr);

/* PCF8591：DA 输出（dat：0~255 对应 0~Vref）*/
void da_write(unsigned char dat);

/* AT24C02：向 EEPROM 写入 num 个字节
 *   str-数据源指针，addr-起始地址，num-字节数 */
void eeprom_write(unsigned char *str, unsigned char addr, unsigned char num);

/* AT24C02：从 EEPROM 读取 num 个字节
 *   str-接收缓冲区，addr-起始地址，num-字节数 */
void eeprom_read(unsigned char *str, unsigned char addr, unsigned char num);

#endif
