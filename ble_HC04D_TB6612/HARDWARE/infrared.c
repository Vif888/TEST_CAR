#include "infrared.h"
#include "Delay.h"

static volatile uint8_t ir_key = 0;

void IR_Init(void)
{
    // 1. 使能GPIOA和AFIO时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Pin = IR_PIN;
    GPIO_Init(IR_PORT, &GPIO_InitStructure);
    
    // 2. 配置外部中断 EXTI0（PA0）
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource0);
    
    EXTI_InitTypeDef EXTI_InitStructure;
    EXTI_InitStructure.EXTI_Line = EXTI_Line0;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);
    
    // 3. 配置中断优先级
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = EXTI0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    ir_key = 0;
}

void IR_Timer_Init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_Period = 0xFFFF;
    TIM_TimeBaseStructure.TIM_Prescaler = 72 - 1;
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
    
    TIM_Cmd(TIM2, ENABLE);
}

uint8_t IR_GetKey(void)
{
    uint8_t temp = ir_key;
    ir_key = 0;
    return temp;
}

bool IR_IsPressed(void)
{
    return (ir_key != 0);
}

// 外部中断0处理（红外解码）
void EXTI0_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line0) != RESET) {
        static uint32_t time = 0;
        static uint8_t bit_count = 0;
        static uint32_t ir_data = 0;
        static uint8_t start_flag = 0;
        
        uint32_t current_time = TIM_GetCounter(TIM2);
        uint32_t pulse_width = 0;
        
        if(time != 0) {
            if(current_time > time) pulse_width = current_time - time;
            else pulse_width = (0xFFFF - time) + current_time;
        }
        time = current_time;
        
        // 起始码检测
        if(pulse_width > 8000 && pulse_width < 10000) {
            start_flag = 1;
            bit_count = 0;
            ir_data = 0;
        } else if(pulse_width > 4000 && pulse_width < 5000 && start_flag == 1) {
            start_flag = 2;
            bit_count = 0;
        } else if(start_flag == 2 && bit_count < 32) {
            if(pulse_width > 1000 && pulse_width < 2000) {
                ir_data |= (1 << (31 - bit_count));
            }
            bit_count++;
            
            if(bit_count == 32) {
                uint8_t addr = (ir_data >> 24) & 0xFF;
                uint8_t addr_inv = (ir_data >> 16) & 0xFF;
                uint8_t cmd = (ir_data >> 8) & 0xFF;
                uint8_t cmd_inv = ir_data & 0xFF;
                
                if((addr == (uint8_t)~addr_inv) && (cmd == (uint8_t)~cmd_inv)) {
                    ir_key = cmd;
                }
                start_flag = 0;
                bit_count = 0;
            }
        } else {
            start_flag = 0;
            bit_count = 0;
        }
        
        EXTI_ClearITPendingBit(EXTI_Line0);
    }
}