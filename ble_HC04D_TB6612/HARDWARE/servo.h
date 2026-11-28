#ifndef __SERVO_H
#define __SERVO_H

#include "stm32f10x.h"

// ============ 舵机引脚定义 ============
#define SERVO_PIN           GPIO_Pin_8
#define SERVO_PORT          GPIOA
#define SERVO_TIM           TIM1
#define SERVO_CH            TIM_Channel_1

// ============ 函数声明 ============
void Servo_Init(void);
void Servo_SetAngle(uint16_t angle);  // 0~180度
uint16_t Servo_GetAngle(void);

#endif
