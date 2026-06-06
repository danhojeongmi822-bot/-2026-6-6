#include "uart.h"

extern char putchar (char ch)
{
	SBUF = ch;
	while(TI==0);
	TI = 0;
	return 0;
}