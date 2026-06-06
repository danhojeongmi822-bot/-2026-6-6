#ifndef __KEYBOARD_H
#define __KEYBOARD_H

#include "stc15f2k60s2.h"
#include "intrins.h"

typedef struct{
    unsigned char status;
    unsigned char value;
    void (code *pFun)(void);
}KEYStruct; 
//定义了一个KEYStruct的结构体，结构体里面有成员status、value、函数pFun

void InitKeyStruct(void);
KEYStruct* GetKeyStruct(void);
//定义了一个KEYStruct结构体类型的GetKeyStruct的函数指针

#endif