#include "main.h"


idata unsigned long int uwTick = 0;
idata unsigned char Key_Val,Key_Dome,Key_Up,Key_Old;
pdata unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
idata unsigned char Seg_Pro;

pdata unsigned char ui = 0;//0 准备界面 1 设置界面 2 比赛界面 3 结算界面
idata ucled[] = {0,0,0,0,0,0,0,0};

bit T_Key_4;
bit T_Key_5;
bit T_Key_6;
bit T_Key_7;

bit over;

void Mide_Proc()
{

}


void Key_Proc()
{
	Key_Val = Key_Get();
	Key_Dome = Key_Val&(Key_Val^Key_Old);
	Key_Up = ~Key_Val&(Key_Val^Key_Old);
	Key_Old = Key_Val;

//	switch(Key_Dome)
//	{
//		case 4:
//			T_Key_4 = 1;
//			break;
//		case 5:
//			T_Key_5 = 1;
//			break;
//		case 6:
//			T_Key_6 = 1;
//			break;
//		case 7:
//			T_Key_7 = 1;
//			break;
//		case 99:
//			ui = 2;
//	}


//	switch(Key_Up)
//	{
//		case 4:
//			T_Key_4 = 0;
//			break;
//		case 5:
//			T_Key_5 = 0;
//			break;
//		case 6:
//			T_Key_6 = 0;
//			break;
//		case 7:
//			T_Key_7 = 0;
//			break;
//	}

	if((Key_Val & 0x0f ) == 0x0f)
	{
		ui = 2;
	}


}

void Seg_Proc()
{
	switch(ui)
	{
		case 0:
			Seg_Buf[0] = 11;
			Seg_Buf[1] = 12;
			Seg_Buf[2] = 13;
			Seg_Buf[3] = 13;
			Seg_Buf[4] = 0;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = 10;

		break;
		
		case 1://设置界面
			Seg_Buf[0] = 15;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = 10;
		break;
		case 2://比赛界面
			Seg_Buf[0] = 16;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = 10;
		break;
		case 3://解算界面
			Seg_Buf[0] = 13;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = 10;
			Seg_Buf[7] = 10;
		break;
	}
}

void GPIO_Proc()
{
	Led_Loop(ucled);

	if(ui==0)
		ucled[0] = 1;
	else
		ucled[0] = 0;
	if(ui==1)
		ucled[1] = 1;
	else 
		ucled[1] = 0;
	if(ui==2)
		ucled[2] = 1;
	else
		ucled[2] = 0;
	if(ui==3)
		ucled[3] = 1;
	else
		ucled[3] = 0;
}

/*调度器编写*/
typedef struct 
{
	void (*Tick_fun)(void);
	unsigned long int lack;
	unsigned long int flag;
} Tick_t;

Tick_t Tick_num[] = 
{
	{Key_Proc,20,0},
	{Seg_Proc,20,0},
	{GPIO_Proc,1,0}
};

idata unsigned char Tick_number;


void Tick_Init()
{
	Tick_number = sizeof(Tick_num)/sizeof(Tick_t);
}

idata unsigned long int Tick_Time_Old;

void Tick_Run()
{
	unsigned char i;

	for(i=0;i<Tick_number;i++)
	{
		Tick_Time_Old = uwTick;
		if(Tick_num[i].lack+Tick_num[i].flag<=Tick_Time_Old)
		{
			Tick_num[i].flag = Tick_Time_Old;
			Tick_num[i].Tick_fun();
		}
	}
}
void Timer1_Isr(void) interrupt 3
{
	
	uwTick++;
	if(Seg_Pro++>=8)
		Seg_Pro = 0;
	if(Seg_Buf[Seg_Pro]>20)
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro]-',',1);
	else
		Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);

}

void main()
{
	Tick_Init();
	Timer1_Init();
	Init();

	while(1)
	{
		Tick_Run();
	}
}