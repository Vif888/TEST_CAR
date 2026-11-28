#ifndef __BSP_TRACK_H
#define __BSP_TRACK_H

#include "stm32f10x.h"

/* 3路 TCRT5000：左 PA1，中 PA2，右 PA3 */
#define TRACK_LEFT_PORT    GPIOA
#define TRACK_LEFT_PIN     GPIO_Pin_1
#define TRACK_MID_PORT     GPIOA
#define TRACK_MID_PIN      GPIO_Pin_2
#define TRACK_RIGHT_PORT   GPIOA
#define TRACK_RIGHT_PIN    GPIO_Pin_3

/*
 * 黑线判定（TCRT5000 DO）：
 * 0 = 低电平=黑线（很常见）
 * 1 = 高电平=黑线
 * 上电后灯应闪；用手挡中间探头，灯应变常亮。不变就改这个值。
 */
#define TRACK_ON_LINE      0

typedef struct
{
	u8 left;
	u8 mid;
	u8 right;
} TrackSensor_t;

void Track_Init(void);
void Track_Read(TrackSensor_t *sensor);
u8 Track_GetRaw(void); /* bit2=左 bit1=中 bit0=右，原始电平 0/1 */

#endif /* __BSP_TRACK_H */
