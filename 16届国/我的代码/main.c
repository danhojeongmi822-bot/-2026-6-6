#include "GPIO.h"
#include <STC15F2K60S2.H>
#include "string.h"
#include "stdio.h"
#include "ds1302.h"
#include "onewire.h"
#include "iic.h"
#include "math.h"

pdata unsigned char ucled[] = {0,0,0,0,0,0,0,0};
pdata unsigned char seg_buf[] = {10,10,10,10,10,10,10,10};
pdata unsigned char seg_idx = 0;
pdata unsigned char key_val = 0,key_dome = 0,key_up = 0,key_old = 0;
pdata unsigned char Seg_Slow = 0,Key_Slow = 0;
pdata unsigned char uart_tick = 0;
pdata unsigned char uart_buf[60] = {0}; 
pdata unsigned char uart_idx = 0;
pdata unsigned int NE555_number = 0;
pdata unsigned int NE555_tick = 0;
pdata unsigned char ucRtc[3] = {23,59,50};
xdata int T_onewire_X10 = 0.0f; 
pdata unsigned int ADC_Hua_X100 = 0;
pdata unsigned char wear_get = 0;



pdata unsigned char ui = 0;// 0 数据 1 参数 2 标定
pdata unsigned char ui_0_mode = 0;// 0 时间  1 液位 2 体积 3 重量
pdata unsigned char ui_1_mode = 0;//H1 H2 F S r L W H 
pdata unsigned char ui_2_mode = 0;

pdata int H_X10 = 10;//单位米
pdata unsigned char S = 2;//0 球 1 圆柱 2长方
pdata unsigned int r_X10 = 10;
pdata unsigned char L_X10 = 10;
pdata unsigned char W_X10 = 10;
pdata unsigned char H1_X10 = 10;
pdata unsigned char H2_X10 = 1;
pdata unsigned int F  = 2000;
pdata unsigned int V_Sheng = 0;




pdata unsigned int HY_X100 = 0;
pdata unsigned int V_X10 =0;
pdata unsigned int VK_X10 = 0;
pdata unsigned int VY_X10 = 0;

pdata unsigned int HY_X100_C = 0;
pdata unsigned int V_X10_C =0;
pdata unsigned int VK_X100_C = 0;
pdata unsigned int VY_X10_C = 0;


pdata unsigned char DV_00_X10 = 00;
pdata unsigned char DV_05_X10 = 10;
pdata unsigned char DV_10_X10 = 20;
pdata unsigned char DV_15_X10 = 40;
pdata unsigned char DV_20_X10 = 50;

pdata unsigned char DV_00_X10_temp = 00;
pdata unsigned char DV_05_X10_temp = 10;
pdata unsigned char DV_10_X10_temp = 20;
pdata unsigned char DV_15_X10_temp = 40;
pdata unsigned char DV_20_X10_temp = 50;

pdata int V_Jiao = 0;
pdata int V_RB2 = 0;
pdata int Zhong_RB2;


idata unsigned int NE555_idx = 0;
idata unsigned int NE555_buf[5] = {0};
unsigned char NE555_buf_idx[5];


unsigned char f100ms_SOS2 = 0;
unsigned char f200ms_SOS3 = 0;
unsigned int f3000ms_SOS3 = 0;
bit SOS3_3000msFlag = 0;
bit SOS1_NE555_Flag = 0;
bit SOS2_NE555_Flag = 0;
bit SOS3_NE555_Flag = 0;

bit printf_SOS1 = 0;




float num_Get(unsigned char* nucp)
{
	char *p1= NULL;
	float temp = 0;
	p1 = strstr(uart_buf,nucp);
	sscanf(p1+strlen(nucp),"%f",&temp);
	
	if(p1==NULL) return -99.0f;
	return temp;
}




