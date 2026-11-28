#ifndef __BLUETOOTH_H
#define __BLUETOOTH_H

#include "stm32f10x.h"

void USART1_Init(void);
uint8_t Bluetooth_ReadCommand(uint8_t *command);
uint8_t Bluetooth_CommandOverflowed(void);
#endif
