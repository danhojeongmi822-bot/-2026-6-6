#include "dsp.h"

DisplayStruct dsp;

//0123456789-熄灭-E                                                                                
code unsigned char segCode[] = {0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0xff,0xC1,0xbf,0x8c,0xC7,0x88};

//
DisplayStruct* GetDisplayStruct(void)
{
    return &dsp;
}

//
void SegDisplay(void)
{
    SEG(0xFF);
    COM(1 << dsp.com);

    if(dsp.com != dsp.dot){
        SEG(segCode[dsp.buf[dsp.com]]);
		/* 两个小数点的特殊处理 */
		if((dsp.dot == 8) && ((dsp.com == 3) || (dsp.com == 6))){
			SEG(segCode[dsp.buf[dsp.com]] & 0x7F);
		}	
    }else{
        SEG(segCode[dsp.buf[dsp.com]] & 0x7F);
    }

    if(++dsp.com >= 8){
        dsp.com = 0;
    }
}

//
void InitDsp(void)
{
    dsp.buf[0] = 10;
    dsp.buf[1] = 10;
    dsp.buf[2] = 10;
    dsp.buf[3] = 10;
    dsp.buf[4] = 10;
    dsp.buf[5] = 10;
    dsp.buf[6] = 10;
    dsp.buf[7] = 10;
    dsp.dot = 255;
	dsp.SegDisplay = SegDisplay;
}