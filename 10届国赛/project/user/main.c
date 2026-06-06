#include "main.h"


idata unsigned long int uwTick;
idata unsigned long int Tick_time;
idata unsigned char Tikc_number;

unsigned char ucled[] = {1,0,1,1,0,0,0,0};
unsigned char Seg_Buf[] = {10,10,10,10,10,1,1,1};
unsigned char Seg_Pro;

unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;


unsigned char ui;
unsigned char ui_shujv;
unsigned char ui_can;

float T;
unsigned char T_can = 30;
unsigned int wear_num;
unsigned int wear_can = 35;
unsigned int can_number;
unsigned char T_can_num = 30,wear_can_num = 35;




unsigned char Uart_Buf[10] = {0};
unsigned char Uart_Rx_lndex;
unsigned char Uart_Tick;
unsigned char Uart_Flag;



bit long_12;
bit long_13;
unsigned int f1000ms_12;
unsigned int f1000ms_13;

/************************************************************/

void DAC_Proc()
{
	
}


void Uart_Proc()
{
	if(Uart_Rx_lndex==0)
		return;
	if(Uart_Tick>=10)
	{
		Uart_Tick = 0;
		Uart_Flag = 0;
		//处理一波
		if(strcmp(Uart_Buf,"ST\r\n")==0)
			printf("$%bu,%bu.%bu%bu",(unsigned char)wear_num,(unsigned char)T,(unsigned char)(T*10)%10,(unsigned char)(T*100)%10);
		else if(strcmp(Uart_Buf,"PARA\r\n")==0)
			printf("#%bu,%bu",(unsigned char)wear_can,T_can);
		else
			printf("ERROR\r\n");
		memset(Uart_Buf,0,Uart_Rx_lndex);
		Uart_Rx_lndex = 0;
	}
}
void T_Proc()
{
	T = DS18B20_Read();
}

void wear_Proc()
{
	wear_num = Wear_wirst();
}

