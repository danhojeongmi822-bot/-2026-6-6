#include "GPIO.h"
#include <STC15F2K60S2.H>
#include "stdio.h"

unsigned char wela;
void mian(void)
{
	Uart1_Init();
	
	while(1)
	{
		wela = waer_Get();
		printf("%bu\r\n",wela);
	}
}


