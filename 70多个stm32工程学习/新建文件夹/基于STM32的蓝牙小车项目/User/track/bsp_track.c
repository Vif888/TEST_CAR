#include "bsp_track.h"

void Track_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	/* 浮空输入，避免和模块板上拉冲突 */
	GPIO_InitStructure.GPIO_Pin = TRACK_LEFT_PIN | TRACK_MID_PIN | TRACK_RIGHT_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}

u8 Track_GetRaw(void)
{
	u8 raw = 0;

	if (GPIO_ReadInputDataBit(TRACK_LEFT_PORT, TRACK_LEFT_PIN))
		raw |= 0x04;
	if (GPIO_ReadInputDataBit(TRACK_MID_PORT, TRACK_MID_PIN))
		raw |= 0x02;
	if (GPIO_ReadInputDataBit(TRACK_RIGHT_PORT, TRACK_RIGHT_PIN))
		raw |= 0x01;

	return raw;
}

void Track_Read(TrackSensor_t *sensor)
{
	u8 raw_l = GPIO_ReadInputDataBit(TRACK_LEFT_PORT, TRACK_LEFT_PIN);
	u8 raw_m = GPIO_ReadInputDataBit(TRACK_MID_PORT, TRACK_MID_PIN);
	u8 raw_r = GPIO_ReadInputDataBit(TRACK_RIGHT_PORT, TRACK_RIGHT_PIN);

	sensor->left  = (raw_l == TRACK_ON_LINE) ? 1 : 0;
	sensor->mid   = (raw_m == TRACK_ON_LINE) ? 1 : 0;
	sensor->right = (raw_r == TRACK_ON_LINE) ? 1 : 0;
}
