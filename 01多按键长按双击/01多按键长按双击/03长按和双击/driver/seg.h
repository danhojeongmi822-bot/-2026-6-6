/*============================================================
 *  seg.h - 8 位共阳数码管显示接口
 *============================================================*/
#ifndef _SEG_H_
#define _SEG_H_

/* 单位数码管显示
 *   wela : 位选（0~7，对应数码管位置）
 *   dula : 段选索引（0~9 显示数字，10~15 显示 A~F，16 熄灭，17 显示 -）
 *   point: 是否显示小数点（0 不显示，1 显示） */
void seg_disp(unsigned char wela, unsigned char dula, unsigned char point);

#endif