void Seg_Proc(void)
{
	if(Seg_Slow<80) return;
		Seg_Slow = 0;
	ds1302_read(ucRtc);
	T_onewire_X10 = ds18b20_read() * 10;
	V_Sheng = 330+0.6f*T_onewire_X10/10.0f;
	wear_get =  wela_Get(V_Sheng);
	
	//体积计算
	HY_X100 = (H_X10/10.0f - wear_get/100.0f)*100;
	V_X10 = (3.14f*r_X10*r_X10/100.0f)*(H_X10/10.0f)*10.0f;
	VK_X10 =(3.14f*r_X10*r_X10/100.0f)*(H_X10/10.0f-HY_X100/100.0f) * 10.0f;
	VY_X10 = V_X10 - VK_X10;
	
	V_X10_C = (L_X10*W_X10*H_X10/100.0f);
	VK_X100_C = (L_X10*W_X10/100.0f)*((float)wear_get/100.0f)*100.0f;
	VY_X10_C = V_X10_C - VK_X100_C/10.0f;
	
	
	//称重计算
	ADC_Hua_X100 = ADC_read(0x43)/51.0f*100;
	V_Jiao = 0.04f*T_onewire_X10/10.0f*T_onewire_X10/10.0f - T_onewire_X10 + 225;
	V_RB2 = ((int)ADC_Hua_X100 + V_Jiao)/10.0f;
	
	//五点标记法换算
	if(V_RB2<DV_05_X10&&V_RB2>=0)
		Zhong_RB2 = 50.0f/DV_05_X10*(V_RB2 - 0) + 0;
	else if (V_RB2<DV_10_X10&&V_RB2>=DV_05_X10)
		Zhong_RB2 = 50.0f/(DV_10_X10 - DV_05_X10) *  (V_RB2 - DV_05_X10) + 50;
	else if(V_RB2<DV_15_X10&&V_RB2>=DV_10_X10)
		Zhong_RB2 = 50.0f/(DV_15_X10 - DV_10_X10) *  (V_RB2 - DV_10_X10) + 100;
	else if(V_RB2<=DV_20_X10&&V_RB2>=DV_15_X10)
		Zhong_RB2 = 50.0f/(DV_20_X10 - DV_15_X10) *  (V_RB2 - DV_15_X10) + 150;

		
	
	//频率警告
	if(NE555_number>F)
	{
		SOS1_NE555_Flag = 1;
		printf_SOS1 = 1;
	}
	else
		SOS1_NE555_Flag = 0;
	
	
	
	switch(NE555_idx)
	{
		case 0:
			NE555_buf_idx[0] = 0; NE555_buf_idx[1] = 1; NE555_buf_idx[2] = 2; NE555_buf_idx[3] = 3; NE555_buf_idx[4] = 4;
			break;
		case 1:
			NE555_buf_idx[0] = 1; NE555_buf_idx[1] = 2; NE555_buf_idx[2] = 3; NE555_buf_idx[3] = 4; NE555_buf_idx[4] = 0;
			break;
		case 2:
			NE555_buf_idx[0] = 2; NE555_buf_idx[1] = 3; NE555_buf_idx[2] = 4; NE555_buf_idx[3] = 0; NE555_buf_idx[4] = 1;

			break;
		case 3:
			NE555_buf_idx[0] = 3; NE555_buf_idx[1] = 4; NE555_buf_idx[2] = 0; NE555_buf_idx[3] = 1; NE555_buf_idx[4] = 2;

			break;
		case 4:
			NE555_buf_idx[0] = 4; NE555_buf_idx[1] = 0; NE555_buf_idx[2] = 1; NE555_buf_idx[3] = 2; NE555_buf_idx[4] = 3;

			break;
	}
	if(NE555_buf[NE555_buf_idx[0]]<NE555_buf[NE555_buf_idx[1]]  &&  NE555_buf[NE555_buf_idx[1]]<NE555_buf[NE555_buf_idx[2]]  &&  NE555_buf[NE555_buf_idx[2]]<NE555_buf[NE555_buf_idx[3]]  &&  NE555_buf[NE555_buf_idx[3]]<NE555_buf[NE555_buf_idx[4]])
		SOS2_NE555_Flag = 1;
	else
		SOS2_NE555_Flag = 0;
	
	if(NE555_idx>0)
		if(abs((int)NE555_buf[NE555_idx] - (int)NE555_buf[NE555_idx - 1]) > 1000)
			SOS3_NE555_Flag = 1;
		else
			SOS3_NE555_Flag = 0;
	
		
//		if(printf_SOS1&&SOS1_NE555_Flag)
//		{
//			printf("[502,%.2bu%.2bu%0.bu,%d]",ucRtc[0],ucRtc[1],ucRtc[2],NE555_number);
//			printf_SOS1 = 0;
//		}

		
		
		
//	printf("%u,%u,%u,%u,%u\r\n",NE555_buf[0],NE555_buf[1],NE555_buf[2],NE555_buf[3],NE555_buf[4]);

/*******************************************************************************/
	
	switch(ui)
	{
		case 0://数据界面
				switch(ui_0_mode)
				{
					case 0://时间
						seg_buf[0] = ucRtc[0]/10;
						seg_buf[1] = ucRtc[0]%10;
						seg_buf[2] = 11;//-
						seg_buf[3] = ucRtc[1]/10;
						seg_buf[4] = ucRtc[1]%10;
						seg_buf[5] = 11;//-
						seg_buf[6] = ucRtc[2]/10;
						seg_buf[7] = ucRtc[2]%10;
						break;
					case 1://液位
						seg_buf[0] = 10;
						seg_buf[1] = T_onewire_X10<0 ? 11 : 10;
						seg_buf[2] = abs(T_onewire_X10)/100%10;
						seg_buf[3] = abs(T_onewire_X10)/10%10;
						seg_buf[4] = 10;//-
						seg_buf[5] = HY_X100/100+',';//单位m
						seg_buf[6] = HY_X100/10%10;
						seg_buf[7] = HY_X100%10;
						break;
					case 2://体积
						seg_buf[0] = 10;
						switch(S)
						{
							case 0:
								seg_buf[1] = 10;
								seg_buf[2] = 10;
								seg_buf[3] = 10;
								seg_buf[4] = 10;
								seg_buf[5] = 10;
								seg_buf[6] = 10;
								seg_buf[7] = 10;
								break;
							case 1://圆柱V: 3.14.0f*r_X10*r_X10*H_X10/1000.0f    -  HC_X100 * 3.14.0f*r_X10*r_X10/10000
								seg_buf[1] = (unsigned int)(VK_X10/(float)V_X10*100.0f)/10;
								seg_buf[2] = (unsigned int)(VK_X10/(float)V_X10*100.0f)%10;
								seg_buf[3] = 11;
								seg_buf[4] = VY_X10 < 1000  ? 10  :VY_X10 /1000  ;
								seg_buf[5] = VY_X10 < 100   ? 10  :VY_X10 /100   ;
								seg_buf[6] = VY_X10 < 10   ? 0 + ',' :VY_X10 /10 +',';
								seg_buf[7] = VY_X10 % 10;
								break;
							case 2://长方体
								seg_buf[1] = (unsigned int)(VK_X100_C/10.0f/(float)V_X10_C*100.0f)/10;
								seg_buf[2] = (unsigned int)(VK_X100_C/10.0f/(float)V_X10_C*100.0f)%10;
								seg_buf[3] = 11;
								seg_buf[4] = VY_X10_C < 1000  ? 10  :VY_X10_C /1000  ;
								seg_buf[5] = VY_X10_C < 100   ? 10  :VY_X10_C /100   ;
								seg_buf[6] = VY_X10_C < 10    ? 0 + ',' :VY_X10_C /10 +',';
								seg_buf[7] = VY_X10_C % 10;
								break;
						}
							break;
					case 3://重量
						seg_buf[0] = T_onewire_X10<0 ? 11 : 10;
						seg_buf[1] = abs(T_onewire_X10)/100%10;
						seg_buf[2] = abs(T_onewire_X10)/10%10;
						seg_buf[3] = 11;
						seg_buf[4] = 10;
						seg_buf[5] = Zhong_RB2 <  100 ? 10   : Zhong_RB2/100%10;
						seg_buf[6] = Zhong_RB2 <  10 ? 0+',' : Zhong_RB2/10%10+',';
						seg_buf[7] = Zhong_RB2%10;
						break;
				}
			break;
		case 1://参数界面
			seg_buf[0] = 12;//P
			seg_buf[1] = ui_1_mode+1;
			seg_buf[2] = 11;//-
			seg_buf[3] = 10;
			seg_buf[4] = 10;
			seg_buf[5] = 10;
				switch(ui_1_mode)
				{
					case 0://H1
						seg_buf[6] = H1_X10/10+',';
						seg_buf[7] = H1_X10%10;
						break;
					case 1://H2
						seg_buf[6] = H2_X10/10+',';
						seg_buf[7] = H2_X10%10;
						break;
					case 2://F
						seg_buf[3] = F<10000?10:F/10000%10;
						seg_buf[4] = F<1000?10:F/1000%10;
						seg_buf[5] = F<100?10:F/100%10;
						seg_buf[6] = F<10 ?10:F/10%10;
						seg_buf[7] = F%10;
						break;
					case 3://S
						seg_buf[6] = 10;
						seg_buf[7] = S;
						break;
					case 4://r 
						seg_buf[6] = r_X10/10+',';
						seg_buf[7] = r_X10%10;
						break;
					case 5://L
						seg_buf[6] = L_X10/10+',';
						seg_buf[7] = L_X10%10;
						break;
					case 6://W
						seg_buf[6] = W_X10/10+',';
						seg_buf[7] = W_X10%10;
						break;
					case 7://H
						seg_buf[6] = H_X10/10+',';
						seg_buf[7] = H_X10%10;
						break;
				}
			break;
		case 2://标定界面
			seg_buf[0] = 13; // E
		seg_buf[3] = 10;
		seg_buf[4] = 10;
		seg_buf[5] = 10;
				switch(ui_2_mode)
				{
					case 0:
						seg_buf[1] = 0;
						seg_buf[2] = 0;
						seg_buf[6] = DV_00_X10_temp/10+',';
						seg_buf[7] = DV_00_X10_temp%10;
						break;
					case 1:
						seg_buf[1] = 0;
						seg_buf[2] = 5;
						seg_buf[6] = DV_05_X10_temp/10+',';
						seg_buf[7] = DV_05_X10_temp%10;
						break;
					case 2:
						seg_buf[1] = 1;
						seg_buf[2] = 0;
						seg_buf[6] = DV_10_X10_temp/10+',';
						seg_buf[7] = DV_10_X10_temp%10;
						break;
					case 3:
						seg_buf[1] = 1;
						seg_buf[2] = 5;
						seg_buf[6] = DV_15_X10_temp/10+',';
						seg_buf[7] = DV_15_X10_temp%10;
						break;
					case 4:
						seg_buf[1] = 2;
						seg_buf[2] = 0;
						seg_buf[6] = DV_20_X10_temp/10+',';
						seg_buf[7] = DV_20_X10_temp%10;
						break;
				}
			break;
		
	}	
	/******************LED***********************/
	switch(ui)
	{
		case 0:
			switch(ui_0_mode)
			{
				case 0:
						ucled[0] = 1;
						ucled[1] = 0;
						ucled[2] = 0;
						ucled[3] = 0;						
					break;
				case 1:
						ucled[0] = 0;
						ucled[1] = 1;
						ucled[2] = 0;
						ucled[3] = 0;	
					break;
				case 2:
						ucled[0] = 0;
						ucled[1] = 0;
						ucled[2] = 1;
						ucled[3] = 0;	
					break;
				case 3:
						ucled[0] = 0;
						ucled[1] = 0;
						ucled[2] = 0;
						ucled[3] = 1;	
					break;
			}

			break;
	}
	
	ucled[5] = SOS1_NE555_Flag;
	
	
}
void Key_Proc()
{
	if(Key_Slow<10) return;
		Key_Slow = 0;
	key_val = Key_Get();
	key_dome = key_val&(key_val^key_old);
	key_up = ~key_val&(key_val^key_old);
	key_old = key_val;
	/***********************************************/
	switch(key_dome)
	{
		case 4:
			ui = ++ui%3;
		ui_0_mode = 0;
		ui_1_mode = 0;
		ui_2_mode = 0;
			break;
		case 5:
			switch(ui)
			{
				case 0:
					ui_0_mode = ++ui_0_mode%4;
					break;
				case 1:
					ui_1_mode = ++ui_1_mode%8;
					break;
				case 2:
					ui_2_mode = ++ui_2_mode%5;
					break;
			}
			break;
		case 8:
				switch(ui_2_mode)
				{
					case 0:
						DV_00_X10_temp+=1;
						break;
					case 1:
						DV_05_X10_temp+=1;
						break;
					case 2:
						DV_10_X10_temp+=1;
					break;
					
					case 3:
						DV_15_X10_temp+=1;
						break;
					case 4:
						DV_20_X10_temp+=1;
						break;
				}
					break;
		case 9:
				switch(ui_2_mode)
				{
					case 0:
						DV_00_X10_temp-=1;
						break;
					case 1:
						DV_05_X10_temp-=1;
						break;
					case 2:
						DV_10_X10_temp-=1;
						break;
					case 3:
						DV_15_X10_temp-=1;
						break;
					case 4:
						DV_20_X10_temp-=1;
						break;
				}
						break;
			break;
	}
	
	if(ui==0)
	{
		if(key_dome==4)
		{
			if(DV_00_X10_temp<DV_05_X10_temp && DV_05_X10_temp<DV_10_X10_temp && DV_10_X10_temp<DV_15_X10_temp && DV_15_X10_temp < DV_20_X10_temp)
			{
				DV_00_X10 = DV_00_X10_temp;
				DV_05_X10 = DV_05_X10_temp;
				DV_10_X10 = DV_10_X10_temp;
				DV_15_X10 = DV_15_X10_temp;
				DV_20_X10 = DV_20_X10_temp;
			}else
			{
				DV_00_X10_temp = DV_00_X10;
				DV_05_X10_temp = DV_05_X10;
				DV_10_X10_temp = DV_10_X10;
				DV_15_X10_temp = DV_15_X10;
				DV_20_X10_temp = DV_20_X10;
			}
		}
	}
}

