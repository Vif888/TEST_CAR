#include "IR.h"

#define RDATA  GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0)

static volatile uint8_t RmtSta = 0;
static volatile uint16_t Dval;
static volatile uint32_t RmtRec = 0;
static volatile uint8_t RmtCnt = 0;

void Timer_Init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    TIM_ICInitTypeDef TIM_ICInitStructure;
    TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;
    TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;
    TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;
    TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;
    TIM_ICInitStructure.TIM_ICFilter = 0x0;
    TIM_ICInit(TIM2, &TIM_ICInitStructure);
    
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_Period = 0xFFFF;
    TIM_TimeBaseStructure.TIM_Prescaler = 72 - 1;
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
    
    TIM_ITConfig(TIM2, TIM_IT_Update | TIM_IT_CC1, ENABLE);
    NVIC_EnableIRQ(TIM2_IRQn);
    
    TIM_Cmd(TIM2, ENABLE);
}

void IR_Init(void)
{
    Timer_Init();
}

void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET) {//获取红外遥控的值
        if (RmtSta & 0x80) {
            RmtSta &= ~0X10;
            if ((RmtSta & 0X0F) == 0X00)
                RmtSta |= 1 << 6;
            if ((RmtSta & 0X0F) < 14)
                RmtSta++;
            else {
                RmtSta &= ~(1 << 7);
                RmtSta &= 0XF0;
            }
        }
    }
    
    if (TIM_GetITStatus(TIM2, TIM_IT_CC1) != RESET) {
        if (RDATA) {
            TIM_OC1PolarityConfig(TIM2, TIM_ICPolarity_Falling);
            TIM_SetCounter(TIM2, 0);
            RmtSta |= 0X10;
        } else {
            Dval = TIM_GetCapture1(TIM2);
            TIM_OC1PolarityConfig(TIM2, TIM_ICPolarity_Rising);
            if (RmtSta & 0X10) {
                if (RmtSta & 0X80) {
                    if (Dval > 300 && Dval < 800) {
                        RmtRec <<= 1;
                        RmtRec |= 0;
                    } else if (Dval > 1400 && Dval < 1800) {
                        RmtRec <<= 1;
                        RmtRec |= 1;
                    } else if (Dval > 2200 && Dval < 2600) {
                        RmtCnt++;
                        RmtSta &= 0XF0;
                    }
                } else if (Dval > 4200 && Dval < 4700) {
                    RmtSta |= 1 << 7;
                    RmtCnt = 0;
                }
            }
            RmtSta &= ~(1 << 4);
        }
    }
    TIM_ClearITPendingBit(TIM2, TIM_IT_Update | TIM_IT_CC1);
}

uint8_t Remote_Scan(void)
{
    uint8_t sta = 0;
    if (RmtSta & (1 << 6)) {
        sta = (RmtRec >> 8) & 0xFF;
        RmtSta &= ~(1 << 6);
        RmtCnt = 0;
    }
    return sta;

}
