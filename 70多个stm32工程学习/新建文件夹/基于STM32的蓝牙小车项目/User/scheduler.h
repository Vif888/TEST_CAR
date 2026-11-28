#ifndef __SCHEDULER_H
#define __SCHEDULER_H

#include "stm32f10x.h"

void Loop_Init(void);
void Loop_check(void);
void Duty_Loop(void);

#endif /* __SCHEDULER_H */