void Seg_Proc()
{
	switch(ui)
	{
		case 0://数据界面
			switch(ui_shujv)
			{
				case 0://温度数据显示
						Seg_Buf[0] = 16;	
						Seg_Buf[1] = 10;	
						Seg_Buf[2] = 10;	
						Seg_Buf[3] = 10;	
						Seg_Buf[4] = (unsigned char)T/10;	
						Seg_Buf[5] = (unsigned char)T%10;	
						Seg_Buf[6] = (unsigned char)(T*10)%10 + ',';	
						Seg_Buf[7] = (unsigned char)(T*100)%10;						
					break;
				case 1://距离数据显示
					if(wear_num>99)
						wear_num = 99;
						Seg_Buf[0] = 17;	
						Seg_Buf[1] = 10;	
						Seg_Buf[2] = 10;	
						Seg_Buf[3] = 10;	
						Seg_Buf[4] = 10;	
						Seg_Buf[5] = 10;	
						Seg_Buf[6] = wear_num/10;	
						Seg_Buf[7] = wear_num%10;
					break;
				case 2://变更次数显示
						Seg_Buf[0] = 0+',';	
						Seg_Buf[1] = 10;	
						Seg_Buf[2] = 10;	
						Seg_Buf[3] = can_number<10000? 0 : can_number/1000%10;	
						Seg_Buf[4] = can_number<1000? 0 : can_number/1000%10;	
						Seg_Buf[5] = can_number<100? 0 : can_number/100%10;	
						Seg_Buf[6] = can_number<10? 0 : can_number/10%10;	
						Seg_Buf[7] = can_number%10;
					break;
			}
			break;
		case 1://参数界面
			switch(ui_can)
			{
				case 0://温度参数
						Seg_Buf[0] = 18;	
						Seg_Buf[1] = 10;	
						Seg_Buf[2] = 10;	
						Seg_Buf[3] = 4;	
						Seg_Buf[4] = 10;	
						Seg_Buf[5] = 10;	
						Seg_Buf[6] = wear_can_num/10;	
						Seg_Buf[7] = wear_can_num%10;
					break;
				case 1://距离参数
						Seg_Buf[0] = 18;	
						Seg_Buf[1] = 10;	
						Seg_Buf[2] = 10;	
						Seg_Buf[3] = 5;	
						Seg_Buf[4] = 10;	
						Seg_Buf[5] = 10;	
						Seg_Buf[6] = T_can_num/10;	
						Seg_Buf[7] = T_can_num%10;
					break;
			}
			break;
	}

}
void Key_Proc()
{
	
	
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	if(Key_Dome==13)
	{
		
		ui++;
		if(ui>1)
			ui = 0;
		
		if(ui==1)
			if(Key_Dome==13)
			{
				if(wear_can_num!=wear_can||T_can!=T_can_num)
					can_number++;
				wear_can = wear_can_num;
				T_can = T_can_num;
				EEPROM_wire(&can_number,0,1);
			}
	}
	
	if(Key_Dome==12)
	{
		long_12 = 1;	
	}
	if(Key_Up==12)
	{
		if(f1000ms_12>1000)
		{
			
			can_number = 0;
			f1000ms_12 = 0;
			long_12 = 0;
		}else
		{

			if(ui==0)
			{
				if(Key_Up==12)
					ui_shujv++;
				if(ui_shujv>2)
					ui_shujv = 0;			
			}else
			{
				if(Key_Up==12)
					ui_can++;
				if(ui_can>1)
					ui_can = 0;			
			}	
				
			f1000ms_12 = 0;
			long_12 = 0;
		}
	}
		
	switch(ui)
	{
		case 0:

			

			break;
		case 1:

			
			if(ui_can==1)
			{
				if(Key_Dome == 16)
					T_can_num = T_can_num<10?10:T_can_num-2;
				if(Key_Dome == 17)
					T_can_num = T_can_num>80?80:T_can_num+2;
			}else
			{
				if(Key_Dome == 16)
					wear_can_num = wear_can_num<10?10:wear_can_num-5;
				if(Key_Dome == 17)
					wear_can_num = wear_can_num>80?80:wear_can_num+5;					
			}

				
				
			break;
	}
	if(Key_Dome==13)
	{
		ui_can = 0;
		ui_shujv = 0;
	}
		
	
		

}
void GPIO_Proc()
{
	Led_Loop(ucled);
}
/***************************************************************/
typedef struct 
{
	void (*Tick_fun)(void);
	unsigned long int lack;
	unsigned long int fuck;
} Tick_t;

idata Tick_t Tick_szhuast[] = 
{
	{Seg_Proc,100,0},
	{Key_Proc,20,0},
	{GPIO_Proc,1,0},
	{T_Proc,300,0},
	{wear_Proc,200,0},
	{Uart_Proc,10,0}
};

void Tick_Init()
{
	Tikc_number = sizeof(Tick_szhuast)/sizeof(Tick_t);
}
void Tick_Run()
{
	unsigned char i;
	
	for(i = 0;i<Tikc_number;i++)
	{
		Tick_time = uwTick;
		if(Tick_time>=Tick_szhuast[i].lack + Tick_szhuast[i].fuck)
		{
			Tick_szhuast[i].fuck = Tick_time;
			Tick_szhuast[i].Tick_fun();
		}
	}
}
/*********************************************************************/
void Time1_isp(void) interrupt 3
{
	uwTick++;
	if(long_12)
		f1000ms_12++;
	
	Seg_Pro = ++Seg_Pro%8;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	
	if(Uart_Flag)
		Uart_Tick++;
	
}

void Uart1_isr(void) interrupt 4
{
	if(RI)
	{
		Uart_Flag = 1;
		Uart_Tick = 1;
		Uart_Buf[Uart_Rx_lndex++] = SBUF;
		RI = 0;
		
		if(Uart_Rx_lndex>10)
		{
			Uart_Rx_lndex = 0;
			memset(Uart_Buf,0,10);
		}
	}
}

extern char putchar (char ch)
{
	SBUF = ch;
	while(TI == 0);
	TI = 0;
	return ch;
}

/**************************************************************************/
void main()
{
	UartInit();
	Tick_Init();
	Init();
	Timer1Init();

	while(1)
	{
		Tick_Run();
	}	
}
