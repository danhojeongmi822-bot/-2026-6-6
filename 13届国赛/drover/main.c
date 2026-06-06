#include "main.h"

idata unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
idata unsigned char Seg_Pro;
idata unsigned char ucled[] = {0,0,0,0,0,0,0,0};
idata unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;

idata unsigned long int uwTick;
idata unsigned long int uwTick_Time;
idata unsigned char Tick_number;


pdata unsigned char ui = 0;


pdata unsigned int Pin_Lv_HZ;
float Pin_Lv_KHZ;
bit Pin_KHZ_HZ = 0;


pdata unsigned char Shi_Du;
pdata unsigned char ADC_SHUzi;
unsigned char DAC_Wiret;

bit ui_Jv_Li = 1;
unsigned int Jv_Li_CM;
float Jv_Li_M;

unsigned char ui_Can;
float Chan_PinLV = 9.0;
unsigned char Chan_SHIDU = 40;
float Chan_JV_LI = 0.6;


unsigned int f1000ms;

unsigned char jilu = 0;
unsigned char jidianqi_cishu = 0;

unsigned char relay_now;
unsigned char relay_old;
unsigned char relay_count;

unsigned char f100ms;
bit f100ms_t;


unsigned int f1000ms_long;
bit f1000ms_long_t;


idata unsigned char Pwm_per;
idata unsigned char PWM_Cot;



/****************************************************/

void EEPROM_Proc()
{
// 1) 继电器 + 计数 + EEPROM（事件触发写）
	relay_now = (Jv_Li_CM > Jv_Li_M * 100);
	if (relay_now != relay_old) {
    Rtcey(relay_now);
    relay_count++;
    EEPROM_Write(&relay_count, 0, 1);
    relay_old = relay_now;
}
		
Jv_Li_CM = Wery_Texm();
	
	
}


void ADC_Proc()
{
	ADC_SHUzi = ADC_Read(0x43);
	Shi_Du = (ADC_SHUzi/255.0*5.0)*20.0;
	
	if(Shi_Du<=Chan_SHIDU)
		DAC_Wiret = 1.0*51.0;
	else
	if(Shi_Du>1.0&&Shi_Du<80.0f)
		DAC_Wiret = ((4.0f/(80.0f-(float)Chan_SHIDU))*((float)Shi_Du-(float)Chan_SHIDU)+1.0)*51.0f;
	else
	if(Shi_Du>=80)
		DAC_Wiret = 5.0f*51.0f;
	
	
	DAC_Sand(DAC_Wiret);
	
	
//	if(Pin_Lv_KHZ>Chan_PinLV);
	
}


