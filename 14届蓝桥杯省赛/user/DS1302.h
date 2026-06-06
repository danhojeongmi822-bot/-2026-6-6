#include <STC15F2K60S2.H>
void Set_Rtc(unsigned char *ucrtc);
void Reat_Rtc(unsigned char *ucrtc);
unsigned char Read_Ds1302_Byte ( unsigned char address );
void Write_Ds1302_Byte( unsigned char address,unsigned char dat );
void Write_Ds1302(unsigned  char temp);