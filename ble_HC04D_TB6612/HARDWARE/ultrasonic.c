#include "ultrasonic.h"
#include "Delay.h"

static volatile uint16_t pulse_start = 0;
static volatile uint16_t pulse_end = 0;
static volatile bool pulse_ready = false;
static volatile uint8_t waiting_for_fall = 0;
static volatile uint8_t capture_timeout_ticks = 0;

void Ultrasonic_Init(void)
{
    // 1. 使能GPIO时钟
    RCC_APB2PeriphClockCmd(TRIG_CLK | ECHO_CLK, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // 2. TRIG引脚（推挽输出）
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Pin = TRIG_PIN;
    GPIO_Init(TRIG_PORT, &GPIO_InitStructure);
    TRIG_LOW();
    
    // 3. ECHO引脚（浮空输入）
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Pin = ECHO_PIN;
    GPIO_Init(ECHO_PORT, &GPIO_InitStructure);
    
    // 4. 使能TIM4时钟（用于测量脉冲宽度）
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
    
    // 5. 配置TIM4_CH1 (PB6) 为输入捕获
    TIM_ICInitTypeDef TIM_ICInitStructure;
    TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;
    TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;
    TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;
    TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;
    TIM_ICInitStructure.TIM_ICFilter = 0x0;
    TIM_ICInit(TIM4, &TIM_ICInitStructure);
    TIM_OC1PolarityConfig(TIM4, TIM_ICPolarity_Rising);
    
    // 6. 配置TIM4基础参数（1us计数）
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_Period = 0xFFFF;
    TIM_TimeBaseStructure.TIM_Prescaler = 72 - 1;  // 72MHz/72 = 1MHz (1us)
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);
    
    // 7. 使能中断
    TIM_ITConfig(TIM4, TIM_IT_CC1 | TIM_IT_Update, ENABLE);
    NVIC_EnableIRQ(TIM4_IRQn);
    
    // 8. 启动定时器
    TIM_Cmd(TIM4, ENABLE);
}

void Ultrasonic_Trigger(void)
{
    pulse_ready = false;
    waiting_for_fall = 0;
    capture_timeout_ticks = 0;
    TIM_SetCounter(TIM4, 0);
    TIM_ClearITPendingBit(TIM4, TIM_IT_CC1 | TIM_IT_Update);
    
    TRIG_HIGH();
    Delay_us(20);
    TRIG_LOW();
}

float Ultrasonic_GetDistance(void)
{
    if(pulse_ready) {
        uint16_t pulse_width = (uint16_t)(pulse_end - pulse_start);
        return pulse_width * 0.017f;
    }
    return -1.0f;
}

bool Ultrasonic_IsReady(void)
{
    return pulse_ready;
}

// TIM4中断处理
void TIM4_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM4, TIM_IT_CC1) != RESET) {
        uint16_t capture = TIM_GetCapture1(TIM4);

        if(!waiting_for_fall) {
            pulse_start = capture;
            waiting_for_fall = 1;
            capture_timeout_ticks = 0;
            TIM_OC1PolarityConfig(TIM4, TIM_ICPolarity_Falling);
        } else {
            pulse_end = capture;
            pulse_ready = true;
            waiting_for_fall = 0;
            TIM_OC1PolarityConfig(TIM4, TIM_ICPolarity_Rising);
        }
        TIM_ClearITPendingBit(TIM4, TIM_IT_CC1);
    }
    
    if(TIM_GetITStatus(TIM4, TIM_IT_Update) != RESET) {
        if (waiting_for_fall && ++capture_timeout_ticks >= 2)
        {
            waiting_for_fall = 0;
            TIM_OC1PolarityConfig(TIM4, TIM_ICPolarity_Rising);
        }
        TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
    }
}
