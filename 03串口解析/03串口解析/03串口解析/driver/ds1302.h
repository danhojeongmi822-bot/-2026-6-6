/*============================================================
 *  ds1302.h - DS1302 实时时钟芯片驱动接口
 *  说明：提供时分秒、年月日星期读写以及 12/24 小时制切换
 *============================================================*/
#ifndef _DS1302_H_
#define _DS1302_H_

/* 设置时分秒：ucrtc[0]=时, ucrtc[1]=分, ucrtc[2]=秒 */
void rtc_set(unsigned char *ucrtc);

/* 读取时分秒：ucrtc[0]=时, ucrtc[1]=分, ucrtc[2]=秒 */
void rtc_read(unsigned char *ucrtc);

/* 设置年月日星期：ucrtc[0]=年, ucrtc[1]=月, ucrtc[2]=日, ucrtc[3]=星期 */
void rtc_set_date(unsigned char *ucrtc);

/* 读取年月日星期：ucrtc[0]=年, ucrtc[1]=月, ucrtc[2]=日, ucrtc[3]=星期 */
void rtc_read_date(unsigned char *ucrtc);

/* 设置小时制：mode=0 → 24 小时制；mode=1 → 12 小时制 */
void rtc_set_hour_format(unsigned char mode);

#endif
