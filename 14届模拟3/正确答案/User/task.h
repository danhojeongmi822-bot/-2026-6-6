#ifndef __TASK_H
#define __TASK_H

#include "main.h"

void initTimer2(void);
void initBsp(void);
void Uart1Init(void);

void taskCollect(void);
void taskDisplay(void);
void taskKey(void);
void taskControl(void);
void taskUart(void);

#endif