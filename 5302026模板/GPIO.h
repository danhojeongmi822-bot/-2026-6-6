#include <STC15F2K60S2.H>
void Init(void);

void Led_Loop(unsigned char *ucled);
void Relay(bit einaber);
void motor(bit einaber);
void beep(bit einaber);
unsigned int key_Get(void);
void Seg_Loop(unsigned char wela,unsigned char dula,bit point);
void Uart1_Init(void);
unsigned int ultr_read();
void Timer1_Init(void);


