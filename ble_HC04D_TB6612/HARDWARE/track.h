#ifndef __TRACK_H
#define __TRACK_H

#include "stm32f10x.h"
#include <stdbool.h>
#include <stdint.h>

// ============ 引脚定义 ============
// 左传感器 → PA1
#define TRACK_LEFT_PIN      GPIO_Pin_1
#define TRACK_LEFT_PORT     GPIOA

// 中间传感器 → PA2
#define TRACK_MID_PIN       GPIO_Pin_2
#define TRACK_MID_PORT      GPIOA

// 右传感器 → PA3
#define TRACK_RIGHT_PIN     GPIO_Pin_3
#define TRACK_RIGHT_PORT    GPIOA

// ============ 操作宏 ============
#define TRACK_LEFT_IS_BLACK()   (GPIO_ReadInputDataBit(TRACK_LEFT_PORT, TRACK_LEFT_PIN) == 0)
#define TRACK_MID_IS_BLACK()    (GPIO_ReadInputDataBit(TRACK_MID_PORT, TRACK_MID_PIN) == 0)
#define TRACK_RIGHT_IS_BLACK()  (GPIO_ReadInputDataBit(TRACK_RIGHT_PORT, TRACK_RIGHT_PIN) == 0)

// ============ 函数声明 ============
void Track_Init(void);
bool Track_Left_IsBlack(void);
bool Track_Mid_IsBlack(void);
bool Track_Right_IsBlack(void);
uint8_t Track_Read_Status(void);  // 返回 0~7
void Track_FollowStep(uint16_t speed);

#endif

