#include "bluetooth.h"
#include "delay.h"
#include "stm32f10x.h"
#include "motor.h"

// 定义全局变量，用于存储从USART2接收到的数据
extern u8 flag; 

/**
 * @brief 初始化串口2用于蓝牙通信
 * @param 无
 * @retval 无
 */
void My_USART2_Init(void) {
    GPIO_InitTypeDef GPIO_InitStrue;
    USART_InitTypeDef USART_InitStrue;
    NVIC_InitTypeDef NVIC_InitStrue;

    // 使能GPIOA端口和USART2端口时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

    // 配置USART2的TX引脚(GPIOA.2)为复用推挽输出
    GPIO_InitStrue.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStrue.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStrue.GPIO_Speed = GPIO_Speed_10MHz;
    GPIO_Init(GPIOA, &GPIO_InitStrue);

    // 配置USART2的RX引脚(GPIOA.3)为浮空输入
    GPIO_InitStrue.GPIO_Pin = GPIO_Pin_3;
    GPIO_Init(GPIOA, &GPIO_InitStrue);

    // 初始化USART2，设置波特率等参数
    USART_InitStrue.USART_BaudRate = 9600;
    USART_InitStrue.USART_WordLength = USART_WordLength_8b;
    USART_InitStrue.USART_StopBits = USART_StopBits_1;
    USART_InitStrue.USART_Parity = USART_Parity_No;
    USART_InitStrue.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStrue.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART2, &USART_InitStrue);

    // 使能USART2接收中断
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);
    USART_Cmd(USART2, ENABLE); // 使能USART2

    // 配置NVIC，设置USART2中断优先级
    NVIC_InitStrue.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStrue.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStrue.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStrue.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStrue);
}

/**
 * @brief USART2中断服务函数
 * @param 无
 * @retval 无
 */
void USART2_IRQHandler(void) {
    if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET) {
			  u8 data;
        USART_ClearITPendingBit(USART2, USART_IT_RXNE); // 清除中断标志
        data = (u8)USART_ReceiveData(USART2); // 读取接收到的数据
        // 根据接收到的数据设置flag的值
        switch (data) {
            case '0': flag = 0; break;
            case '1': flag = 1; break;
            case '2': flag = 2; break;
            case '3': flag = 3; break;
            case '4': flag = 4; break;
            case '5': flag = 5; break;
            case '6': flag = 6; break;
            default: break;
        }
    }
}

/**
 * @brief 蓝牙控制应用函数
 * @param 无
 * @retval 无
 */
void App_Bluetooth(void) 
{
    while (1) {
        switch (flag) {
            case 0: Car_Run(7200); break;
            case 1: Car_Back(7200); break;
            case 2: Car_Right(7200); break;
            case 3: Car_Left(7200); break;
            case 4: Car_SpinRight(7200, 0); break;
            case 5: Car_SpinLeft(7200, 7200); break;
            case 6: Car_Stop(); break;
            default: break;
        }
    }
}