#include <STC15F2K60S2.H>

unsigned char AD_Read(unsigned char address);
void DA_Write(unsigned char dat);
void EEPROM_Read(unsigned char *str,unsigned char addr,unsigned char num);
void EEPROM_Write(unsigned char *str,unsigned char addr,unsigned char num);


