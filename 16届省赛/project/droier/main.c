#include "main.h"

unsigned char Seg_Buf[] = {10,1,10,10,10,10,10,10};
unsigned char Seg_Pro;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char ucled[] = {0,0,0,0,0,0,0,0};
/***********************************/
unsigned char ui;

unsigned char Can_T = 30;
unsigned char Can_CM = 30;
bit ui_Can;
float T;

unsigned int wear_CM_Read;

/***************************/
unsigned char Key_Slow;
unsigned char Seg_Slow;
unsigned char f200ms_Slow;
unsigned int f1000ms_slow;
/***************************************************************/

unsigned char f100ms;
bit f100ms_t;


//光照检测
float ADC_Guang;
unsigned char N_nomber;
//接近判定
bit Jing = 0;//1 触发
//移动检测
int Chazhi; 
unsigned int temp_Old;
unsigned char L_Number;
unsigned char L_Number_Old;
bit Suo = 0;
unsigned int f3000ms;


unsigned char Relay_Number;
bit Relay_Bit;
bit Can_Bit_Suo;

//双按键按下2s
bit f2000ms_t;
unsigned int f2000ms;
//********************************
void Mode_Proc()
{
	if(ADC_Guang>=3.0)
		N_nomber = 1;
	else
		if((ADC_Guang<3.0)&&(ADC_Guang>=2.0))
			N_nomber = 2;
	else
		if((ADC_Guang<2.0)&&(ADC_Guang>=0.5))
			N_nomber = 3;
	else
		if(ADC_Guang<0.5)
			N_nomber = 4;
	
/**********************************/
//接近判定
	if(wear_CM_Read<Can_CM)//触发接近判定
		Jing = 1;
	else
		Jing = 0;

	
//距离判定部分
	if(Suo)
	{
		f1000ms_slow = 0;
		if(f3000ms>=3000)
		{
			f3000ms = 0;
			Suo = 0;
		}
			
		
	}
//继电器
		
	
}

void Mode_new_Proc()
{
	unsigned int temp;

		

	if(f1000ms_slow<1000)
		return;
	f1000ms_slow = 0;
//距离差值判定运动状态
	temp = wear_CM_Read;
	Chazhi = temp - temp_Old;
	if(Chazhi<0)
		Chazhi = 0-Chazhi;
	if(Chazhi < 5)
		L_Number = 1;
	if(Chazhi >= 5 && Chazhi < 10)
		L_Number = 2;
	if(Chazhi >= 10)
		L_Number = 3;
	temp_Old = temp;
	
	if(L_Number_Old!=L_Number)
		Suo = 1;
	L_Number_Old = L_Number;
	

}


void Led_Proc()
{
	ucled[4] = 10;
	ucled[5] = 10;
	ucled[6] = 10;
	if(ui==2)
		Can_Bit_Suo = 1;
	else
		Can_Bit_Suo = 0;
	
	if(Can_Bit_Suo)
		return;
	
	if(L_Number==1)
		ucled[7] = 0;
	if(L_Number==2)
		ucled[7] = 1;
	if(L_Number==3)
	{
		if(f100ms_t)
			ucled[7] = 1;
		else
			ucled[7] = 0;
	}
	if(Jing)
	{
		switch(N_nomber)
		{
			case 1:
				ucled[0] = 1;
				ucled[1] = 0;
				ucled[2] = 0;
				ucled[3] = 0;
				break;
			case 2:
				ucled[0] = 1;
				ucled[1] = 1;
				ucled[2] = 0;
				ucled[3] = 0;
				break;
			case 3:
				ucled[0] = 1;
				ucled[1] = 1;
				ucled[2] = 1;
				ucled[3] = 0;
				break;
			case 4:
				ucled[0] = 1;
				ucled[1] = 1;
				ucled[2] = 1;
				ucled[3] = 1;
				break;
			
		}		
	}else
	{
				ucled[0] = 0;
				ucled[1] = 0;
				ucled[2] = 0;
				ucled[3] = 0;
	}

	if(Jing&&Can_T<T)
		Realy(1);
	else
		Realy(0);

	if(!Jing||Can_T>=T)
	{
		Relay_Bit = 0;
	}	
	
	if(Jing&&Can_T<T&&!Relay_Bit)
	{
		Relay_Bit = 1;
		Relay_Number++;
	}

	
}

