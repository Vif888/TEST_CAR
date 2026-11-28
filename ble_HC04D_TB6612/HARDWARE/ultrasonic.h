#ifndef __ULTRASONIC_H
#define __ULTRASONIC_H

#include "stm32f10x.h"
#include <stdbool.h>

// ============ 引脚定义 ============
#define TRIG_PIN        GPIO_Pin_6
#define TRIG_PORT       GPIOA

#define ECHO_PIN        GPIO_Pin_6
#define ECHO_PORT       GPIOB

#define TRIG_CLK        RCC_APB2Periph_GPIOA
#define ECHO_CLK        RCC_APB2Periph_GPIOB

#define TRIG_HIGH()     GPIO_SetBits(TRIG_PORT, TRIG_PIN)
#define TRIG_LOW()      GPIO_ResetBits(TRIG_PORT, TRIG_PIN)
#define ECHO_READ()     GPIO_ReadInputDataBit(ECHO_PORT, ECHO_PIN)

// ============ 函数声明 ============
void Ultrasonic_Init(void);
void Ultrasonic_Trigger(void);
float Ultrasonic_GetDistance(void);
bool Ultrasonic_IsReady(void);
void TIM4_IRQHandler(void);

#endif

