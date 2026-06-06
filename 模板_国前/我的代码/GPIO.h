#include <STC15F2K60S2.H>

void Init(void);
void Led_Loop(unsigned char * ucled);
void Seg_Loop(unsigned char wela,unsigned char dula,bit point);
void buzzer(bit error);
void Timer1_Init(void);
void Timer0_Init(void);
void Uart1_Init(void);
unsigned char Key_Get(void);
unsigned char Ultr_Read(unsigned int pcf);
unsigned char wear_Read(void);

void Relay(bit error);
































