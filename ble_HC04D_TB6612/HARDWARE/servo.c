#include "servo.h"

static uint16_t current_angle = 90;  // 当前角度

void Servo_Init(void)
{
    // 1. 使能时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_TIM1, ENABLE);
    
    // 2. Configure PA8 for TIM1_CH1 PWM.
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = SERVO_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(SERVO_PORT, &GPIO_InitStructure);
    
    // 3. Configure TIM1_CH1 for 50 Hz servo PWM.
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_Period = 20000 - 1;   // 20ms 周期（50Hz）
    TIM_TimeBaseStructure.TIM_Prescaler = 72 - 1;   // 1us 计数
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(SERVO_TIM, &TIM_TimeBaseStructure);
    
    // 4. 配置 PWM 通道
    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCStructInit(&TIM_OCInitStructure);
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse = 1500;   // 初始 90°
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OC1Init(SERVO_TIM, &TIM_OCInitStructure);
    TIM_OC1PreloadConfig(SERVO_TIM, TIM_OCPreload_Enable);
    
    // 5. 启动定时器
    TIM_ARRPreloadConfig(SERVO_TIM, ENABLE);
    TIM_Cmd(SERVO_TIM, ENABLE);
    TIM_CtrlPWMOutputs(SERVO_TIM, ENABLE);
    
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
    TIM_SetCompare1(SERVO_TIM, pulse);
    
    current_angle = angle;
}

uint16_t Servo_GetAngle(void)
{
    return current_angle;
}
