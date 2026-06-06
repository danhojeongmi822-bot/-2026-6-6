# include "bsp_seg.h"
# include "timer.h"
# include "bsp_init.h"
# include "stdio.h"

//全局变量
float string=3.14;//待显示的数据  在 C/C++ 中，unsigned char 是一种无符号的字符类型，占用 1 字节（8 位） 的存储空间。由于是无符号类型，其取值范围为 0 到 255。
unsigned char seg_string[10];//给小数点和结束符保留了2个空间的字符串数组
unsigned char seg_buf[8];//段码数组和数码管一一对应
unsigned char pos=0;//数码管要显示的位置

main()
{
	Cls_Peripheral();//关闭外设
	
	Timer1_Init();//定时器1被征用到数码管显示1ms一次的控制
	EA=1;//打开总中断
	
	sprintf(seg_string,"%.7f",(unsigned int)string);
	Seg_Train((char *)seg_string,seg_buf);//数组的名字就是指针即就是地址
	
	while(1);
	
}


/* Timer1_interrupt routine */
void tm1_isr() interrupt 3
{
	Seg_Disp(seg_buf,pos);
	pos++;
	if(pos==8){//pos=0时为第一位，pos=7时为第八位，当pos=8时会溢出
		pos=0;
	}
}













//#include "bsp_seg.h"
//#include "timer.h"
//#include "bsp_init.h"
//#include "stdio.h"
//#include "string.h"  // 建议添加，方便字符串操作

//全局变量
//double string = 3.1415926;  // 待显示的数据
//unsigned char seg_string[12];  // 增加缓冲区大小，给小数点和结束符保留足够空间
//unsigned char seg_buf[8];  // 段码数组和数码管一一对应
//unsigned char pos = 0;  // 数码管要显示的位置

//main()
//{
//	Cls_Peripheral();  // 关闭外设
//	
//	Timer1_Init();  // 定时器1被征用到数码管显示1ms一次的控制
//	EA = 1;  // 打开总中断
//	
//	// 格式化字符串，限制显示格式
//	// %.3f 显示3位小数，如"3.142"
//	// 或者根据需要调整显示格式
//	sprintf((char *)seg_string, "%4.2f", string);
//	
//	// 可选：如果需要显示特定格式，可以手动处理
//	// 例如：只显示小数点后2位，并确保不溢出
//	// sprintf((char *)seg_string, "%4.2f", string);
//	
//	Seg_Train(seg_string, seg_buf);  // 数组的名字就是指针即就是地址
//	
//	while(1);
//}

///* Timer1_interrupt routine */
//void tm1_isr() interrupt 3
//{
//	Seg_Disp(seg_buf, pos);
//	pos++;
//	if(pos == 8) {  // pos=0时为第一位，pos=7时为第八位，当pos=8时重置
//		pos = 0;
//	}
//}