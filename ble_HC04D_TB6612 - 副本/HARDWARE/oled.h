#ifndef __OLED_H
#define __OLED_H

#include "stm32f10x.h"

#define OLED_ADDR   0x78

void OLED_Init(void);
void OLED_Clear(void);
void OLED_ShowChar(uint8_t x, uint8_t y, char ch);
void OLED_ShowString(uint8_t x, uint8_t y, char *str);
void OLED_ShowNum(uint8_t x, uint8_t y, int num);

#endif
