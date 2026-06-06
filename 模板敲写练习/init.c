#include <STC15F2K60S2.H>

void Init()
{
	unsigned char temp;
	
	
	//关闭led
	P0 = 0xff;
	temp = P2&0x1f;
	temp = temp|0x80;
	P2 = temp;
	temp = P2&0x1f;
	P2 = temp;
	
	
	//关闭蜂鸣器 继电器 无刷电机
		P0 = 0x00;
	 temp = P2 & 0x1f;    // 保留P2的低5位
   temp = temp | 0xa0;  // 与0xa0进行或操作
   P2 = temp;           // 写入P2
   temp = P2 & 0x1f;    // 保留P2的低5位
   P2 = temp;           // 写入P2，关闭锁存器
}