/*============================================================
 *  led.h - LED / 蜂鸣器 / 继电器 / 电机 控制接口
 *  模块：74HC138 选通 + 74HC573 锁存
 *    Y6 → LED 锁存（8 位 LED）
 *    Y4 → 蜂鸣器 / 继电器 / 电机 锁存
 *============================================================*/
#ifndef _LED_H_
#define _LED_H_

/* 显示 8 位 LED 状态：ucled[i]=1 点亮，=0 熄灭 */
void led_disp(unsigned char *ucled);

/* 全部 LED 熄灭 */
void led_off(void);

/* 蜂鸣器：enable=1 鸣响，=0 静音 */
void beep(unsigned char enable);

/* 继电器：enable=1 吸合，=0 释放 */
void relay(unsigned char enable);

/* 电机：enable=1 启动，=0 停止 */
void motor(unsigned char enable);

#endif
