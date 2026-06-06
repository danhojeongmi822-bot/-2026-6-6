#include "main.h"


typedef struct
{
	unsigned char a;
	unsigned char b;
	unsigned char c;
} SOS_t;

unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_por;
unsigned char Seg_Slow;
unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
unsigned char Key_Slow;
unsigned char ucled[] = {0,0,0,0,0,0,0,0};
unsigned char ADC;
unsigned char ucrtc[] = {0x23,0x59,0x59};
unsigned char rtc_Slow;

unsigned char ui = 0;
unsigned int ADC_Guang_5X100;
unsigned int ADC_Hua_5X100;

unsigned char Intut_Cufa = 1;//1~3
bit SOS_Flag = 0;//是否触发
bit f3S_Flag = 0;
unsigned int f3000ms;
unsigned char ui_Old;

unsigned char ucRtc_cufa[3];
unsigned char SOS_Rtc[3] = {0,0,0};
int SOS_lin = 0;
SOS_t SOS_Rtc_num[3];


void RTC_Proc()
{
	if(rtc_Slow<200)
		return;
	rtc_Slow = 0;
	
	DS1302_Read(ucrtc);
	ADC_Guang_5X100 = ((float)ADC_Read(0x43)/51.0f)*100;
	ADC_Hua_5X100   = ((float)ADC_Read(0x41)/51.0f)*100;
	
}

