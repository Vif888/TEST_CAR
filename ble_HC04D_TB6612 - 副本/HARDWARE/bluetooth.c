#include "bluetooth.h"
#include "motor.h"
#include "oled.h"

void USART1_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = 9600;       // HC-04 默认 9600的波特率
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART1, &USART_InitStructure);
    
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
    USART_Cmd(USART1, ENABLE);
    
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

// 串口中断服务函数
void USART1_IRQHandler(void)
{    
    if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        uint8_t cmd = USART_ReceiveData(USART1);
		
        // 和红外的 switch 一样，只是把键值换成字符
        switch(cmd)
        {
            case 'F': Car_Forward(800);
								OLED_Clear();
                OLED_ShowString(0, 0, "Forward");
                OLED_ShowString(0, 2, ">>>"); break;   // 前进
            case 'B': Car_Backward(800);
								OLED_Clear();
                OLED_ShowString(0, 0, "Backward");
                OLED_ShowString(0, 2, "<<<");break;  // 后退
            case 'L': Car_Turn_Left(600); 
								OLED_Clear();
                OLED_ShowString(0, 0, "Turn Left");
                OLED_ShowString(0, 2, "<--");break;// 左转
            case 'R': Car_Turn_Right(600); 
								OLED_Clear();
                OLED_ShowString(0, 0, "Turn Right");
                OLED_ShowString(0, 2, ">--");break;// 右转
					  case 'J': Car_Stay_Left(600); 
								OLED_Clear();
                OLED_ShowString(0, 0, " Left");
                OLED_ShowString(0, 2, "<<");break;// 左旋
            case 'K': Car_Stay_Right(600); 
								OLED_Clear();
                OLED_ShowString(0, 0, " Right");
                OLED_ShowString(0, 2, ">>");break;// 右旋
            case 'S': Car_Stop(); 
								OLED_Clear();
                OLED_ShowString(0, 0, "Stop");
                OLED_ShowString(0, 2, "||");break;         // 停止
					
            default: break;
        }
    }
}