void Seg_Proc()
{
	
	Pin_Lv_KHZ = Pin_Lv_HZ/1000.0f;
	Jv_Li_M = (float)Jv_Li_CM/100.0f;
	switch(ui)
	{
		case 0://频率界面
			if(Pin_KHZ_HZ)//KHZ显示
			{
				Seg_Buf[0] = 16;
				Seg_Buf[1] = 10;
				Seg_Buf[2] = 10;
				Seg_Buf[3] = (unsigned char)Pin_Lv_KHZ/1000%10;
				Seg_Buf[4] = (unsigned char)Pin_Lv_KHZ/100%10;
				Seg_Buf[5] = (unsigned char)Pin_Lv_KHZ/10%10;
				Seg_Buf[6] = (unsigned char)Pin_Lv_KHZ%10+',';
				Seg_Buf[7] = (unsigned char)(Pin_Lv_KHZ*10)%10;
				
				if(Pin_Lv_KHZ<10000.0)
					Seg_Buf[3] = 10;
				if(Pin_Lv_KHZ<100.0)
					Seg_Buf[4] = 10;
				if(Pin_Lv_KHZ<10.0)
					Seg_Buf[5] = 10;

				
			}else//HZ显示
			{
				Seg_Buf[0] = 16;
				Seg_Buf[1] = 10;
				Seg_Buf[2] = Pin_Lv_HZ/100000%10;
				Seg_Buf[3] = Pin_Lv_HZ/10000%10;
				Seg_Buf[4] = Pin_Lv_HZ/1000%10;
				Seg_Buf[5] = Pin_Lv_HZ/100%10;
				Seg_Buf[6] = Pin_Lv_HZ/10%10;
				Seg_Buf[7] = Pin_Lv_HZ%10;	
				
				if(Pin_Lv_HZ<10)
					Seg_Buf[6] = 10;
				if(Pin_Lv_HZ<100)
					Seg_Buf[5] = 10;
				if(Pin_Lv_HZ<1000)
					Seg_Buf[4] = 10;
				if(Pin_Lv_HZ<10000)
					Seg_Buf[3] = 10;
				if(Pin_Lv_HZ<100000)
					Seg_Buf[2] = 10;
			}

			break;
		case 1://湿度界面
			Seg_Buf[0] = 18;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = Shi_Du/10;
			Seg_Buf[7] = Shi_Du%10;
		
		if(Shi_Du<10)
			Seg_Buf[6] =10;
			break;
		case 2://测距界面
			if(ui_Jv_Li)//CM
			{
				Seg_Buf[0] = 11;
				Seg_Buf[1] = 10;
				Seg_Buf[2] = 10;
				Seg_Buf[3] = 10;
				Seg_Buf[4] = 10;
				Seg_Buf[5] = Jv_Li_CM/100%10;
				Seg_Buf[6] = Jv_Li_CM/10%10;
				Seg_Buf[7] = Jv_Li_CM%10;
				
				if(Jv_Li_CM<100)
					Seg_Buf[5] = 10;
				if(Jv_Li_CM<10)
					Seg_Buf[6] = 10;
			}else//M
			{
				Seg_Buf[0] = 11;
				Seg_Buf[1] = 10;
				Seg_Buf[2] = 10;
				Seg_Buf[3] = 10;
				Seg_Buf[4] = 10;
				Seg_Buf[5] = (unsigned char)Jv_Li_M%10+',';
				Seg_Buf[6] = (unsigned char)(Jv_Li_M*10)%10;
				Seg_Buf[7] = (unsigned char)(Jv_Li_M*100)%10;
				

			}

			break;
		case 3://参数界面
				switch(ui_Can)
				{
					case 0://频率参数
						Seg_Buf[0] = 17;
						Seg_Buf[1] = 1;
						Seg_Buf[2] = 10;
						Seg_Buf[3] = 10;
						Seg_Buf[4] = 10;
						Seg_Buf[5] = (unsigned char)Chan_PinLV/10%10;
						Seg_Buf[6] = (unsigned char)Chan_PinLV%10+',';
						Seg_Buf[7] = (unsigned char)(Chan_PinLV*10)%10;
					
					
						break;
					case 1://湿度参数
						Seg_Buf[0] = 17;
						Seg_Buf[1] = 2;
						Seg_Buf[2] = 10;
						Seg_Buf[3] = 10;
						Seg_Buf[4] = 10;
						Seg_Buf[5] = 10;
						Seg_Buf[6] = Chan_SHIDU/10;
						Seg_Buf[7] = Chan_SHIDU%10;
						break;
					case 2://距离参数
						Seg_Buf[0] = 17;
						Seg_Buf[1] = 3;
						Seg_Buf[2] = 10;
						Seg_Buf[3] = 10;
						Seg_Buf[4] = 10;
						Seg_Buf[5] = 10;
						Seg_Buf[6] = (unsigned char)Chan_JV_LI%10+',';
						Seg_Buf[7] = (unsigned char)(Chan_JV_LI*10)%10;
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
	

	if(Key_Dome==4)
	{
		ui++;
		if(ui>3)
			ui = 0;
	}
	if(Key_Dome==5&&ui==3)
	{
		ui_Can++;
		if(ui_Can>2) ui_Can = 0;
	}
		
	if(ui==3)
	{
		if(Key_Dome==6&&ui_Can==0)
			Chan_PinLV = (Chan_PinLV>=12.0)? 1.0 : Chan_PinLV+0.5f;
		if(Key_Dome==6&&ui_Can==1)
			Chan_SHIDU = (Chan_SHIDU>=60)? 10 : Chan_SHIDU+10;
		if(Key_Dome==6&&ui_Can==2)
			Chan_JV_LI = (Chan_JV_LI>=1.2)? 0.1 : Chan_JV_LI+0.1;
			
		if(Key_Dome==7&&ui_Can==0)
			Chan_PinLV = (Chan_PinLV<=1.0)? 12.0 : Chan_PinLV-0.5f;
		if(Key_Dome==7&&ui_Can==1)
			Chan_SHIDU = (Chan_SHIDU<=10)? 60 : Chan_SHIDU-10;
		if(Key_Dome==7&&ui_Can==2)
			Chan_JV_LI = (Chan_JV_LI<=0.1)? 1.2 : Chan_JV_LI-0.1;
	}
	
	if(ui==2&&Key_Dome==6)
		ui_Jv_Li = !ui_Jv_Li;
	if(ui==0&&Key_Dome==7)
		Pin_KHZ_HZ = !Pin_KHZ_HZ;
	
	
	if(Key_Dome==7&&ui==1)
	{
		f1000ms_long_t = 1;
	}
	
	if(Key_Up==7)
	{
		f1000ms_long_t = 0;
		if(f1000ms_long>=1000)
		{
			f1000ms_long = 0;
			relay_count = 0;
		}		
	}

	
	
}

void GPIO_Proc()
{
	Led_Loop(ucled);
	
	if(Jv_Li_CM>Chan_JV_LI)
	jilu = Rtcey(1);
	else
		Rtcey(0);
	

	
	if(ui==0)
	{
		ucled[0] = 1;
	}else
	if(ui==3 && ui_Can==0 && f100ms_t)
	{
		ucled[0] = 1;
	}else ucled[0] = 0;
	
	if(ui==1)
	{
		ucled[1] = 1;
	}else
	if(ui==3 && ui_Can==1 && f100ms_t)
	{
		ucled[1] = 1;
	}else ucled[1] = 0;
	
	

	
	if(ui==2)
	{
		ucled[2] = 1;
	}else
	if(ui==3 && ui_Can==2 && f100ms_t)
	{
		ucled[2] = 1;
	}else ucled[2] = 0;
	
	
	
	if(Pin_Lv_KHZ>Chan_PinLV)
		ucled[3] = 1;
	else
		ucled[3] = 0;
	
	if(Shi_Du>Chan_SHIDU)
		ucled[4] = 1;
	else
		ucled[4] = 0;
	
	if(Jv_Li_M>Chan_JV_LI)
		ucled[5] = 1;
	else
		ucled[5] = 0;
	
}

typedef struct 
{
	void (*Tick_Fun)(void);
	unsigned long int lack;
	unsigned long int fuat;
} Tick_t;

Tick_t Tick_Szhuashit[] = 
{
	{Seg_Proc,80,0},
	{Key_Proc,20,0},
	{GPIO_Proc,1,0},
	{ADC_Proc,80,0},
	{EEPROM_Proc,200,0}
};

void Tick_Init()
{
	Tick_number = sizeof(Tick_Szhuashit)/sizeof(Tick_t);
}

void Tick_Run()
{
	unsigned char i;
	
	for(i = 0;i<Tick_number;i++)
	{
		uwTick_Time = uwTick;
		if(Tick_Szhuashit[i].lack+Tick_Szhuashit[i].fuat<=uwTick_Time)
		{
			Tick_Szhuashit[i].fuat = uwTick_Time;
			Tick_Szhuashit[i].Tick_Fun();
		}
	}
}




void Timer1_Isr(void) interrupt 3
{
	
	uwTick++;
	
	if(++Seg_Pro>=8)
		Seg_Pro = 0;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
	
	if(f1000ms++>=1000)
	{
		Pin_Lv_HZ = TH0<<8|TL0;
		TH0 = TL0 = 0;
		f1000ms = 0;
		
		if(Pin_Lv_HZ>(unsigned int)(Chan_PinLV*1000.0f))
			PWM_Cot = 8;
		else
			PWM_Cot = 2;
		
		
	}

	if(ui==3 && (ui_Can==0||ui_Can==1||ui_Can==2))
	{
		if(++f100ms>=100)
		{
			f100ms = 0;
			f100ms_t = !f100ms_t;
		}		
	}
	
	if(f1000ms_long_t)
		f1000ms_long++;
	if(f1000ms_long>=1000)
		f1000ms_long = 1001;

}



void Timer2_Isr(void) interrupt 12
{
	Pwm_per = (++Pwm_per)%10;
	moter(Pwm_per<PWM_Cot);
}


//3.3h
void main()
{
	Tick_Init();
	Init();
	Timer0_Init();
	Timer1_Init();
	Timer2_Init();
	
	while(1)
	{
		Tick_Run();

	}
}