#ifndef __BSP_MOTOR_H
#define __BSP_MOTOR_H

#include "stm32f10x.h"

/* L298N 方向脚：左 IN1/IN2，右 IN3/IN4 */
#define MOTOR_IN1_PORT   GPIOB
#define MOTOR_IN1_PIN    GPIO_Pin_14
#define MOTOR_IN2_PORT   GPIOB
#define MOTOR_IN2_PIN    GPIO_Pin_15
#define MOTOR_IN3_PORT   GPIOB
#define MOTOR_IN3_PIN    GPIO_Pin_13
#define MOTOR_IN4_PORT   GPIOB
#define MOTOR_IN4_PIN    GPIO_Pin_12

/* L298N 使能 PWM：ENA=PA6(TIM3_CH1)，ENB=PA7(TIM3_CH2) */
#define MOTOR_PWM_ARR    999   /* PWM 周期：72MHz/(71+1)/(999+1)=1kHz */

#define MOTOR_DIR_STOP   0
#define MOTOR_DIR_FWD    1
#define MOTOR_DIR_REV    2

void Motor_Init(void);
void Left_Motor(u8 direction, u16 speed);
void Right_Motor(u8 direction, u16 speed);
void Motor_Stop(void);
void Motor_SetSpeed(s16 left_speed, s16 right_speed);

#endif /* __BSP_MOTOR_H */
