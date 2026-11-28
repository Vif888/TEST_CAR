#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f10x.h"
#include <stdint.h>
#include <stdbool.h>

// ============ 引脚定义 ============
// 电机A（左轮，IN1:PB12,IN2:PB13,ENA:PA7,OUT1,OUT2）
#define MOTOR_A_PORT        GPIOB
#define MOTOR_A_IN1_PIN     GPIO_Pin_12
#define MOTOR_A_IN2_PIN     GPIO_Pin_13
#define MOTOR_A_ENA_PIN     GPIO_Pin_7   // PA7 - TIM3 CH2

// 电机B（右轮,IN3:PB13,IN4:PB13,ENB:PB0,OUT3,OUT4）
#define MOTOR_B_PORT        GPIOB
#define MOTOR_B_IN3_PIN     GPIO_Pin_14
#define MOTOR_B_IN4_PIN     GPIO_Pin_15
#define MOTOR_B_ENB_PIN     GPIO_Pin_0   // PB0 - TIM3 CH3

// 时钟
#define MOTOR_A_CLK         RCC_APB2Periph_GPIOB
#define MOTOR_B_CLK         RCC_APB2Periph_GPIOB
#define ENA_CLK             RCC_APB2Periph_GPIOA
#define ENB_CLK             RCC_APB2Periph_GPIOB
#define TIM_CLK             RCC_APB1Periph_TIM3

// ============ 电机状态 ============
typedef enum {
    MOTOR_STOP = 0,
    MOTOR_FORWARD,
    MOTOR_BACKWARD,
    MOTOR_BRAKE
} Motor_Direction_t; 

// ============ 函数声明 ============
void Motor_Init(void);
void Motor_A_Control(Motor_Direction_t dir, uint16_t speed);
void Motor_B_Control(Motor_Direction_t dir, uint16_t speed);
void Motor_Stop(void);

// 小车运动
void Car_Forward(uint16_t speed);
void Car_Backward(uint16_t speed);
void Car_Turn_Left(uint16_t speed);
void Car_Turn_Right(uint16_t speed);
void Car_Stay_Left(uint16_t speed);
void Car_Stay_Right(uint16_t speed);
void Car_Stop(void);

#endif

