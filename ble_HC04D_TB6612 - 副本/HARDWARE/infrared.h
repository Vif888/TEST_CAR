#ifndef __INFRARED_H
#define __INFRARED_H

#include "stm32f10x.h"
#include <stdint.h>
#include <stdbool.h>

// ============ 引脚定义 ============
#define IR_PIN          GPIO_Pin_0
#define IR_PORT         GPIOA

// ============ 遥控器按键码 ============
#define IR_KEY_UP       0x18
#define IR_KEY_DOWN     0x52
#define IR_KEY_LEFT     0x08
#define IR_KEY_RIGHT    0x5A
#define IR_KEY_OK       0x1C
#define IR_KEY_STAR     0x16
#define IR_KEY_HASH     0x19
#define IR_KEY_0        0x0D
#define IR_KEY_1        0x0C
#define IR_KEY_2        0x18
#define IR_KEY_3        0x5E
#define IR_KEY_4        0x08
#define IR_KEY_5        0x1C
#define IR_KEY_6        0x5A
#define IR_KEY_7        0x42
#define IR_KEY_8        0x52
#define IR_KEY_9        0x4A

// ============ 函数声明 ============
void IR_Init(void);
void IR_Timer_Init(void);
uint8_t IR_GetKey(void);
bool IR_IsPressed(void);

#endif
