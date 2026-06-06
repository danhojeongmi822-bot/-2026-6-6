#include <Seg.h>

unsigned char seg_dula[] = {0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f,0x00,0x88};
unsigned char seg_wela[] = {0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80};

void Seg_Disp(unsigned char wela,dula,point)
{
	unsigned char temp;
	
	P0 = 0xff;
	
	// 第一次操作P2锁存器 - 打开位选锁存器
	temp = P2 & 0x1f;    // 保留P2的低5位
	temp = temp | 0xe0;  // 与0xe0进行或操作
	P2 = temp;           // 写入P2
	temp = P2 & 0x1f;    // 保留P2的低5位
	P2 = temp;           // 写入P2，关闭锁存器

	P0 = (seg_wela[wela]);
	
	// 第二次操作P2锁存器 - 打开段选锁存器
	temp = P2 & 0x1f;    // 保留P2的低5位
	temp = temp | 0xc0;  // 与0xc0进行或操作
	P2 = temp;           // 写入P2
	temp = P2 & 0x1f;    // 保留P2的低5位
	P2 = temp;           // 写入P2，关闭锁存器
	
	P0 = ~seg_dula[dula];
	if(point==1) P0 |= 0x80;
	
	// 第三次操作P2锁存器 - 再次打开位选锁存器
	temp = P2 & 0x1f;    // 保留P2的低5位
	temp = temp | 0xe0;  // 与0xe0进行或操作
	P2 = temp;           // 写入P2
	temp = P2 & 0x1f;    // 保留P2的低5位
	P2 = temp;           // 写入P2，关闭锁存器
}