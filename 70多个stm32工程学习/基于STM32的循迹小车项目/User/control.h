#ifndef __CONTROL_H
#define __CONTROL_H

#include "stm32f10x.h"

/* 速度 0~999，偏慢可加大 */
#define TRACK_BASE_SPEED     520
#define TRACK_TURN_SPEED     380
#define TRACK_SHARP_SPEED    360
#define TRACK_SEARCH_SPEED   340

/*
 * 电机转向若反了，改成 1：
 * 左轮前进变后退 -> MOTOR_LEFT_REVERSE 1
 * 右轮前进变后退 -> MOTOR_RIGHT_REVERSE 1
 */
#define MOTOR_LEFT_REVERSE   0
#define MOTOR_RIGHT_REVERSE  0

void Track_Control_Init(void);
void Track_Control_Update(void);

#endif /* __CONTROL_H */
