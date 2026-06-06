#include "main.h"

idata unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
idata unsigned char Seg_Pro;
idata unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
idata unsigned char ucled[] = {0,0,0,0,0,0,0,0,0};


idata unsigned long int uwTick;
idata unsigned long int Tick_Time;
unsigned char Tick_num;


unsigned char T;
unsigned int wear_CM;
float wear_M;
unsigned int wear_time;
unsigned int wear_CM_New;
bit wear_new = 0;




pdata unsigned char Can_wear = 40;
pdata unsigned char Can_T = 30;
pdata char Jiao_zun = 0;
pdata unsigned int Su_Du = 340;
pdata unsigned char DAC_low_X10 = 10;



unsigned char ui;
unsigned char ui_cm_m = 1;
unsigned char ui_Can;
unsigned char ui_gong_cang;

unsigned int f6000ms;
bit f6000ms_t;
unsigned char Led_100ms;


bit Over = 0;
bit DA_Over = 0;

unsigned int CMD_Old_2000ms;
bit CMD_Old;
/*************************************************/

void DAC_Proc()
{
	float VOL = (float)DAC_low_X10/10.0f;
	
	if(Over==0 || DA_Over==0)
		return;
	
	
	if(DAC_low_X10<=10)
	{
		DAC_Sand(VOL*51.0f);
	}else
		if(DAC_low_X10>10&&DAC_low_X10<90)
			DAC_Sand((VOL+((5.0f-VOL)/80.0f)*(float)(DAC_low_X10-10))*51.0f);
		else
	{
		DAC_Sand(5*51);
	}
	
}



void Ji_Lu_Proc()
{
	if(wear_new)
	{
		
		if(f6000ms<6000)
		{
			wear_CM_New = wear_CM;
		}else
		{
			wear_new = 0;
			f6000ms = 0;
			Over = 1;
		}
		
		
	}
}


void wear_T_Proc()
{
	wear_time = wear_Read();
	T = DS18B20_Read();
	
	
	wear_CM = (float)wear_time / 20000.0f * Su_Du + Jiao_zun;
//  wear_CM = ((float)wear_time / 1000000.0f * (float)(Su_Du*100) + (float)Jiao_zun) / 12.0f;
	
}

void Seg_Proc()
{
	switch(ui)
	{
		case 0://测距 
			Seg_Buf[0] = (unsigned char)T/10;
			Seg_Buf[1] = (unsigned char)T%10+',';
			Seg_Buf[2] = (unsigned char)(T*10)%10;
			Seg_Buf[3] = 13;

		
			if(ui_cm_m)//cm界面
			{
				Seg_Buf[4] = wear_CM/1000%10;
				Seg_Buf[5] = wear_CM/100%10;
				Seg_Buf[6] = wear_CM/10%10;
				Seg_Buf[7] = wear_CM%10;
			if(wear_CM<1000)
				Seg_Buf[4] = 10;
			if(wear_CM<100)
				Seg_Buf[5] = 10;
			if(wear_CM<10)
				Seg_Buf[6] = 10;	
			}else//m界面
			{
				wear_M = (float)wear_CM / 100.0f;
			Seg_Buf[4] = (unsigned char)wear_M/10%10;
			Seg_Buf[5] = (unsigned char)wear_M%10+',';
			Seg_Buf[6] = (unsigned char)(wear_M*10)%10;
			Seg_Buf[7] = (unsigned char)(wear_M*100)%10;
		if(wear_M<10)
			Seg_Buf[4] = 10;
		if(wear_M<1)
			Seg_Buf[5] = 10;
		if(wear_M<0.1)
			Seg_Buf[6] = 10;
			}
			break;
		case 1://参数
			if(ui_Can==0)//P1 距离参数
			{
				Seg_Buf[0] = 11;//P
				Seg_Buf[1] = 1;
				Seg_Buf[2] = 10;
				Seg_Buf[3] = 10;
				Seg_Buf[4] = 10;
				Seg_Buf[5] = 10;
				Seg_Buf[6] = Can_wear/10;
				Seg_Buf[7] = Can_wear%10;
			}else       //P2 温度参数
			{
				Seg_Buf[0] = 11;//P
				Seg_Buf[1] = 2;
				Seg_Buf[2] = 10;
				Seg_Buf[3] = 10;
				Seg_Buf[4] = 10;
				Seg_Buf[5] = 10;
				Seg_Buf[6] = Can_T/10;
				Seg_Buf[7] = Can_T%10;
			}
				
			break;
		case 2://工厂
			switch(ui_gong_cang)
			{
				case 0://F1 距离校准值
					if(Jiao_zun>=0)
					{
						Seg_Buf[0] = 12;//F
						Seg_Buf[1] = 1;
						Seg_Buf[2] = 10;
						Seg_Buf[3] = 10;
						Seg_Buf[4] = 10;
						Seg_Buf[5] = Jiao_zun/100%10;
						Seg_Buf[6] = Jiao_zun/10%10;
						Seg_Buf[7] = Jiao_zun%10;
					if(Jiao_zun<100)
							Seg_Buf[5] = 10;
					if(Jiao_zun<10)
							Seg_Buf[6] = 10;					
					}else
					{
						Seg_Buf[0] = 12;//F
						Seg_Buf[1] = 1;
						Seg_Buf[2] = 10;
						Seg_Buf[3] = 10;
						Seg_Buf[4] = 10;
						Seg_Buf[5] = (Jiao_zun*-1)/100%10;
						Seg_Buf[6] = (Jiao_zun*-1)/10%10;
						Seg_Buf[7] = (Jiao_zun*-1)%10;
					if((Jiao_zun*-1)<100)
								Seg_Buf[5] = 13;
					if((Jiao_zun*-1)<10)
							{
								Seg_Buf[5] = 10;
								Seg_Buf[6] = 13;
							}
												
					}

				
				
					
					break;
				case 1://F2 传输速度
					Seg_Buf[0] = 12;//F
					Seg_Buf[1] = 2;
					Seg_Buf[2] = 10;
					Seg_Buf[3] = 10;
					Seg_Buf[4] = Su_Du/1000%10;
					Seg_Buf[5] = Su_Du/100%10;
					Seg_Buf[6] = Su_Du/10%10;
					Seg_Buf[7] = Su_Du%10;
				if(Su_Du<1000)
						Seg_Buf[4] = 10;
				if(Su_Du<100)
						Seg_Buf[5] = 10;
				if(Su_Du<10)
						Seg_Buf[6] = 10;
				
					break;
				case 2://F3 DAC下限设置
					Seg_Buf[0] = 12;//F
					Seg_Buf[1] = 3;
					Seg_Buf[2] = 10;
					Seg_Buf[3] = 10;
					Seg_Buf[4] = 10;
					Seg_Buf[5] = 10;
					Seg_Buf[6] = DAC_low_X10/10+',';
					Seg_Buf[7] = DAC_low_X10%10;
				
					break;
			}
			break;
	}

}

