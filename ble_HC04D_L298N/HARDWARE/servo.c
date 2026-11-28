#include "servo.h"

static uint16_t current_angle = 90;  // 当前角度

void Servo_Init(void)
{
    // 1. 使能时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    
    // 2. 配置 PA6 为复用推挽
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = SERVO_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(SERVO_PORT, &GPIO_InitStructure);
    
    // 3. 配置 TIM3_CH1 为 PWM 模式
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_Period = 20000 - 1;   // 20ms 周期（50Hz）
    TIM_TimeBaseStructure.TIM_Prescaler = 72 - 1;   // 1us 计数
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);
    
    // 4. 配置 PWM 通道
    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse = 1500;   // 初始 90°
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OC1Init(TIM3, &TIM_OCInitStructure);
    TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);
    
    // 5. 启动定时器
    TIM_ARRPreloadConfig(TIM3, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
    
    // 6. 默认 90°
    Servo_SetAngle(90);
}

void Servo_SetAngle(uint16_t angle)
{
    // 限制角度 0~180
    if(angle > 180) angle = 180;
    
    // 0° → 500us, 180° → 2500us
    // 公式：pulse = 500 + (angle / 180) * 2000
    uint16_t pulse = 500 + (angle * 2000 / 180);
    TIM_SetCompare1(TIM3, pulse);
    
    current_angle = angle;
}

uint16_t Servo_GetAngle(void)
{
    return current_angle;
}