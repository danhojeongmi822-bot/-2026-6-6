#include "task.h"

bit ui = 0;
bit uart_flag = 0;

static unsigned char cntr_key = 0;
static unsigned char cntr_dsp = 0;
static unsigned char cntr_temp = 0;
static unsigned char cntr_led = 0;
static unsigned char cntr_adc = 0;
static unsigned int cntr_3s = 0;

static unsigned int ADC = 0;	
static unsigned int ppm = 0;
static unsigned int temp = 0;

unsigned char ms_rx = 0;
unsigned char mid_buf[10];

//1ms中断一次@12MHz
void initTimer2(void)
{
    AUXR |= 0x04;
    T2L = 0x20;
	T2H = 0xD1;
	AUXR |= 0x10;
    IE2 |= 0x04;
	EA = 1;
}

//初始化板级外设
void initBsp(void)
{
	BUZ(0x00);
	LED(0xFF);
	InitDsp();
	InitKeyStruct();
	InitPCF8591();	
}

//定时器中断服务函数
void isrSysTick(void)    interrupt 12
{
	GetDisplayStruct()->SegDisplay();
	
	if(ms_rx < 10){
		++ms_rx;
	}
	
	
	if(cntr_key < 10){
		++cntr_key;
	}

	if(cntr_dsp < 50){
		++cntr_dsp;
	}
	
	if(cntr_led < 100){
		++cntr_led;
	}
	
	if(cntr_temp < 200){
		++cntr_temp;
	}
	
	if(cntr_adc < 100){
		++cntr_adc;
	}
	
	if(cntr_3s > 0){
		--cntr_3s;
	}
}

//
void taskControl(void)
{
	static unsigned char led = 0xff;
	static unsigned char buz = 0x00;
	
	//100ms 刷新
	if(cntr_led < 100)
		return;
	cntr_led = 0;
	
	if(start == 1){
		/* 点亮L1 */
		led &= ~1;
		
		/* L2和L3控制 */
		if(ui == 0){
			led &= ~2;
			led |= 4;
		}else if(ui == 1){
			led |= 2;
			led &= ~4;	
		}
		
		if((temp < 200)||(temp > 260)){
			led &= ~(1<<5);
		}else{
			led |= (1<<5);
		}
		
		if(cntr_3s > 0){
			led &= ~(1<<7);
		}else{
			led |= (1<<7);
		}
		
		/* ppm < 3 */
		if(ppm < 300){
			buz = 0x10;
		}else{
			buz = 0;
		}
	}else{
		led = 0xff;
		buz = 0;
	}
	
	LED(led);
	BUZ(buz);
}

void taskCollect(void)
{		
    if(cntr_key == 10){
		cntr_key = 0;
        GetKeyStruct()->pFun();
    }
	
	/* 采集电压数据 */
	if(cntr_adc == 100){
		cntr_adc = 0;
		ADC = (unsigned int)(GetADC(3) * 500.0 / 255);
		if(ADC > 500){
			ppm = 1000;
		}else{
			ppm = 2 * ADC;
		}
	}
		
	/* 采集温度数据 */
	if(cntr_temp == 200){
		cntr_temp = 0;
		temp = (unsigned int)(getTemperature() * 10);
	}
}
//
void taskKey(void)
{
	//按键部分处理
	switch(GetKeyStruct()->value){
		/* 启动/关闭功能 */
		case 1:							//S4
			start = ~start;
			if(start == 0){
				ui = 0;
			}
			GetKeyStruct()->value = 255;
			break;
		/* 界面切换 */
		case 3:				//S5		
			if(start == 1){
				ui = ~ui;
			}
			GetKeyStruct()->value = 255;
			break;
		default:
			GetKeyStruct()->value = 255;			
			break;
	}
}
//显示处理
void taskDisplay(void)
{
	DisplayStruct* seg = GetDisplayStruct();
	
	//显示部分处理
	if(cntr_dsp < 50){
		return;
	}	
	cntr_dsp = 0;
	
	if(start == 1){
		if(ui == 0){
			seg->dot = 6;
			seg->buf[0] = 11;
			seg->buf[1] = 1;	
			seg->buf[2] = 10;	
			seg->buf[3] = 10;	
			seg->buf[4] = 10;	
			seg->buf[5] = temp/100;
			seg->buf[6] = temp%100/10;
			seg->buf[7] = temp%10;
		}else{
			seg->dot = 5;
			seg->buf[0] = 11;
			seg->buf[1] = 2;	
			seg->buf[2] = 10;	
			seg->buf[3] = 10;	
			seg->buf[4] = ((ppm > 1000)||(ppm == 1000))?(ppm/1000):(10);	
			seg->buf[5] = ppm%1000/100;
			seg->buf[6] = ppm%100/10;
			seg->buf[7] = ppm%10;
		}
	}else{
		seg->dot = 255;
		seg->buf[0] = 10;
		seg->buf[1] = 10;	
		seg->buf[2] = 10;	
		seg->buf[3] = 10;	
		seg->buf[4] = 10;	
		seg->buf[5] = 10;		
		seg->buf[6] = 10;	
		seg->buf[7] = 10;
	}	
}

void taskUart(void)
{
	unsigned int i = 0;
	
	if(rxover == 1){
		if(ms_rx == 10){
			for(i=0;i<rxcnt;i++){
				mid_buf[i] = rxbuf[i];
			}
			
			if((mid_buf[0] == 'O')&&(mid_buf[1] == 'p')&&(mid_buf[2] == 'e')&&(mid_buf[3] == 'n')&&(mid_buf[4] == '\r')&&(mid_buf[5] == '\n')){
				cntr_3s = 3000;	
				uart_flag = 1;			
			}else if((rxcnt == 1)&&(mid_buf[0] == '1')){
				sprintf(send_buf, "C:%4.1f",temp/10.);
				uartSendString(send_buf);
			}else if((rxcnt == 1)&&(mid_buf[0] == '2')){
				sprintf(send_buf, "D:%4.2fppm",ppm/100.);
				uartSendString(send_buf);
			}
			rxcnt = 0;
			rxover = 0;
		}
	}
	
	if(cntr_3s == 0){
		if(uart_flag == 1){
			uart_flag = 0;
			uartSendString("Over!");
		}
		
	}
	
}