void Seg_Prco()
{
	if(Seg_Slow<80)
		return;
	Seg_Slow = 0;
/*****************************/	
	switch(ui)
	{
		case 0://环境状态界面
			Seg_Buf[0] = 11;//C
			Seg_Buf[1] = (unsigned char)T/10;
			Seg_Buf[2] = (unsigned char)T%10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 14;//N
			Seg_Buf[7] = N_nomber;			
		
			break;
		case 1://运动检测界面
			Seg_Buf[0] = 12;//L
			Seg_Buf[1] = L_Number;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = wear_CM_Read/100;
			Seg_Buf[6] = wear_CM_Read/10%10;
			Seg_Buf[7] = wear_CM_Read%10;	
		
			break;
		case 2://参数设置界面
			if(ui_Can)// 1：温度参数设置界面
			{
				Seg_Buf[0] = 13;//PC
				Seg_Buf[1] = 11;
				Seg_Buf[2] = 10;
				Seg_Buf[3] = 10;
				Seg_Buf[4] = 10;
				Seg_Buf[5] = 10;
				Seg_Buf[6] = Can_T/10;
				Seg_Buf[7] = Can_T%10;				
			}else //0：距离参数设置界面
			{
				Seg_Buf[0] = 13;//PL
				Seg_Buf[1] = 12;
				Seg_Buf[2] = 10;
				Seg_Buf[3] = 10;
				Seg_Buf[4] = 10;
				Seg_Buf[5] = 10;
				Seg_Buf[6] = Can_CM/10;
				Seg_Buf[7] = Can_CM%10;
			}
	
			break;
		case 3://统计数据界面
			Seg_Buf[0] = 14;//NC
			Seg_Buf[1] = 11;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = Relay_Number/1000%10;
			Seg_Buf[5] = Relay_Number/100%10;
			Seg_Buf[6] = Relay_Number/10%10;
			Seg_Buf[7] = Relay_Number%10;

			
		if(Relay_Number<1000)
			Seg_Buf[4] = 10;
		if(Relay_Number<100)
			Seg_Buf[5] = 10;
		if(Relay_Number<10)
			Seg_Buf[6] = 10;
			break;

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
/********************************/
	
	switch(Key_Dome)
	{
		case 4:
			if(++ui>3)
				ui = 0;
			ui_Can = 1;
			break;
		case 5:
			if(ui==2)
				ui_Can = !ui_Can;
			break;
		case 8:
			if(ui==2&&ui_Can)
				Can_T = Can_T>=80?20:Can_T+1;
			if(ui==2&&!ui_Can)
				Can_CM = Can_CM>=80?20:Can_CM+5;
			break;
		case 9:
			if(ui==2&&ui_Can)
				Can_T = Can_T<=20?80:Can_T-1;
			if(ui==2&&!ui_Can)
				Can_CM = Can_CM<=20?80:Can_CM-5;
			break;
	}
	if(ui==3)
	{
		static bit f2000ms_t_prev = 0;
		
		if(Key_Old==89)
		{
			f2000ms_t = 1;
		}
		else
		{
			if(f2000ms_t_prev == 1) // 之前是按下状态，现在释放了
			{
				f2000ms_t = 0;
				f2000ms = 0;
			}
			else
			{
				f2000ms_t = 0;
			}
		}
		f2000ms_t_prev = f2000ms_t;
		
		
		if(f2000ms_t)
		{
			if(f2000ms>=2000)
			{
				f2000ms_t = 0;
				f2000ms_t_prev = 0;
				f2000ms = 0;
				Relay_Number = 0;
			}
		}
	}
	
}
void f200ms_Proc()
{
	if(f200ms_Slow<200)
		return;
	f200ms_Slow = 0;
/************************************/
	T = DS18B20_Read();
	wear_CM_Read = wear_Read();
	ADC_Guang = (float)ADC_Read(0x41)/255.0f*5.0f;
}

void Timer_1_isp(void) interrupt 3
{
	Key_Slow++;
	Seg_Slow++;
	f200ms_Slow++;
	f1000ms_slow++;
	
	if(++Seg_Pro>=8)
		Seg_Pro = 0;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	Led_Loop(ucled);
	
	
	if(Suo)
		f3000ms++;
	
	if(L_Number==3)
		f100ms++;
	if(f100ms>=100)
	{
		f100ms_t = !f100ms_t;
		f100ms = 0;
	}
	if(f2000ms_t)
		f2000ms++;
	if(f2000ms>2000)
		f2000ms = 2001;
/***********************************************/
	
}
void Delay750ms()		//@12.000MHz
{
	unsigned char i, j, k;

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
	T = DS18B20_Read();
	Delay750ms();
	Init();
	Timer1Init();
	while(1)
	{
		Seg_Prco();
		Key_Proc();
		Mode_Proc();
		f200ms_Proc();
		Mode_new_Proc();
		Led_Proc();
	}
}