unsigned char Rx_Buf[10] = {0};
unsigned char Rx_Pro;
unsigned char Rx_time;
unsigned char Rx_Flag;


void Uart1_Isp(void)
{

	if(RI==1)
	{
		Rx_Flag = 1;
		Rx_time = 0;
		Rx_Buf[Rx_Pro++] = SBUF;
		RI = 0;
	}
	
	if(Rx_Pro>=10)
	{
		Rx_Pro = 0;
		memset(Rx_Buf,0,10);
	}
}

void Uart_Proc()
{
	if(Rx_Pro==0)
		return;
	if(Rx_time>10)
	{
		Rx_Flag = 0;
		Rx_time = 0;
		//进行处理
		memset(Rx_Buf,0,Rx_Pro);
		Rx_Pro = 0;
		
	}
}