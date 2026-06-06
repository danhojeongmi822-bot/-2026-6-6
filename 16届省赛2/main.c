#include <STC15F2K60S2.H>
#include "GPIO.h"
#include "Key.h"
#include "Seg.h"
#include "Timer.h"
#include "wear.h"
#include "iic.h"
#include "onewire.h"
//#include "string.h"




unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pro;
unsigned char Seg_Slow;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char Key_Slow;
unsigned char ucled[] = {0,0,0,0,0,0,0,0};
unsigned char wear_Slow;

unsigned char wear_num;
float T;

unsigned char ui;
unsigned char ui_can;
float V;
unsigned char time_can = 2;
unsigned char cishu_can = 3;
bit Long_time;
bit Long_cishu;
bit One_wear;
bit num_wear;
bit Liji;
unsigned int JieGuo;
unsigned int timer_cuoci;
unsigned char number;
unsigned int Over_Jvli;
bit Shan_suo;
unsigned char f100ms;
bit ceLiang_Falg;
unsigned char T_Slow;

unsigned char ui_EAC = 0;

void Key_Proc()
{
	if(Key_Slow<=10)
		return;
	Key_Slow = 0;
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	
	
	switch(Key_Dome)
	{
		case 4:
			ceLiang_Falg = 1;
			if(ui==0)
			{
				ui_EAC = 1;
				JieGuo = 0;
				One_wear = 1;
				if(num_wear)
					num_wear = 0;				
			}

			break;
		case 5:
			ceLiang_Falg = 1;
			if(ui==0)
			{
				ui_EAC = 2;
				JieGuo = 0;
				num_wear = 1;
				Liji = 1;				
			}

			break;
		case 8:
			if(!num_wear)
				ui = ++ui%3;
			break;
		case 9:
			if(ui==1)
			{
				if(Long_time)
				{
					time_can+=2;
					if(time_can>6)
					{
						Long_time = 0;
						time_can = 4;
					}
						
				}else
				{
					time_can-=2;
					if(time_can<2)
					{
						Long_time = 1;
						time_can = 4;
					}
						
				}
			}else
			if(ui==2)
			{
				if(Long_cishu)
				{
					cishu_can+=2;
					if(cishu_can>7)
					{
						Long_cishu = 0;
						cishu_can = 5;
					}
						
				}else
				{
					cishu_can-=2;
					if(cishu_can<3)
					{
						Long_cishu = 1;
						cishu_can = 5;
					}
						
				}
			}
			break;
		case 12:
			if(ui==0)
			{
				if(!num_wear)
				{
					ui_EAC = 0;
					ceLiang_Falg = 0;
					JieGuo = 0;
				}	
			}

				
			break;
	}
}
void Seg_Proc()
{
	if(Seg_Slow<=80)
		return;
	Seg_Slow = 0;
	V = 330.0f + 0.6f * T;
	if(ceLiang_Falg)
	{
		if(Over_Jvli<=20)
			DAC_wear(51);
		else
			if(Over_Jvli>=100)
				DAC_wear(255);
			else
				DAC_wear(((float)Over_Jvli*1.0f/20.0f)*51.0f);
				
	}
	else
		DAC_wear(0);
	
	switch(ui)
	{
		case 0://测距界面
			switch(ui_EAC)
			{
				case 0:
					Seg_Buf[0] = 13;
					
					break;
				case 1:
					Seg_Buf[0] = 11;
					
					break;
				case 2:
						Seg_Buf[0] = 12;
				
					break;
			}
//			if(ceLiang_Falg==0)
//			else if(One_wear)
//					else if(num_wear)
//			else
			Seg_Buf[1] = 13;
			Seg_Buf[2] = (unsigned char)T/10;
			Seg_Buf[3] = (unsigned char)T%10;
			Seg_Buf[4] = JieGuo<1000 ? 10 : JieGuo/1000;
			Seg_Buf[5] = JieGuo<100 ?  10 : JieGuo/100%10;
			Seg_Buf[6] = JieGuo<10 ?   10 : JieGuo/10%10;
			Seg_Buf[7] = JieGuo%10;
			if(!ui_EAC)
				Seg_Buf[7] = 10;


			break;
		case 1://时间参数
			
					Seg_Buf[0] = 14;
					Seg_Buf[1] = 1;
					Seg_Buf[2] = wear_num/100;
					Seg_Buf[3] = wear_num/10%10;
					Seg_Buf[4] = wear_num%10;	
					Seg_Buf[5] = 10;
					Seg_Buf[6] = time_can/10;
					Seg_Buf[7] = time_can%10;
				break;
		case 2://次数参数
			
					Seg_Buf[0] = 14;
					Seg_Buf[1] = 2;
					Seg_Buf[2] = 10;
					Seg_Buf[3] = 10;
					Seg_Buf[4] = 10;
					Seg_Buf[5] = 10;
					Seg_Buf[6] = cishu_can/10;
					Seg_Buf[7] = cishu_can%10;	
				

			break;
	}


}

void GPIO_Proc()
{
	ucled[0] = (ui==0);
	ucled[1] = ((Over_Jvli<20||Over_Jvli>100)&&ceLiang_Falg);
	
	Shan_suo = num_wear;
	
	
	
	
}
void T_Proc()
{
	if(T_Slow<=200)
		return;
	T_Slow = 0;
	
	T = DS18B20_Read();

}


void wear_Proc()
{
	if(wear_Slow<20)
		return;
	wear_Slow = 0;
//	wear_num = wear_Read(V);
//	wear_num = wear_Read(V);

//	DAC_wear(51);
	
	if(One_wear)
	{
		JieGuo = wear_Read(V);
		Over_Jvli = JieGuo;
		One_wear = 0;
		
	}
	if(num_wear)
	{
		if(Liji)
		{
			JieGuo += wear_Read(V);
			number++;
			Liji = 0;
		}
		if(timer_cuoci>=time_can*1000)
		{
			timer_cuoci = 0;
			number++;
			JieGuo += wear_Read(V);
		}
		if(number==cishu_can)
		{
			num_wear = 0;
			timer_cuoci = 0;
			number = 0;
			Over_Jvli = JieGuo;
		}
		
	}else
	{
		number = 0;
		timer_cuoci = 0;
	}
	
	
}



void Timer0_Isr(void) interrupt 1
{
	wear_Slow++;
	Seg_Slow++;
	Key_Slow++;
	T_Slow++;
	Seg_Pro = ++Seg_Pro%8;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	Led_Loop(ucled);
	
		if(num_wear)
			timer_cuoci++;
	
		
		if(Shan_suo)
		{
			if(++f100ms>100)
			{
				f100ms = 0;
				ucled[2] = !ucled[2];
			}
				
		}else
		{
			f100ms = 0;
			ucled[2] = 0;
		}
		
//	if(num_wear)
//	{
//		if(timer_cuoci==0)
//		{
//			JieGuo += wear_Read(V);
//			number++;
//		}
//		if(++timer_cuoci>time_can*1000)
//		{
//			timer_cuoci = 1;
//			JieGuo += wear_Read(V);
//			number++;
//		}
//		if(number==cishu_can)
//		{
//			num_wear = 0;
//			timer_cuoci = 0;
//		}
//		
//	}else
//	{
//		timer_cuoci = 0;
//	}
	
}
void main()
{
	
	Init();
	Timer0_Init();
	
	
	while(1)
	{
		Key_Proc();
		Seg_Proc();
		GPIO_Proc();
		wear_Proc();
		T_Proc();
	}
}