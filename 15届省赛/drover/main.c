#include "main.h"
/**************************************************/
idata unsigned long int uwTick;
idata unsigned char Tick_num;
idata unsigned long int Tick_Time_Old;

idata unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
idata unsigned char Seg_Pro;
idata unsigned char ucled[] = {0,0,0,0,0,0,0,0};
idata unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;

idata unsigned int f1000ms;
idata unsigned int Pin_Lv = 0;
pdata int Pin_Lv_nuw = 0;
pdata unsigned int Pin_Lv_chao =  2000;
pdata int Pin_Lv_jiao = 0;

idata unsigned char ucrtc[] = {0x13,0x03,0x05};


idata unsigned char ui;//0 频率界面 1 参数界面 
bit ui_chan = 1;
bit ui_hui_xian;


unsigned char uctrc_MAX[3];
unsigned int Pin_Lv_MAX;

unsigned char DA_Num;

unsigned char f200ms;
bit f200ms_t;
unsigned char f200ms_tow;
bit f200ms_tow_t;


/*******************************************/

void DAC_Read()
{
	if(Pin_Lv_nuw<0)
		DA_Num = 0;
	else
	if(Pin_Lv_nuw<=500)
		DA_Num = 1.0f*51.f;
	else
	if(Pin_Lv_nuw>=Pin_Lv_chao)
		DA_Num = 5.0f*51.0f;
	else
	if(Pin_Lv_nuw>500 && Pin_Lv_nuw<Pin_Lv_chao)
		DA_Num = ((4.0/(float)(Pin_Lv_chao-500))*((float)(Pin_Lv_nuw-500))+1.0f)*51.0f;
	
	DAC_Sand(DA_Num);
}

void Mode_Proc()
{
	if(Pin_Lv_nuw > Pin_Lv_MAX && Pin_Lv_nuw>0)
	{
		Pin_Lv_MAX = Pin_Lv_nuw;
		DS1302_Read(uctrc_MAX);
	}
	
}



void DS1302_Proc()
{
	DS1302_Read(ucrtc);
}

