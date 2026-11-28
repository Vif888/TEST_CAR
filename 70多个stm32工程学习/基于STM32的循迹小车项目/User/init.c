#include "stm32f10x.h"
#include "init.h"
#include "bsp_motor.h"
#include "bsp_track.h"
#include "bsp_led.h"
#include "bsp_SysTick.h"
#include "scheduler.h"
#include "control.h"

u8 All_Init(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	LED_GPIO_Config();
	/* 上电闪 5 次：能闪说明程序在跑、PC13 灯正常 */
	Led_Blink(5, 150);

	Motor_Init();
	Track_Init();
	Track_Control_Init();

	Loop_Init();
	SysTick_Init();

	return 0;
}
