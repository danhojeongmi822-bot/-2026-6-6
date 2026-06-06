#include "main.h"

idata unsigned char ucled[] = {0,0,0,0,0,0,0,0};
idata unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
idata unsigned char Seg_Pro;
idata unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
idata unsigned long int uwTick;
idata unsigned long int Tick_Time;
idata unsigned char Tick_Num;

idata float T;



pdata unsigned char ui = 0;

pdata unsigned char DAC_Wire = 100;
pdata char jiao_new = 0;
pdata char jiao_T = 0;
bit Relay_on = 0;//0 解锁  1锁定
bit DAC_Over = 0;//0 温度控制 1 手动控制
pdata float T_new;


bit Long_1500_t;
idata unsigned int f1500ms;
bit Ock = 0;//温度报警 1 报警
idata unsigned char Ock_long = 0;
pdata unsigned char Ock_low = 0;
pdata float T_Old;
pdata unsigned char f200ms;
bit f200ms_t;
pdata unsigned int f3000ms;
bit f3000ms_t;
pdata unsigned int f2000ms_L;
pdata unsigned int f2000ms_R;
bit f2000ms_L_t;
bit f2000ms_R_t;


bit Long_T_Flag;
bit Low_T_Flag;
bit SOS_Flag;
bit Long_T_Flag_led;
bit Low_T_Flag_led;
bit SOS_Flag_led;
bit SOS_Long = 0;
bit SOS_Low = 0;
bit SOS_3000ms_t;
/**********************************************************/
void Key_Proc()
{
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;
	
	
	switch(Key_Dome)
	{
		case 12:
		ui = ++ui%3;
		if(ui==0)
			jiao_new = jiao_T;
			break;
		case 16://加
			switch(ui)
			{
				case 0:
					if(!Relay_on)
						Relay(1);
					break;
				case 1:
					DAC_Wire = DAC_Wire>=255?0:DAC_Wire+5;
					break;
				case 2:
					jiao_T = jiao_T>=9?-9:jiao_T+1;
					break;
			}
			break;
		case 17://减
			switch(ui)
			{
				case 0:
					if(!Relay_on)
						Relay(0);
					break;
				case 1:
					DAC_Wire = DAC_Wire<=0?255:DAC_Wire-5;
					break;
				case 2:
					jiao_T = jiao_T<=-9?9:jiao_T-1;
					break;
			}
			break;
	}
	
	if(Key_Dome==13)
		Long_1500_t = 1;
	if(Key_Up==13)
	{
		Long_1500_t = 0;
		if(f1500ms>=1500)
			Relay_on = !Relay_on;
		else
			DAC_Over = !DAC_Over;
			
	}
		
}

void Seg_Proc()
{
	switch(ui)
	{
		case 0:	//温度界面
		Seg_Buf[0] = 13;
		Seg_Buf[1] = 10;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		Seg_Buf[5] = 10;
		Seg_Buf[6] = (unsigned char)T_new/10;
		Seg_Buf[7] = (unsigned char)T_new%10;
			break;
		case 1://DAC输出界面
		Seg_Buf[0] = 11;
		Seg_Buf[1] = 10;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		Seg_Buf[5] = DAC_Wire/100;
		Seg_Buf[6] = DAC_Wire/10%10;
		Seg_Buf[7] = DAC_Wire%10;
			break;
		case 2://校准值界面
		Seg_Buf[0] = 17;
		Seg_Buf[1] = 10;
		Seg_Buf[2] = 10;
		Seg_Buf[3] = 10;
		Seg_Buf[4] = 10;
		Seg_Buf[5] = 10;
		Seg_Buf[6] = jiao_T<0?18:10;
		
		if(jiao_T>=0)
			Seg_Buf[7] = jiao_T;
		else
			Seg_Buf[7] = -jiao_T;

		
		
			break;
	}
}

void GPIO_Proc()
{
	Led_Loop(ucled);
	
	if(!DAC_Over)
		ucled[0] = 1;
	else
		ucled[0] = 0;
	
	if(!Relay_on)
		ucled[7]=1;
	else
		ucled[7]=0;
	
	ucled[1] = Long_T_Flag;
	ucled[2] = Low_T_Flag;
	ucled[3] = SOS_Flag_led;

}

