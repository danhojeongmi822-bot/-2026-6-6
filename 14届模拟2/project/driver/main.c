#include <main.H>



unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_pro;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char ucled[] = {0,0,0,0,0,0,0,0};

unsigned char Seg_Slow;
unsigned char Key_Slow;

bit ui = 0;


unsigned int ADC_num_X100 = 0;


unsigned char DS_Slow;
float T;

unsigned char Uart_Buf[10] = {0};
unsigned char Uart_Index;
unsigned char Uart_Time;
unsigned char Uart_Flag;


bit SUO_Ding;
unsigned char f100ms;
bit f100ms_t = 0;
void T_Proc()
{
	if(DS_Slow<200)
		return;
	DS_Slow = 0;
	
	
	T = DS18B20_Read();
}


void Seg_Proc()
{
	if(Seg_Slow<80)
		return;
	Seg_Slow = 0;
	
	
	ADC_num_X100 = ((float)PCF_ADC_Read(0x43)/255.0*5.0)*100.0;
	
	
	
	
	
	if(!ui)//温度
	{
		Seg_Buf[0] = 11;
		Seg_Buf[1] = 1;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		Seg_Buf[5] = (unsigned char)T/10;
		Seg_Buf[6] = (unsigned char)T%10+',';
		Seg_Buf[7] = (unsigned char)(T*10)%10;
		

	}else//电压
	{
		Seg_Buf[0] = 11;
		Seg_Buf[1] = 2;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;

		Seg_Buf[5] = ADC_num_X100/100+',';
		Seg_Buf[6] = ADC_num_X100/10%10;
		Seg_Buf[7] = ADC_num_X100%10;	
		
	}
	
	
}

void Key_Proc()
{
	if(Key_Slow<20)
		return;
	Key_Slow = 0;
	
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	if(Key_Dome==4)
		SUO_Ding = 1;
	if(Key_Dome==5)
		SUO_Ding = 0;
	if(Key_Dome==12&&!SUO_Ding)
		if(ui)
			printf("Voltage:%bu.%bu%buV",(unsigned char)(ADC_num_X100/100),(unsigned char)(ADC_num_X100/10%10),(unsigned char)(ADC_num_X100%10));
		else
			printf("TEMP:%bu.%buC",(unsigned char)T,(unsigned char)(T*10)%10);

}

void Uart_Proc()
{
	if(Uart_Index==0)
		return;
	if(Uart_Time>=10)
	{
		Uart_Time = 0;
		Uart_Flag = 0;
		
		if(Uart_Buf[0]=='A')
			if(!SUO_Ding)
				ui = 0;
		if(Uart_Buf[0]=='B')
			if(!SUO_Ding)
				ui = 1;
		
		
		
		memset(Uart_Buf,0,Uart_Index);
		Uart_Index = 0;
	}
}


void Uart1_Isr(void) interrupt 4
{
	if (RI)				//检测串口1接收中断
	{
		Uart_Flag = 1;
		Uart_Time = 0;
		Uart_Buf[Uart_Index++] = SBUF;
		
		RI = 0;			//清除串口1接收中断请求位
	}
	if(Uart_Index>=10)
	{
		Uart_Index = 0;
		memset(Uart_Buf,0,10);
	}
}

void Uart1_Init(void)	//9600bps@12.000MHz
{
	SCON = 0x50;		//8位数据,可变波特率
	AUXR |= 0x01;		//串口1选择定时器2为波特率发生器
	AUXR &= 0xFB;		//定时器时钟12T模式
	T2L = 0xE6;			//设置定时初始值
	T2H = 0xFF;			//设置定时初始值
	AUXR |= 0x10;		//定时器2开始计时
	ES = 1;				//使能串口1中断
	EA = 1;
	
}



void GPIO_Proc()
{
	
	if(T >= 28.0)
		Unsi(1);
	else
		Unsi(0);
	
	if(ADC_num_X100>360)
		BUZZER(1);
	else
		BUZZER(0);
	
	if(f100ms_t&&SUO_Ding)
		ucled[2] = 1;
	else
		ucled[2] = 0;
}

void Timer0_Isr(void) interrupt 1
{
	Seg_Slow++;
	Key_Slow++;
	DS_Slow++;
	
	if(Seg_pro++>8)
		Seg_pro = 0;
	if(Seg_Buf[Seg_pro]>20)
		Seg_Loop(Seg_pro,Seg_Buf[Seg_pro]-',',1);
	else
		Seg_Loop(Seg_pro,Seg_Buf[Seg_pro],0);
	
	Led_Loop(ucled);
	
	
	if(Uart_Flag)
		Uart_Time++;
	
	if(!ui)
	{
		ucled[0] = 1;
		ucled[1] = 0;
	}
		
	else
	{
		ucled[0] = 0;
		ucled[1] = 1;
	}
		
	if(SUO_Ding)
		f100ms++;
	if(f100ms>=100)
	{
		f100ms_t  = !f100ms_t;
		f100ms = 0;
	}
		
	
}

void Delay750ms(void)	//@12.000MHz
{
	unsigned char data i, j, k;

	_nop_();
	_nop_();
	i = 35;
	j = 51;
	k = 182;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}

void main()
{
	Init();
	
	T = DS18B20_Read();
	Delay750ms();
	Uart1_Init();
	Timer0Init();
	
	while(1)
	{
		GPIO_Proc();
		Key_Proc();
		Seg_Proc();
		Uart_Proc();
		T_Proc();
	}
}