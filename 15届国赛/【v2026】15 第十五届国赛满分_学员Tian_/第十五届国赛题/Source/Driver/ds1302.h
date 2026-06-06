#include <STC15F2K60S2.H>
#include "intrins.h"

void Rtc_Set(unsigned char *ucRtc);
void Rtc_Read(unsigned char *ucRtc);
void Rtc_Set_Date(unsigned char *ucRtc);
void Rtc_Read_Date(unsigned char *ucRtc);
void Rtc_Set_Hour_Format(unsigned char mode); //0-24小时进制 1-12小时进制
