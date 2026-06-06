#include "led.h"
/// @brief Led扫描
/// @param addr 需要控制的Led的地址（0-7）
/// @param enable 控制该地址的Led是否点亮
#include <STC15F2K60S2.H>

 idata  unsigned char temp_1 = 0x00;
 idata  unsigned char temp_old_1 = 0xff;//用于检查LED是否与上次不同，避免重复开关P2

void Led_Disp(unsigned char *ucLed)//数组对应八个LED的高低电平
{
   unsigned char temp;
   temp_1=0x00;
   temp_1 = (ucLed[0] << 0) | (ucLed[1] << 1) | (ucLed[2] << 2) | (ucLed[3] << 3) |
         (ucLed[4] << 4) | (ucLed[5] << 5) | (ucLed[6] << 6) | (ucLed[7] << 7);//在此处将数组传递到temp_1变量
  if (temp_1 != temp_old_1)
  {
    P0 = ~temp_1;//
    
    // 操作P2锁存器 锁存器Y4有效
    temp = P2 & 0x1f;    // 保留P2的低5位 将低五位保持不变
    temp = temp | 0x80;  // 与0x80进行或操作 将高三位清零
    P2 = temp;           // 写入P2 
    temp = P2 & 0x1f;    // 保留P2的低5位 
    P2 = temp;           // 写入P2，关闭锁存器
    
    temp_old_1 = temp_1;//将现在的值写入到old用于上面的判断
  }
}

void Led_Off()
{
    unsigned char temp;
	
    P0 = 0xff;
    
    // 操作P2锁存器
    temp = P2 & 0x1f;    // 保留P2的低5位
    temp = temp | 0x80;  // 与0x80进行或操作
    P2 = temp;           // 写入P2
    temp = P2 & 0x1f;    // 保留P2的低5位
    P2 = temp;           // 写入P2，关闭锁存器
    
    temp_old_1=0x00;
}

idata unsigned char temp_0 = 0x00;
idata unsigned char temp_old_0 = 0xff;
/// @brief 蜂鸣器控制
/// @param enable
void Beep(bit enable)
{
  unsigned char temp;
  
  if (enable)
    temp_0 |= 0x40;
  else
    temp_0 &= ~(0x40);
  if (temp_0 != temp_old_0)
  {
    P0 = temp_0;
    
    // 操作P2锁存器
    temp = P2 & 0x1f;    // 保留P2的低5位
    temp = temp | 0xa0;  // 与0xa0进行或操作
    P2 = temp;           // 写入P2
    temp = P2 & 0x1f;    // 保留P2的低5位
    P2 = temp;           // 写入P2，关闭锁存器
    
    temp_old_0 = temp_0;
  }
}
/// @brief 继电器控制
/// @param enable
void Relay(bit enable)
{
  unsigned char temp;
  
  if (enable)
    temp_0 |= 0x10;
  else
    temp_0 &= ~(0x10);
  if (temp_0 != temp_old_0)
  {
    P0 = temp_0;
    
    // 操作P2锁存器
    temp = P2 & 0x1f;    // 保留P2的低5位
    temp = temp | 0xa0;  // 与0xa0进行或操作
    P2 = temp;           // 写入P2
    temp = P2 & 0x1f;    // 保留P2的低5位
    P2 = temp;           // 写入P2，关闭锁存器
    
    temp_old_0 = temp_0;
  }
}
/// @brief MOTOR控制
/// @param enable
void MOTOR(bit enable)
{
  unsigned char temp;
  
  if (enable)
    temp_0 |= 0x20;
  else
    temp_0 &= ~(0x20);
  if (temp_0 != temp_old_0)
  {
    P0 = temp_0;
    
    // 操作P2锁存器
    temp = P2 & 0x1f;    // 保留P2的低5位
    temp = temp | 0xa0;  // 与0xa0进行或操作
    P2 = temp;           // 写入P2
    temp = P2 & 0x1f;    // 保留P2的低5位
    P2 = temp;           // 写入P2，关闭锁存器
    
    temp_old_0 = temp_0;
  }
}