#include "motor.h"
#include "Delay.h"

void Motor_Init(void)
{
    // 1. 使能所有相关时钟
    RCC_APB2PeriphClockCmd(MOTOR_A_CLK | MOTOR_B_CLK | ENA_CLK | ENB_CLK, ENABLE);
    RCC_APB1PeriphClockCmd(TIM_CLK, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // ===== 2. 配置控制引脚 =====
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Pin = MOTOR_A_IN1_PIN | MOTOR_A_IN2_PIN |
                                   MOTOR_B_IN3_PIN | MOTOR_B_IN4_PIN;
    GPIO_Init(MOTOR_A_PORT, &GPIO_InitStructure);
    
    // ===== 3. 配置PWM引脚 =====
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    
    GPIO_InitStructure.GPIO_Pin = MOTOR_A_ENA_PIN;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    GPIO_InitStructure.GPIO_Pin = MOTOR_B_ENB_PIN;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    // ===== 4. 配置TIM3为PWM模式 =====
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_Period = 1000 - 1;
    TIM_TimeBaseStructure.TIM_Prescaler = 3 - 1;   // 24kHz，消除噪音
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);
    
    // ===== 5. 配置PWM通道 =====
    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse = 0;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    
    TIM_OC2Init(TIM3, &TIM_OCInitStructure);
    TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
    
    TIM_OC3Init(TIM3, &TIM_OCInitStructure);
    TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);
    
    // ===== 6. 使能TIM3 =====
    TIM_ARRPreloadConfig(TIM3, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
    
    // ===== 7. 初始停止 =====
    Motor_Stop();
}

void Motor_A_Control(Motor_Direction_t dir, uint16_t speed)
{
    if(speed > 1000) speed = 1000;
    TIM_SetCompare2(TIM3, speed);
    
    switch(dir) {
        case MOTOR_FORWARD:
            GPIO_SetBits(MOTOR_A_PORT, MOTOR_A_IN1_PIN);
            GPIO_ResetBits(MOTOR_A_PORT, MOTOR_A_IN2_PIN);
            break;
        case MOTOR_BACKWARD:
            GPIO_ResetBits(MOTOR_A_PORT, MOTOR_A_IN1_PIN);
            GPIO_SetBits(MOTOR_A_PORT, MOTOR_A_IN2_PIN);
            break;
        case MOTOR_BRAKE:
            GPIO_SetBits(MOTOR_A_PORT, MOTOR_A_IN1_PIN);
            GPIO_SetBits(MOTOR_A_PORT, MOTOR_A_IN2_PIN);
            TIM_SetCompare2(TIM3, 0);
            break;
        case MOTOR_STOP:
        default:
            GPIO_ResetBits(MOTOR_A_PORT, MOTOR_A_IN1_PIN);
            GPIO_ResetBits(MOTOR_A_PORT, MOTOR_A_IN2_PIN);
            TIM_SetCompare2(TIM3, 0);
            break;
    }
}

void Motor_B_Control(Motor_Direction_t dir, uint16_t speed)
{
    if(speed > 1000) speed = 1000;
    TIM_SetCompare3(TIM3, speed);
    
    switch(dir) {
        case MOTOR_FORWARD:
            GPIO_SetBits(MOTOR_B_PORT, MOTOR_B_IN3_PIN);
            GPIO_ResetBits(MOTOR_B_PORT, MOTOR_B_IN4_PIN);
            break;
        case MOTOR_BACKWARD:
            GPIO_ResetBits(MOTOR_B_PORT, MOTOR_B_IN3_PIN);
            GPIO_SetBits(MOTOR_B_PORT, MOTOR_B_IN4_PIN);
            break;
        case MOTOR_BRAKE:
            GPIO_SetBits(MOTOR_B_PORT, MOTOR_B_IN3_PIN);
            GPIO_SetBits(MOTOR_B_PORT, MOTOR_B_IN4_PIN);
            TIM_SetCompare3(TIM3, 0);
            break;
        case MOTOR_STOP:
        default:
            GPIO_ResetBits(MOTOR_B_PORT, MOTOR_B_IN3_PIN);
            GPIO_ResetBits(MOTOR_B_PORT, MOTOR_B_IN4_PIN);
            TIM_SetCompare3(TIM3, 0);
            break;
    }
}

void Motor_Stop(void)
{
    Motor_A_Control(MOTOR_STOP, 0);
    Motor_B_Control(MOTOR_STOP, 0);
}

// ============ 小车运动 ============
void Car_Forward(uint16_t speed)
{
    Motor_A_Control(MOTOR_FORWARD, speed);
    Motor_B_Control(MOTOR_FORWARD, speed);
}

void Car_Backward(uint16_t speed)
{
    Motor_A_Control(MOTOR_BACKWARD, speed);
    Motor_B_Control(MOTOR_BACKWARD, speed);
}

// ============ 转向函数 ============

void Car_Turn_Left(uint16_t speed)
{
     // 右轮前进
        Motor_A_Control(MOTOR_FORWARD, 400);
        Delay_ms(820);
        Motor_A_Control(MOTOR_STOP, 0);
				Delay_ms(20);
	      Motor_A_Control(MOTOR_FORWARD, 800);
				Motor_B_Control(MOTOR_FORWARD, 800);
}


void Car_Turn_Right(uint16_t speed)
{
   // 右轮前进
        Motor_B_Control(MOTOR_FORWARD, 400);
        Delay_ms(820);
        Motor_B_Control(MOTOR_STOP, 0);
	      Delay_ms(20);
	      Motor_A_Control(MOTOR_FORWARD, 800);
				Motor_B_Control(MOTOR_FORWARD, 800);

}
// 原地左转（左轮前进，左轮不动）
void Car_Stay_Left(uint16_t speed)
{
     // 右轮
        Motor_A_Control(MOTOR_FORWARD, 400);
				Motor_B_Control(MOTOR_STOP, 0);
        
				
}

// 原地右转（右轮前进，左轮不动）
void Car_Stay_Right(uint16_t speed)
{
   // 右轮
        Motor_B_Control(MOTOR_FORWARD, 400);
	      Motor_A_Control(MOTOR_STOP, 0);
             
}

void Car_Stop(void)
{
    Motor_Stop();
}