void Key_Proc()
{
	
	if(wear_new)
		return;
	
	Key_Val  = Key_Get();
	Key_Dome = Key_Val&(Key_Old^Key_Val);
	Key_Up = ~Key_Val&(Key_Old^Key_Val);
	Key_Old = Key_Val;
	
	
	if(Key_Val==89)
	{
		CMD_Old = 1;
	}
	if(CMD_Old_2000ms>=2000)
	{
		CMD_Old_2000ms = 0;
		CMD_Old = 0;
		//以下为初始化处理项目
		Can_wear = 40;
		Can_T = 30;
	    Jiao_zun = 0;
		Su_Du = 340;
		DAC_low_X10 = 10;
		ui = 0;		
	}
		
		
	
	switch(Key_Dome)
	{
		case 4:
			ui++;
		if(ui>2)
			ui = 0;
		ui_cm_m = 1;
		ui_Can = 0;
		ui_gong_cang = 0;
			break;
		case 5:
			switch(ui)
			{
				case 0://测距界面下
					ui_cm_m = !ui_cm_m;
					break;
				case 1://参数界面下
					ui_Can = !ui_Can;
					break;
				case 2://工厂模式下
					ui_gong_cang++;
					if(ui_gong_cang>2)
						ui_gong_cang = 0;
					break;
						
			}
		
			break;
		case 8:
			switch(ui)
			{

				case 0://记录按键
					wear_new = 1;
					break;
					
				
				case 1:
					if(ui_Can==0)
						Can_wear = Can_wear>=90?10:Can_wear+10;
					else
						Can_T = Can_T>=80?0:Can_T+1;
					break;
				case 2:
					switch(ui_gong_cang)
					{
						case 0:
							Jiao_zun = Jiao_zun>=90?-90:Jiao_zun+5;
							break;
						case 1:
							Su_Du = Su_Du>=9990?10:Su_Du+10;
							break;
						case 2:
							DAC_low_X10 = DAC_low_X10>=20?1:DAC_low_X10+1;
							break;
					}
					break;
			}
			break;
			
			
		case 9:
			switch(ui)
			{

				case 0://输出DAC按键
					DA_Over = 1;
					break;
				case 1:
					if(ui_Can==0)
						Can_wear = Can_wear<=10?90:Can_wear-10;
					else
						Can_T = Can_T<=0?80:Can_T-1;
					break;
				case 2:
					switch(ui_gong_cang)
					{
						case 0:
							Jiao_zun = Jiao_zun<=-90?90:Jiao_zun-5;
							break;
						case 1:
							Su_Du = Su_Du<=10?9990:Su_Du-10;
							break;
						case 2:
							DAC_low_X10 = DAC_low_X10<=1?20:DAC_low_X10-1;
							break;
					}
					break;
			}
		
		
			break;
			
									
	}

}
void GPIO_Proc()
{
	if(!ui)
	{

	}else
	{
//		Led_Loop(ucled);
		
	}
	
	
	switch(ui)
	{
		case 0:
			if(wear_CM>=255)
				P0 = 0x00;
			else
				P0 = ~wear_CM;
			P2 = P2&0x1f|0x80;
			P2 &= 0x1f;
			break;
		case 1:
			P0 = 0x7f;
			P2 = P2&0x1f|0x80;
			P2 &= 0x1f;
			break;
		case 2:
			Led_Loop(ucled);
		if(Led_100ms>=100)
		{
			Led_100ms = 0;
			ucled[0] = !ucled[0];
		}

			break;
	}
	
	if((Can_wear-5<=wear_CM&&wear_CM<=Can_wear+5)&&T<=Can_T)
		Relay(1);
	else
		Relay(0);
		
	
}