void T_Proc()
{
	T = DS18B20_Read();
	T_new = T+jiao_T;
	
	
	if(T_new<T_Old)
	{
		Long_T_Flag = 0;
		Low_T_Flag = 1;

		if(T_Old-T_new>1)
		{
			if(SOS_Low==0)
			{
				SOS_Low = 1;
			}else
			{
				SOS_Flag = 1;
				f200ms = 0;
				f3000ms = 0;
			}
		}else
		{
			SOS_Low = 0;
		}
	}
	else
	if(T_new>T_Old)
	{
		Long_T_Flag = 1;
		Low_T_Flag = 0;

		if(T_new-T_Old>1)
		{
			if(SOS_Long==0)
			{
				SOS_Long = 1;
			}else
			{
				SOS_Flag = 1;
				f200ms = 0;
				f3000ms = 0;
			}
		}else
		{
			SOS_Long = 0;
		}
	}
	
	
	if(SOS_Long==1)
	{
		if(T_new>T_Old)
		{
			Long_T_Flag = 1;
			
		}
		if(T_new-T_Old>1)
		{
			SOS_Flag = 1;
		}
	}else 
	if(SOS_Long==0)
	{
		if(T_new>T_Old)
		{
			Long_T_Flag = 1;
		}
		if(T_new-T_Old>1)
		{
			SOS_Long = 1;
		}
	}
		
	if(SOS_Low==1)
	{
		if(T_new<T_Old)
		{
			Low_T_Flag = 1;
			SOS_Flag = 1;
		}		
	}else 
	if(SOS_Low==0)
	{
		if(T_new<T_Old)
		{
			Low_T_Flag = 1;
			SOS_Low = 1;
		}
	}

	if(SOS_Flag)
	{
		if(f3000ms<=3000)
		{
			if(f200ms>=200)
			{
				SOS_Flag_led = !SOS_Flag_led;
				f200ms = 0;
			}
		}else
		{
			SOS_Flag = 0;
			f3000ms = 0;
			f200ms = 0;
		}
	}

	
	
	if(Long_T_Flag)
	{
		if(f2000ms_L<=2000)
		{
			Long_T_Flag_led = 1;
		}else
		{
			Long_T_Flag_led = 0;
			f2000ms_L = 0;
			Long_T_Flag = 0;
		}
	}
	
	
	if(Low_T_Flag)
	{
		if(f2000ms_L<=2000)
		{
			Low_T_Flag_led = 1;
		}else
		{
			Low_T_Flag_led = 0;
			f2000ms_R = 0;
			Low_T_Flag = 0;
		}
	}
	
	
	
	
	
	
	T_Old = T_new;
}
void DAC_Proc()
{
	if(DAC_Over)
	{
		DAC_Sand(DAC_Wire);
	}else
	{
		if(T_new<=10)
			DAC_Sand(2*51);
		else if(T>=40)
			DAC_Sand(5*51);
		else
DAC_Sand(((float)T_new/10.0f+1.0f)*51.0f);//			y-2/5-2 = x-10/40-10;
//			y-2 = x-10/10
//			y = x-10/10+2

	}
	
}

/**********************************************************/
typedef struct
{
	void (*Tick_fun)(void);
	unsigned long int lack;
	unsigned long int fuct;
} Tick_t;

Tick_t Tick_struct[] = 
{
	{Key_Proc,20,0},
	{Seg_Proc,80,0},
	{GPIO_Proc,1,0},
	{T_Proc,300,0},
	{DAC_Proc,100,0}
};

void Tick_Init()
{
	Tick_Num = sizeof(Tick_struct)/sizeof(Tick_t);
}

void Tick_Run()
{
	unsigned char i;
	
	for(i = 0;i<Tick_Num;i++)
	{
		Tick_Time = uwTick;
		if(Tick_Time>=Tick_struct[i].lack + Tick_struct[i].fuct)
		{
			Tick_struct[i].fuct = Tick_Time;
			Tick_struct[i].Tick_fun();
		}
	}
}

/********************************************************/
void Timer1_isp(void) interrupt 3
{
	uwTick++;
	
	Seg_Pro = ++Seg_Pro%8;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	
	
	if(Long_1500_t)
		f1500ms++;
	if(f1500ms>1500)
		f1500ms = 1501;
	
	
	
	if(Long_T_Flag)
	{
		if(f2000ms_L++>=2000)
		{
			f2000ms_L = 0;
			Long_T_Flag = 0;
		}
	}else
	Long_T_Flag = 0;
		
	if(Low_T_Flag)
	{
		if(f2000ms_R++>=2000)
		{
			f2000ms_R = 0;
			Low_T_Flag = 0;
		}
	}else
		Low_T_Flag = 0;
	


	if(SOS_Flag)
	{
		if(++f200ms>=200)
		{
			f200ms = 0;
			SOS_Flag_led = !SOS_Flag_led;
		}
		if(++f3000ms>=3000)
		{
			f3000ms = 0;
			SOS_Flag = 0;
		}
	}
	else
	{
		SOS_Flag_led = 0;
		f200ms = 0;
		f3000ms = 0;
	}
		

}



void main()
{
	Init();
	Tick_Init();
	Timer1Init();
	while(1)
	{
		Tick_Run();
		
	}
}