#include <STC15F2K60S2.H>
unsigned char iic_read(unsigned char addr);
void eeprom_read(unsigned char *str,unsigned char addr,unsigned char num);
void eeprom_sand(unsigned char *str,unsigned char addr,unsigned char num);
void da_sand(unsigned char da);



