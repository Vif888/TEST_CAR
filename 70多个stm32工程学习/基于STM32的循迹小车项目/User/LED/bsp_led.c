#include "bsp_led.h"

void LED_GPIO_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);

	Led_Off();
}

void Led_On(void)
{
	GPIO_ResetBits(GPIOC, GPIO_Pin_13); /* PC13 µÕµÁ∆Ω¡¡ */
}

void Led_Off(void)
{
	GPIO_SetBits(GPIOC, GPIO_Pin_13);
}

void Led_Toggle(void)
{
	if (GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_13))
		Led_On();
	else
		Led_Off();
}

void Led_Blink(u8 times, u16 gap_ms)
{
	u8 i;
	volatile u32 n;

	for (i = 0; i < times; i++)
	{
		Led_On();
		for (n = 0; n < (u32)gap_ms * 8000; n++)
			;
		Led_Off();
		for (n = 0; n < (u32)gap_ms * 8000; n++)
			;
	}
}
