#include "Delay.h"

// 空循环延时（不依赖SysTick）
void Delay_us(uint32_t us)
{
    uint32_t i;
    for(; us > 0; us--) {
        for(i = 0; i < 10; i++);
    }
}

void Delay_ms(uint32_t ms)
{
    uint32_t i;
    for(i = 0; i < ms; i++) {
        Delay_us(1000);
    }
}
