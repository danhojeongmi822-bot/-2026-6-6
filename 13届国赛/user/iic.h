#include <STC15F2K60S2.H>
void DAC_Sand(unsigned char addr);
unsigned char ADC_Read(unsigned char addr);
void EEPROM_Write(unsigned char *str,unsigned char addr,unsigned char unm);
void EEPROM_Read(unsigned char *str,unsigned char addr,unsigned char unm);