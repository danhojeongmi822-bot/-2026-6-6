#include "key.h" // 包含了按键相关的头文件

unsigned char Key_Read()
{

    unsigned char temp = 0; // 初始化返回值为0 (无按键)
    if (P30 == 0)
        temp |= 0x01; // S7 按下，把第0位置1
    if (P31 == 0)
        temp |= 0x02; // S6 按下，把第1位置1
    if (P32 == 0)
        temp |= 0x04; // S5 按下，把第2位置1
    if (P33 == 0)
        temp |= 0x08; // S4 按下，把第3位置1

    return temp; // 返回检测到的按键
}