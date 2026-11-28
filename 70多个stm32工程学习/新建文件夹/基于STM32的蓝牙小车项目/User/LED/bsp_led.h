#ifndef __BSP_LED_H
#define __BSP_LED_H

#include "stm32f10x.h"

/* 蓝板/黑板用户灯：PC13，低电平点亮 */
void LED_GPIO_Config(void);
void Led_On(void);
void Led_Off(void);
void Led_Toggle(void);
void Led_Blink(u8 times, u16 gap_ms);

#endif /* __BSP_LED_H */
