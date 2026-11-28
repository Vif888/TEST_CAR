#include "motor.h"
#include "sys.h"
#include "stm32f10x_tim.h"

// 电机PWM口初始化函数
void Motor_PWM_Init(u16 arr, u16 psc, u16 arr2, u16 psc2) {
    GPIO_InitTypeDef GPIO_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure;
    
    // 使能定时器4时钟，用于产生PWM信号
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
    
    // 配置GPIOB.7为复用推挽输出，用于输出左电机PWM信号
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    // 定时器4初始化，用于左电机PWM
    TIM_TimeBaseStructure.TIM_Period = arr;
    TIM_TimeBaseStructure.TIM_Prescaler = psc;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);
    
    // 定时器4通道2配置为PWM模式，用于左电机
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStructure.TIM_Pulse = 0;
    TIM_OC2Init(TIM4, &TIM_OCInitStructure);
    TIM_OC2PreloadConfig(TIM4, TIM_OCPreload_Enable);
    TIM_Cmd(TIM4, ENABLE);
    
    // 配置GPIOB.6为复用推挽输出，用于输出右电机PWM信号
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    // 定时器4初始化，用于右电机PWM
    TIM_TimeBaseStructure.TIM_Period = arr2;
    TIM_TimeBaseStructure.TIM_Prescaler = psc2;
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);
    
    // 定时器4通道1配置为PWM模式，用于右电机
    TIM_OCInitStructure.TIM_Pulse = 0;
    TIM_OC1Init(TIM4, &TIM_OCInitStructure);
    TIM_OC1PreloadConfig(TIM4, TIM_OCPreload_Enable);
    TIM_Cmd(TIM4, ENABLE);
}

// 定义电机控制宏
#define LeftMotor_Go() { GPIO_SetBits(Motor_Port, Left_MotoA_Pin); GPIO_ResetBits(Motor_Port, Left_MotoB_Pin); }
#define LeftMotor_Back() { GPIO_ResetBits(Motor_Port, Left_MotoA_Pin); GPIO_SetBits(Motor_Port, Left_MotoB_Pin); }
#define LeftMotor_Stop() { GPIO_ResetBits(Motor_Port, Left_MotoA_Pin | Left_MotoB_Pin); }
#define RightMotor_Go() { GPIO_SetBits(Motor_Port, Right_MotoA_Pin); GPIO_ResetBits(Motor_Port, Right_MotoB_Pin); }
#define RightMotor_Back() { GPIO_ResetBits(Motor_Port, Right_MotoA_Pin); GPIO_SetBits(Motor_Port, Right_MotoB_Pin); }
#define RightMotor_Stop() { GPIO_ResetBits(Motor_Port, Right_MotoA_Pin | Right_MotoB_Pin); }

// 定义PWM控制宏
#define LeftMotorPWM(Speed) TIM_SetCompare2(TIM4, Speed)
#define RightMotorPWM(Speed) TIM_SetCompare1(TIM4, Speed)

// 小车前进函数
void Car_Run(int Speed) {
    LeftMotor_Go();
    RightMotor_Go();
    LeftMotorPWM(Speed);
    RightMotorPWM(Speed);
}

// 小车后退函数
void Car_Back(int Speed) {
    LeftMotor_Back();
    RightMotor_Back();
    LeftMotorPWM(Speed);
    RightMotorPWM(Speed);
}

// 小车右转函数
void Car_Right(int Speed) {
    LeftMotor_Stop();
    RightMotor_Go();
    LeftMotorPWM(0);
    RightMotorPWM(Speed);
}

// 小车左转函数
void Car_Left(int Speed) {
    LeftMotor_Go();
    RightMotor_Stop();
    LeftMotorPWM(Speed);
    RightMotorPWM(0);
}

// 小车停止函数
void Car_Stop(void) {
    LeftMotor_Stop();
    RightMotor_Stop();
    LeftMotorPWM(0);
    RightMotorPWM(0);
}

// 小车右旋函数
void Car_SpinRight(int LeftSpeed, int RightSpeed) {
    LeftMotor_Back();
    RightMotor_Go();
    LeftMotorPWM(LeftSpeed);
    RightMotorPWM(RightSpeed);
}

// 小车左旋函数
void Car_SpinLeft(int LeftSpeed, int RightSpeed) {
    LeftMotor_Go();
    RightMotor_Back();
    LeftMotorPWM(LeftSpeed);
    RightMotorPWM(RightSpeed);
}