void Mode_Proc()
{
	
	bit Over = 0;
	if(ADC_Guang_5X100<ADC_Hua_5X100 && !f3S_Flag)
	{
		SOS_Flag = 1;
		ui_Old = ui;
		Over = 1;
//		Intut_Cufa = 1;
	}
		
		
	if(SOS_Flag)
		f3S_Flag = 1;
	if(f3S_Flag)
	{
		ui = 3;
		if(f3000ms>=3000)
		{
			f3000ms = 0;
			f3S_Flag = 0;
			SOS_Flag = 0;
			ui = ui_Old;
			
		}
		if(Over)
		{
			DS1302_Read(ucRtc_cufa);
			SOS_Rtc[0] = ucRtc_cufa[0];
			SOS_Rtc[1] = ucRtc_cufa[1];
			SOS_Rtc[2] = ucRtc_cufa[2];

//			if(SOS_lin>2)
//			{
				SOS_Rtc_num[2] = SOS_Rtc_num[1];
				SOS_Rtc_num[1] = SOS_Rtc_num[0];
				
				SOS_Rtc_num[0].a = SOS_Rtc[0];
				SOS_Rtc_num[0].b = SOS_Rtc[1];
				SOS_Rtc_num[0].c = SOS_Rtc[2];

//			}else
//			{
//				SOS_Rtc_num[SOS_lin].a = SOS_Rtc[0];
//				SOS_Rtc_num[SOS_lin].b = SOS_Rtc[1];
//				SOS_Rtc_num[SOS_lin].c = SOS_Rtc[2];				
//			}


			SOS_lin++;
			Over = 0;
//			ucRtc_cufa[0] = SOS_Rtc[0];
//			ucRtc_cufa[1] = SOS_Rtc[1];
//			ucRtc_cufa[2] = SOS_Rtc[2];

			
			
//			if(SOS_lin>2)
//			{
//				SOS_Rtc[2] = SOS_Rtc[1];
//				SOS_Rtc[1] = SOS_Rtc[0];
//				SOS_Rtc[0] = ucRtc_cufa;
//			}else
//				SOS_Rtc[SOS_lin] = ucRtc_cufa;
//			SOS_lin++;

				
		}
			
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
	
	
	
	switch(Key_Dome)
	{
		case 4:
			ui = ++ui%3;
			Intut_Cufa = 1;
			break;
		case 5:
			Intut_Cufa++;
		if(Intut_Cufa>3)
			Intut_Cufa = 1;
			break;
		case 8:
			if(ui==2)
			{
				SOS_Rtc_num[0].a = 99;
				SOS_Rtc_num[0].b = 99;
				SOS_Rtc_num[0].c = 99;
				SOS_Rtc_num[1].a = 99;
				SOS_Rtc_num[1].b = 99;
				SOS_Rtc_num[1].c = 99;
				SOS_Rtc_num[2].a = 99;
				SOS_Rtc_num[2].b = 99;
				SOS_Rtc_num[2].c = 99;

			}
			break;
	}
	
}
void Seg_Proc()
{
	if(Seg_Slow<80)
		return;
	Seg_Slow = 0;
	

	switch(ui)
	{
		case 0://时间界面
			Seg_Buf[0] = ucrtc[0]/16;
			Seg_Buf[1] = ucrtc[0]%16;
			Seg_Buf[2] = 14;
			Seg_Buf[3] = ucrtc[1]/16;
			Seg_Buf[4] = ucrtc[1]%16;
			Seg_Buf[5] = 14;
			Seg_Buf[6] = ucrtc[2]/16;
			Seg_Buf[7] = ucrtc[2]%16;

			break;
		case 1://数据界面
			Seg_Buf[0] = 13;//P
			Seg_Buf[1] = ADC_Guang_5X100/100 + ',';
			Seg_Buf[2] = ADC_Guang_5X100/10%10;
			Seg_Buf[3] = ADC_Guang_5X100%10;
			Seg_Buf[4] = 15;//U
			Seg_Buf[5] = ADC_Hua_5X100/100 + ',';
			Seg_Buf[6] = ADC_Hua_5X100/10%10;
			Seg_Buf[7] = ADC_Hua_5X100%10;

			break;
		case 2://历史查询
			Seg_Buf[0] = 11;
			Seg_Buf[1] = Intut_Cufa;
			Seg_Buf[2] = SOS_Rtc_num[Intut_Cufa-1].a/16;
			Seg_Buf[3] = SOS_Rtc_num[Intut_Cufa-1].a%16;
			Seg_Buf[4] = SOS_Rtc_num[Intut_Cufa-1].b/16;
			Seg_Buf[5] = SOS_Rtc_num[Intut_Cufa-1].b%16;
			Seg_Buf[6] = SOS_Rtc_num[Intut_Cufa-1].c/16;
			Seg_Buf[7] = SOS_Rtc_num[Intut_Cufa-1].c%16;

		if(SOS_Rtc_num[Intut_Cufa-1].a==99)
		{
			Seg_Buf[2] = 14;
			Seg_Buf[3] = 14;
			Seg_Buf[4] = 14;
			Seg_Buf[5] = 14;
			Seg_Buf[6] = 14;
			Seg_Buf[7] = 14;
		}
			
			break;
		case 3://触发显示界面
			Seg_Buf[0] = 12;
			Seg_Buf[1] = 12;
			Seg_Buf[2] = ucRtc_cufa[0]/16;
			Seg_Buf[3] = ucRtc_cufa[0]%16;
			Seg_Buf[4] = ucRtc_cufa[1]/16;
			Seg_Buf[5] = ucRtc_cufa[1]%16;
			Seg_Buf[6] = ucRtc_cufa[2]/16;
			Seg_Buf[7] = ucRtc_cufa[2]%16;
			break;
	}
	

}
void GPIO_Proc()
{
	ucled[0] = (ui==0);
	ucled[1] = (ui==1);
	ucled[2] = (ui==2);
	ucled[7] = (ui==3);
}

void Timer1_Isp(void) interrupt 3
{
	Seg_Slow++;
	Key_Slow++;
	rtc_Slow++;
	Led_Loop(ucled);
	Seg_por = ++Seg_por%8;
	if(Seg_Buf[Seg_por]>20)
		Seg_Loop(Seg_por,Seg_Buf[Seg_por]-',',1);
	else
		Seg_Loop(Seg_por,Seg_Buf[Seg_por],0);
	
	if(f3S_Flag)
		f3000ms++;

}

void main()
{
	Init();
	DS1302_wire(ucrtc);
				SOS_Rtc_num[0].a = 99;
				SOS_Rtc_num[0].b = 99;
				SOS_Rtc_num[0].c = 99;
				SOS_Rtc_num[1].a = 99;
				SOS_Rtc_num[1].b = 99;
				SOS_Rtc_num[1].c = 99;
				SOS_Rtc_num[2].a = 99;
				SOS_Rtc_num[2].b = 99;
				SOS_Rtc_num[2].c = 99;

	
	
	
	
	Timer1Init();
	
	while(1)
	{
		Key_Proc();
		Seg_Proc();
		GPIO_Proc();
		RTC_Proc();
		Mode_Proc();
	}
}
