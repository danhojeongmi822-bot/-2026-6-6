/*头文件声明区*/
#include <STC15F2K60S2.H>
#include "Led.h"
#include "Seg.h"
#include "time.h"
#include "Key.h"
#include "Init.h"
unsigned char Seg_Buf[8] = {10,10,10,10,10,10,10,10};//数码管显示缓存数组
unsigned char Seg_Pos;//数码管扫描位置变量
unsigned int Seg_Slow = 0;//数码管扫描减速变量
unsigned char ucled[8] = {1,1,1,1,0,0,0,0};//LED显示缓存数组
unsigned char Key_Val,Key_Down,Key_Old,Key_UP;//按键值变量
unsigned char Key_Slow = 0;//按键扫描减速变量
unsigned char Mode=0;//工作模式变量
//11

/*LED显示函数*/
void Led_Proc()
{


}
/*数码管显示和信息处理函数*/
void Seg_Proc()
{
	if(Seg_Slow<=20) return;//数码管扫描减速
	  Seg_Slow=0;
		

//	Seg_Buf[0] = 11;//显示'H'

	switch(Mode)
	{
		case 0: Seg_Buf[0] = 11; break;//显示'F'
		case 1: Seg_Buf[0] = 12; break;//显示'H'
		case 2: Seg_Buf[0] = 13; break;//显示'P'
		case 3: Seg_Buf[0] = 14; break;//显示'A'
	}

	

}
/*按键扫描和定义函数*/
void Key_Proc()
{
	if(Key_Slow<=20) return;//按键扫描减速
	  Key_Slow=0;
	
	Key_Val=Key_Loop();//按键扫描函数调用
	Key_Down=Key_Val & (Key_Old ^ Key_Val);//按键按下值计算
	Key_UP=~Key_Val & (Key_Old ^ Key_Val);//按键弹起值计算
	Key_Old=Key_Val;//保存当前按键值


	if(Key_Down==4)//按键1按下
	{
		Mode++;
		if(Mode>3) Mode = 0;
	}
}
/*定时器0中断服务函数*/
void Timer0_Isr(void) interrupt 1
{
	Key_Slow++;//按键扫描减速变量加1
	Seg_Slow++;//数码管扫描减速变量加1
		if(++Seg_Pos>=8) Seg_Pos=0;//扫描位置清零
		if(Seg_Buf[Seg_Pos]>20)
		Seg_Loop(Seg_Pos,Seg_Buf[Seg_Pos]-',',1);//数码管显示函数调用
		else
		Seg_Loop(Seg_Pos,Seg_Buf[Seg_Pos],0);//数码管显示函数调用

		Led_Loop(ucled);//LED显示函数调用

}

/*Main函数*/
void main()
{
	Init();
	Timer0_Init();//定时器0初始化
	while(1)
	{
		Seg_Proc();
		Key_Proc();
		Led_Proc();
	}
}