unsigned char  ceshi = 0;
void Uart_Proc()
{
	if(uart_idx==0) return;
	if(uart_tick<10) return;
	
	ceshi = num_Get("H1:");
	
	
	printf("%bu\r\n",ceshi);
	memset(uart_buf,0,uart_idx);
	uart_idx = 0;
}


void main(void)
{
	Init();
	Uart1_Init();
	Timer0_Init();
	
	ds1302_wrist(ucRtc);
	
	
	Timer1_Init();
	
	Relay(0);
	
	while(1)
	{
		Seg_Proc();
		Key_Proc();
		Uart_Proc();
		
	}
}


void Timer1_Isr(void) interrupt 3
{
	uart_tick++;Key_Slow++;Seg_Slow++;
	Led_Loop(ucled);
	seg_idx = ++seg_idx%8;
	if(seg_buf[seg_idx]>20)
		Seg_Loop(seg_idx,seg_buf[seg_idx] - ',',1);
	else
		Seg_Loop(seg_idx,seg_buf[seg_idx],0);
	


		if(++NE555_tick>=1000)
		{
			NE555_tick = 0;
			NE555_number = TH0<<8|TL0;
			TH0 = TL0 = 0;
			
			NE555_buf[NE555_idx] = NE555_number;
			NE555_idx = ++NE555_idx % 5;
		}

	
	
		
		if(SOS2_NE555_Flag)
		{
			if(++f100ms_SOS2>100)
			{
				f100ms_SOS2 = 0;
				ucled[6] = !ucled[6];
			}	
		}else
		{
			ucled[6] = 0;
			f100ms_SOS2 = 0;
		}
			
		if(SOS3_NE555_Flag)
			SOS3_3000msFlag = 1;
		
		if(SOS3_3000msFlag)
		{
			if(++f3000ms_SOS3<=3000)
			{
				if(++f200ms_SOS3>200)
				{
					f200ms_SOS3 = 0;
					ucled[7] = !ucled[7];
				}
			}else
			{
				SOS3_3000msFlag = 0;
			}
		}else
		{
			ucled[7] = 0;
			f3000ms_SOS3 = 0;
		}
			
	
}

void Uart1_Isr(void) interrupt 4
{
	if (RI)				//检测串口1接收中断
	{
		uart_buf[uart_idx++] = SBUF;
		uart_tick = 0;
		RI = 0;			//清除串口1接收中断请求位
	}
}