/*************************************************/

typedef struct
{
	void (*Tick_fun)(void);
	unsigned long int lack;
	unsigned long int fuct;
}Tick_t;

Tick_t Tick_suzu[] = 
{
	{Seg_Proc,80,0},
	{Key_Proc,20,0},
	{GPIO_Proc,1,0},
	{wear_T_Proc,200,0},
	{Ji_Lu_Proc,1,0},
	{DAC_Proc,80,0}
};

void Tick_Init()
{
	Tick_num = sizeof(Tick_suzu)/sizeof(Tick_t);
}

void Tick_Run()
{
	unsigned char i;
	
	for(i = 0;i<Tick_num;i++)
	{
		Tick_Time = uwTick;
		if(Tick_Time>=Tick_suzu[i].lack + Tick_suzu[i].fuct)
		{
			Tick_suzu[i].fuct = Tick_Time;
			Tick_suzu[i].Tick_fun();
		}
	}
}


/****************************************************/
void Timer0_Isr(void) interrupt 1
{
	
	
	uwTick++;
	if(Seg_Pro++>=8)
		Seg_Pro = 0;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	
	if(wear_new)
		f6000ms++;

	if(ui==2)
		Led_100ms++;
	
	if(CMD_Old)
		CMD_Old_2000ms++;
	
//	if(Uart_Rx_Flag)
//		Uart_Time++;

}

//void Uart_Proc()
//{
//	if(Uart_Rx_Lndex==0)
//		return;
//	if(Uart_Time>10)
//	{
//		Uart_Time = 0;
//		Uart_Rx_Flag = 0;
//		//处理数据
//		memset(Uart_Buf,0,Uart_Rx_Lndex);
//		Uart_Rx_Lndex = 0;
//	}
//}

//pdata unsigned char Uart_Buf[] = {0};
//idata unsigned char Uart_Rx_Lndex;
//idata unisgned char Uart_Time;
//idata unsigned char Uart_Rx_Flag;

//void Uart1_Isr(void) interrupt 4
//{

//	if (RI)				//检测串口1接收中断
//	{
//		Uart_Rx_Flag = 1;
//		Uart_Time = 0; 
//		Uart_Buf[Uart_Rx_Lndex++] = SBUF;
//		RI = 0;			//清除串口1接收中断请求位
//	}
//	
//	if(Uart_Rx_Lndex>10)
//	{
//		Uart_Rx_Lndex = 0;
//		memset(Uart_Buf,0,10);
//	}
//}



//void Uart1_Init(void)	//9600bps@12.000MHz
//{
//	SCON = 0x50;		//8位数据,可变波特率
//	AUXR |= 0x01;		//串口1选择定时器2为波特率发生器
//	AUXR &= 0xFB;		//定时器时钟12T模式
//	T2L = 0xE6;			//设置定时初始值
//	T2H = 0xFF;			//设置定时初始值
//	AUXR |= 0x10;		//定时器2开始计时
//	ES = 1;				//使能串口1中断
//}

//extern char putchar (char ch)
//{
//	SBUF = ch;
//	while(TI==0);
//	TI = 0;
//	return ch;
//}

/************************************************/
void main()
{
	Tick_Init();
	Init();
	
	Timer0Init();
	
	while(1)
	{
		Tick_Run();
	}
}