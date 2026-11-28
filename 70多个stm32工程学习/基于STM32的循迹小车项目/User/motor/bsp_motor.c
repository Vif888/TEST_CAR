#include "bsp_motor.h"

static void Motor_PWM_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_OCInitTypeDef TIM_OCInitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

	/* PA6/PA7 -> TIM3_CH1/CH2 */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	TIM_TimeBaseStructure.TIM_Period = MOTOR_PWM_ARR;
	TIM_TimeBaseStructure.TIM_Prescaler = 71; /* 72MHz / 72 = 1MHz */
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;

	TIM_OC1Init(TIM3, &TIM_OCInitStructure);
	TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);
	TIM_OC2Init(TIM3, &TIM_OCInitStructure);
	TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);

	TIM_ARRPreloadConfig(TIM3, ENABLE);
	TIM_Cmd(TIM3, ENABLE);
}

void Motor_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

	GPIO_InitStructure.GPIO_Pin = MOTOR_IN1_PIN | MOTOR_IN2_PIN |
	                              MOTOR_IN3_PIN | MOTOR_IN4_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	GPIO_ResetBits(GPIOB, MOTOR_IN1_PIN | MOTOR_IN2_PIN |
	                       MOTOR_IN3_PIN | MOTOR_IN4_PIN);

	Motor_PWM_Init();
	Motor_Stop();
}

/* speed: 0 ~ MOTOR_PWM_ARR */
void Left_Motor(u8 direction, u16 speed)
{
	if (speed > MOTOR_PWM_ARR)
		speed = MOTOR_PWM_ARR;

	if (direction == MOTOR_DIR_FWD)
	{
		GPIO_SetBits(MOTOR_IN1_PORT, MOTOR_IN1_PIN);
		GPIO_ResetBits(MOTOR_IN2_PORT, MOTOR_IN2_PIN);
	}
	else if (direction == MOTOR_DIR_REV)
	{
		GPIO_ResetBits(MOTOR_IN1_PORT, MOTOR_IN1_PIN);
		GPIO_SetBits(MOTOR_IN2_PORT, MOTOR_IN2_PIN);
	}
	else
	{
		GPIO_ResetBits(MOTOR_IN1_PORT, MOTOR_IN1_PIN);
		GPIO_ResetBits(MOTOR_IN2_PORT, MOTOR_IN2_PIN);
		speed = 0;
	}

	TIM_SetCompare1(TIM3, speed);
}

void Right_Motor(u8 direction, u16 speed)
{
	if (speed > MOTOR_PWM_ARR)
		speed = MOTOR_PWM_ARR;

	if (direction == MOTOR_DIR_FWD)
	{
		GPIO_SetBits(MOTOR_IN3_PORT, MOTOR_IN3_PIN);
		GPIO_ResetBits(MOTOR_IN4_PORT, MOTOR_IN4_PIN);
	}
	else if (direction == MOTOR_DIR_REV)
	{
		GPIO_ResetBits(MOTOR_IN3_PORT, MOTOR_IN3_PIN);
		GPIO_SetBits(MOTOR_IN4_PORT, MOTOR_IN4_PIN);
	}
	else
	{
		GPIO_ResetBits(MOTOR_IN3_PORT, MOTOR_IN3_PIN);
		GPIO_ResetBits(MOTOR_IN4_PORT, MOTOR_IN4_PIN);
		speed = 0;
	}

	TIM_SetCompare2(TIM3, speed);
}

void Motor_Stop(void)
{
	Left_Motor(MOTOR_DIR_STOP, 0);
	Right_Motor(MOTOR_DIR_STOP, 0);
}

/* �з����ٶȣ���=ǰ������=���ˣ���ΧԼ -999~999 */
void Motor_SetSpeed(s16 left_speed, s16 right_speed)
{
	u8 left_dir, right_dir;
	u16 left_pwm, right_pwm;

	if (left_speed > 0)
	{
		left_dir = MOTOR_DIR_FWD;
		left_pwm = (u16)left_speed;
	}
	else if (left_speed < 0)
	{
		left_dir = MOTOR_DIR_REV;
		left_pwm = (u16)(-left_speed);
	}
	else
	{
		left_dir = MOTOR_DIR_STOP;
		left_pwm = 0;
	}

	if (right_speed > 0)
	{
		right_dir = MOTOR_DIR_FWD;
		right_pwm = (u16)right_speed;
	}
	else if (right_speed < 0)
	{
		right_dir = MOTOR_DIR_REV;
		right_pwm = (u16)(-right_speed);
	}
	else
	{
		right_dir = MOTOR_DIR_STOP;
		right_pwm = 0;
	}

	Left_Motor(left_dir, left_pwm);
	Right_Motor(right_dir, right_pwm);
}
