#include "track.h"

void Track_Init(void)
{
    // 1. 使能 GPIOA 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // 2. 配置 PA1、PA2、PA3 为浮空输入
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Pin = TRACK_LEFT_PIN | TRACK_MID_PIN | TRACK_RIGHT_PIN;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

bool Track_Left_IsBlack(void)
{
    return TRACK_LEFT_IS_BLACK();
}

bool Track_Mid_IsBlack(void)
{
    return TRACK_MID_IS_BLACK();
}

bool Track_Right_IsBlack(void)
{
    return TRACK_RIGHT_IS_BLACK();
}

uint8_t Track_Read_Status(void)
{
    uint8_t status = 0;
    if(TRACK_LEFT_IS_BLACK())  status |= 0x01;  // bit0: 左
    if(TRACK_MID_IS_BLACK())   status |= 0x02;  // bit1: 中
    if(TRACK_RIGHT_IS_BLACK()) status |= 0x04;  // bit2: 右
    return status;
}
