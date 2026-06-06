#ifndef __UART_H
#define __UART_H

#include "STC15F2K60S2.h"

extern bit start;
extern bit rxover;
extern char rxbuf[10];
extern unsigned char rxcnt;
extern char send_buf[20];
extern unsigned char ms_rx;

void initUart1(void);
void uartSendString(char * str);

#endif
