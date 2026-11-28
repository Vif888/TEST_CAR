#ifndef __IR_H
#define __IR_H

#include "stm32f10x.h"

#define REMOTE_ID  0

// ============ 你的遥控器按键码（最终版）============
#define IR_KEY_UP       0x18    // ▲ 上
#define IR_KEY_DOWN     0x4A    // ▼ 下
#define IR_KEY_LEFT     0x10    // <左
#define IR_KEY_RIGHT    0x5A    // 右>
#define IR_KEY_OK       0x38    // OK

#define IR_KEY_1        0xA2    // 数字1
#define IR_KEY_2        0x62    // 数字2
#define IR_KEY_3        0xE2    // 数字3
#define IR_KEY_4        0x22    // 数字4
#define IR_KEY_5        0x02    // 数字5
#define IR_KEY_6        0xC2    // 数字6
#define IR_KEY_7        0xE0    // 数字7
#define IR_KEY_8        0xA8    // 数字8
#define IR_KEY_9        0x90    // 数字9
#define IR_KEY_0        0x98    // 数字0
#define IR_KEY_STAR     0x68    // *
#define IR_KEY_HASH     0xB0    // #

// 函数声明
void IR_Init(void);
uint8_t Remote_Scan(void);
extern uint8_t g_Mode_Flag;
#endif

