/*============================================================
 *  ultrasound.h - HC-SR04 超声波测距接口
 *============================================================*/
#ifndef _ULTRASOUND_H_
#define _ULTRASOUND_H_

/* 读取一次超声波测距结果
 * 返回：距离（单位：cm，范围约 2~400）
 *       未检测到回波时返回 0 */
unsigned char ultrasound_read(void);

#endif
