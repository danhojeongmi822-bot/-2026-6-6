#include <STC15F2K60S2.H>
#include "Timer.h"
#include "Seg.h"
#include "Init.h"


unsigned char Seg_Buf[] = {10,10,10,10,10,10,10,10};
unsigned char Seg_Pro;

unsigned int f1000ms;

unsigned int Freq;
unsigned int wear;

sbit Tx = P1^0;
sbit Rx = P1^1;
void Delay12us(void)	//@12.000MHz
{
	unsigned char data i;

	_nop_();
	_nop_();
	i = 33;
	while (--i);
}


void Ut_Init()
{
	unsigned char i;
	for(i = 0;i<=8;i++)
	{
		Tx = 1;
		Delay12us();
		Tx = 0;
		Delay12us();
	}
}

unsigned char Ut_Wave_Data()
{
    unsigned int time;

    // 1. 配置PCA计数器
    TMOD = 0x00;        // 时钟源 = SYSclk/12 = 1MHz（1μs计一次）
    TH0 = TL0 = 0;        // 清零计数器

    // 2. 发送超声波
    Ut_Init();

    // 3. 启动计时
    TR0 = 1;             // PCA开始计数

    // 4. 等待回波（核心等待循环）
    while((Rx == 1) && (TF0 == 0));

    TR0 = 0;

    // 6. 判断结果
    if(TF0 == 0)         // 正常收到回波
    {
        time = TH0 << 8 | TL0;    // 读取16位计数值
        return (time * 0.017);  // 转换为cm
    }
    else                // 计数器溢出（超时）
    {
        CF = 0;         // 清除溢出标志
        return 0;       // 返回0表示测量失败
    }
}



void Timer1_Isr(void) interrupt 3
{
	if(++f1000ms>=1000)
	{
		f1000ms = 0;
//		Freq = TH0<<8|TL0;
//		TH0 = TL0;
	}
	
	if(Seg_Pro++>=8)
		Seg_Pro = 0;
	Seg_Loop(Seg_Pro,Seg_Buf[Seg_Pro],0);
	
}


void Seg_Proc()
{
	wear = Ut_Wave_Data();
	
	Seg_Buf[4] = Freq%10;
	Seg_Buf[3] = Freq/10%10;
	Seg_Buf[2] = Freq/100%10;
	Seg_Buf[1] = Freq/1000%10;
	Seg_Buf[0] = Freq/10000%10;
	
	Seg_Buf[5] = wear/100%10;
	Seg_Buf[6] = wear/10%10;
	Seg_Buf[7] = wear%10;

	

}

void main()
{
Timer0Init();
	Timer1_Init();
	while(1)
	{
		Seg_Proc();
	}
}