#include "bluetooth.h"

#define RX_BUFFER_SIZE 32

static volatile uint8_t rx_buffer[RX_BUFFER_SIZE];
static volatile uint8_t rx_head = 0;
static volatile uint8_t rx_tail = 0;
static volatile uint8_t rx_overflow = 0;

uint8_t Bluetooth_ReadCommand(uint8_t *command)
{
    uint8_t tail = rx_tail;

    if (tail == rx_head)
    {
        return 0;
    }

    *command = rx_buffer[tail];
    rx_tail = (tail + 1) & (RX_BUFFER_SIZE - 1);
    return 1;
}

uint8_t Bluetooth_CommandOverflowed(void)
{
    uint8_t overflowed = rx_overflow;

    if (overflowed)
    {
        rx_tail = rx_head;
        rx_overflow = 0;
    }

    return overflowed;
}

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
        uint8_t command = (uint8_t)USART_ReceiveData(USART1);
        uint8_t next = (rx_head + 1) & (RX_BUFFER_SIZE - 1);

        if (next != rx_tail)
        {
            rx_buffer[rx_head] = command;
            rx_head = next;
        }
        else
        {
            rx_overflow = 1;
        }
    }
}
