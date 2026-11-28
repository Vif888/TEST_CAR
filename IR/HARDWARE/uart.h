#ifndef __UART_H
#define __UART_H

#include "stm32f10x.h"
#include <stdio.h>

void UART_Init(void);
void UART_SendChar(char ch);
void UART_SendString(char *str);
void UART_SendHex(uint8_t value);
void UART_SendNum(uint32_t num);

#endif
