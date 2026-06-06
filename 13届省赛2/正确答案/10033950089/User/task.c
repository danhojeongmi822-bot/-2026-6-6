#include "task.h"

static unsigned char cntr_soc = 0;
//static unsigned char cntr_led = 0;
static unsigned char cntr_key = 0;
static unsigned char cntr_dsp = 0;
static unsigned char cntr_tmp = 0;
static unsigned char cntr_ctr = 0;
static unsigned int  cntr_5s = 0;

static unsigned char ui = 0;
static unsigned int v_t = 0;
static unsigned int distance = 0;
static unsigned char para_t = 23;	//默认温度参数:23℃
static unsigned char para_m = 0;	//默认温度控制模式:0

static unsigned char para_up = 45, para_down = 5;
static unsigned char para_select = 0;

//1ms中断一次@12MHz
void initSysTick(void)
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
	InitSonicTimer();
}

//定时器中断服务函数
void isrSysTick(void)    interrupt 12
{
	GetDisplayStruct()->SegDisplay();
	
	if(cntr_tmp < 200){
		++cntr_tmp;
	}

	if(cntr_soc < 100){
		++cntr_soc;
	}
	if(cntr_key < 10){
		++cntr_key;
	}

	if(cntr_dsp < 50){
		++cntr_dsp;
	}
	if(cntr_ctr < 100){
		++cntr_ctr;
	}
	
	if(cntr_5s > 0){
		--cntr_5s;
	}
}

//
void taskControl(void)
{
	static unsigned char led = 0xff;
	
	//100ms 刷新
	if(cntr_ctr < 100)
		return;
	cntr_ctr = 0;

	if(ui == 0){
		led &= ~1;
		led |= 2;
		led |= 4;
	}else if(ui == 1){
		led |= 1;
		led &= ~2;
		led |= 4;	
	}else{
		led |= 1;
		led |= 2;
		led &= ~4;	
	}
	
	/* 启动连续测量功能 */
	if((v_t < para_up*10) && (v_t > para_down*10)){
		led ^= 0x80;
		if(distance < 20){
			SetDAC((1.0/5.0)*255);
		}else if(distance > 80){
			SetDAC(255);
		}else{		
			SetDAC(((distance/15. - 1/3.) /5.) * 255);
		}
	}else{
		//停止状态下L8熄灭
		//DAC输出0V
		led |= 0x80;
		SetDAC(0);
	}
	LED(led);
}


//
void taskCollect(void)
{
	/* 采集电压数据  */
	if(cntr_tmp == 200){
		cntr_tmp = 0;
		v_t = (unsigned int)(GetADC(3) * 500.0 / 255);
	}	
	
	/* 采集距离数据 */
	if(cntr_soc == 100){
		cntr_soc = 0;
		distance = CalDistance();
	}	
    if(cntr_key == 10){
		cntr_key = 0;
        GetKeyStruct()->pFun();
    }
}

//
void taskKey(void)
{
	//按键部分处理
	switch(GetKeyStruct()->value){
		case 4:
			if(++ui == 3){
				ui = 0;
			}
			//每次进入参数设置界面
			//默认选择电压上限参数
			if(ui == 2){
				para_select = 0;
			}
			GetKeyStruct()->value = 255;
			break;
		case 5:
			/* 参数界面下，调整参数切换 */
			if(ui == 2){
				para_select = ~para_select;
			}
			GetKeyStruct()->value = 255;
			break;
		case 6:
			/* 参数设置 - 加*/
			if(ui == 2){
				if(para_select == 0){
					if(para_up  >= 50){
						para_up = 5;
					}else{
						para_up += 5;
					}
				}
				else{
					if(para_down >= 50){
						para_down = 5;
					}else{
						para_down += 5;
					}
				}
			}
			GetKeyStruct()->value = 255;
			break;
		case 7:
			/* 参数设置 - 减*/
			if(ui == 2){
				if(para_select == 0){
					if(para_up  <= 5){
						para_up = 50;
					}else{
						para_up -= 5;
					}
				}
				else{
					if(para_down <= 5){
						para_down = 50;
					}else{
						para_down -= 5;
					}
				}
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
	
	switch(ui){
		/* 电压显示界面数据处理 */
		case 0:
			seg->dot = 5;
			seg->buf[0] = 11;
			seg->buf[1] = 10;
			seg->buf[2] = 10;
			seg->buf[3] = 10;
			seg->buf[4] = 10;
			seg->buf[5] = v_t/100;
			seg->buf[6] = v_t%100/10;
			seg->buf[7] = v_t%10;
			break;
		/* 参数显示界面数据处理 */
		case 2:
			seg->dot = 8;	//双小数点显示
			seg->buf[0] = 13;
			seg->buf[1] = 10;
			seg->buf[2] = 10;
			seg->buf[5] = 10;
			seg->buf[3] = para_up / 10;
			seg->buf[4] = para_up % 10;
			seg->buf[6] = para_down / 10;
			seg->buf[7] = para_down % 10;
			break;
		/* 距离显示界面数据处理 */
		case 1:
			seg->dot = 255;
			seg->buf[0] = 14;
			seg->buf[1] = 10;
			seg->buf[2] = 10;		
			seg->buf[3] = 10;
			seg->buf[4] = 10;
			if((v_t < para_up*10) && (v_t > para_down*10)){
				seg->buf[5] = (distance > 100)?(distance / 100):(10);
				seg->buf[6] = (distance > 10)?(distance % 100 / 10):(10);
				seg->buf[7] = distance % 10;
			}else{
				seg->buf[5] = 15;	//A
				seg->buf[6] = 15;	//A
				seg->buf[7] = 15;	//A
			}
			break;
	}	
}