void Seg_Proc()
{
	Pin_Lv_nuw = Pin_Lv + Pin_Lv_jiao;
	
	switch(ui)
	{
		case 0://频率界面
			Seg_Buf[0] = 11;//F
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = Pin_Lv_nuw/10000%10;
			Seg_Buf[4] = Pin_Lv_nuw/1000%10;
			Seg_Buf[5] = Pin_Lv_nuw/100%10;
			Seg_Buf[6] = Pin_Lv_nuw/10%10;
			Seg_Buf[7] = Pin_Lv_nuw%10;

		if(Pin_Lv_nuw<0)
		{
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 16;
			Seg_Buf[7] = 16;
		}
		ui_chan=1;
			break;
		case 1://参数界面
			
			if(ui_chan)//超限参数
			{
				Seg_Buf[0] = 12;//P
				Seg_Buf[1] = 1;
				Seg_Buf[2] = 10;
				Seg_Buf[3] = 10;
				Seg_Buf[4] = Pin_Lv_chao/1000%10;
				Seg_Buf[5] = Pin_Lv_chao/100%10;
				Seg_Buf[6] = Pin_Lv_chao/10%10;
				Seg_Buf[7] = Pin_Lv_chao%10;	
				
				

				
				
				
			}else//校准参数
			{
				Seg_Buf[0] = 12;
				Seg_Buf[1] = 2;
				Seg_Buf[2] = 10;
				Seg_Buf[3] = 10;

				
				if(Pin_Lv_jiao<0)
				{
					Seg_Buf[4] = 13;	
					Seg_Buf[5] = (0-Pin_Lv_jiao)/100%10;
					Seg_Buf[6] = (0-Pin_Lv_jiao)/10%10;
					Seg_Buf[7] = (0-Pin_Lv_jiao)%10;
				}else
				{
					Seg_Buf[4] = 10;
					Seg_Buf[5] = Pin_Lv_jiao/100%10;
					Seg_Buf[6] = Pin_Lv_jiao/10%10;
					Seg_Buf[7] = Pin_Lv_jiao%10;
				}
				if(Pin_Lv_jiao==0)
				{
					Seg_Buf[4] = 10;
					Seg_Buf[5] = 10;
					Seg_Buf[6] = 10;
					Seg_Buf[7] = 0;
				}
				


			}
				

		
			break;
		case 2://时间界面
			
			Seg_Buf[0] = ucrtc[0]/16;
			Seg_Buf[1] = ucrtc[0]%16;
			Seg_Buf[2] = 13;
			Seg_Buf[3] = ucrtc[1]/16;
			Seg_Buf[4] = ucrtc[1]%16;
			Seg_Buf[5] = 13;
			Seg_Buf[6] = ucrtc[2]/16;
			Seg_Buf[7] = ucrtc[2]%16;
		
		
		ui_hui_xian = 1;
			break;
		case 3://回显界面
			
		if(ui_hui_xian)//频率回显
		{
			Seg_Buf[0] = 14;
			Seg_Buf[1] = 11;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = Pin_Lv_MAX/10000%10;
			Seg_Buf[4] = Pin_Lv_MAX/1000%10;
			Seg_Buf[5] = Pin_Lv_MAX/100%10;
			Seg_Buf[6] = Pin_Lv_MAX/10%10;
			Seg_Buf[7] = Pin_Lv_MAX%10;
		}else//时间回显
		{
			Seg_Buf[0] = 14;
			Seg_Buf[1] = 15;
			Seg_Buf[2] = uctrc_MAX[0]/16;
			Seg_Buf[3] = uctrc_MAX[0]%16;
			Seg_Buf[4] = uctrc_MAX[1]/16;
			Seg_Buf[5] = uctrc_MAX[1]%16;
			Seg_Buf[6] = uctrc_MAX[2]/16;
			Seg_Buf[7] = uctrc_MAX[2]%16;
		}
		

			break;
	}
	
}
void Key_Proc()
{
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old =Key_Val;
	
	if(Key_Dome==4)
	{
		ui++;
		if(ui>3) ui = 0;
	}
	
	if(ui==1&&Key_Dome==5)
		ui_chan = !ui_chan;
	
	if(ui==1 && ui_chan && Key_Dome==8)
		Pin_Lv_chao = (Pin_Lv_chao==9000)? 1000 : Pin_Lv_chao+1000;
	if(ui==1 && ui_chan && Key_Dome==9)
		Pin_Lv_chao = (Pin_Lv_chao==1000)? 9000 : Pin_Lv_chao-1000;
	
	if(ui==1 && !ui_chan && Key_Dome==8)
		Pin_Lv_jiao = (Pin_Lv_jiao==900)? -900 : Pin_Lv_jiao+100;
	if(ui==1 && !ui_chan && Key_Dome==9)
		Pin_Lv_jiao = (Pin_Lv_jiao==-900)? 900 : Pin_Lv_jiao-100;
	
	if(ui==3&&Key_Dome==5)
		ui_hui_xian = !ui_hui_xian;
}
void GPIO_Proc()
{
	Led_Loop(ucled);
	
	
	if(f200ms_t&&ui==0)
		ucled[0] = 1;
	else
		ucled[0] = 0;
	
	if(Pin_Lv_nuw>Pin_Lv_chao&&f200ms_tow_t)
		ucled[1] = 1;
	else
		ucled[1] = 0;

}

/*******************************************/
typedef struct
{
	void (*Tick_Fun) (void);
	unsigned long int lack;
	unsigned long int fuct;
}Tick_t;

Tick_t Tick_debou[] = 
{
	{Seg_Proc,20,0},	
	{Key_Proc,20,0},
	{GPIO_Proc,10,0},
	{DS1302_Proc,300,0},
	{Mode_Proc,1,0},
	{DAC_Read,30,0}
	
};
void Tick_Init()
{
	Tick_num = sizeof(Tick_debou)/sizeof(Tick_t);
}

void Tick_Run()
{
	unsigned char i;
	
	for(i = 0;i<Tick_num;i++)
	{
		Tick_Time_Old = uwTick;
		if(Tick_debou[i].lack+Tick_debou[i].fuct<=Tick_Time_Old)
		{
			Tick_debou[i].fuct = Tick_Time_Old;
			Tick_debou[i].Tick_Fun();
		}
	}
}


/*******************************************/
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
		f1000ms = 0;
		Pin_Lv =  TH0<<8|TL0;
		TL0 = TH0 =0;
	}
	
	
	if(ui==0)
	{
		if(++f200ms>=200)
		{
			f200ms = 0;
			f200ms_t = !f200ms_t;
		}
	}

	if(Pin_Lv_nuw>Pin_Lv_chao)
	{
		if(++f200ms_tow>200)
		{
			f200ms_tow_t = !f200ms_tow_t;
		}
	}
	
}
/*****************************************/
void main()
{
	Tick_Init();
	DS1302_Wirt(ucrtc);
	Init();
	Timer0_Init();
	Timer1_Init();
	while(1)
	{
		Tick_Run();
		
		

				
	}
}