#include "main.h"

//主程序入口
void main(void)
{
    initTimer2();
	initUart1();
	initBsp();
	
    while(1){
		taskCollect();
		taskDisplay();
		taskKey();
		taskControl();
		taskUart();
    }
}