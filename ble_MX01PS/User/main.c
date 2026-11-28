#include "stm32f10x.h"
#include "motor.h"
#include "uart.h"        // ← 新增代替emm，IR.h
#include "Delay.h"

int main(void)
{
    SystemInit();
    Motor_Init();
    USART1_Init();       // ← 新增，替代 IR_Init()
    Delay_ms(500);
    
    while(1)
    {
        // 所有控制都在 USART1_IRQHandler 里完成
        // 主循环可以空着，或者放其他任务
    }
}
