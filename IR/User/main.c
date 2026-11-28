#include "stm32f10x.h"
#include "motor.h"
#include "ir.h"
#include "Delay.h"

int main(void)
{
    SystemInit();
    Motor_Init();
    IR_Init();
    Delay_ms(500);
    
    uint8_t key;
    
    while(1)
    {
        key = Remote_Scan();
        
        switch(key) {
            case IR_KEY_UP:      // ¡ø Ç°½ø
                Car_Forward(800);
                break;
                
            case IR_KEY_DOWN:    // ¨‹ ºóÍË
                Car_Backward(800);
                break;
                
            case IR_KEY_LEFT:    // ? ×ó×ª
                Car_Turn_Left(600);
                break;
                
            case IR_KEY_RIGHT:   // ? ÓÒ×ª
                Car_Turn_Right(600);
                break;
                
            case IR_KEY_OK:      // OK Í£Ö¹
                Car_Stop();
                break;
                
            default:
                break;
        }
        
        Delay_ms(20);
    }
}
//#include "stm32f10x.h"
//#include "ultrasonic.h"
//#include "uart.h"
//#include "Delay.h"
//#include <stdio.h>

//int main(void)
//{
//    SystemInit();
//    UART_Init();
//    Ultrasonic_Init();
//    Delay_ms(500);
//    
//    float distance;
//    char buffer[64];
//    
//    UART_SendString("\r\n================================\r\n");
//    UART_SendString("  ³¬Éù²¨²â¾à²âÊÔ£¨ÂÖÑ¯°æ£©\r\n");
//    UART_SendString("================================\r\n\r\n");
//    
//    while(1)
//    {
//        distance = Ultrasonic_GetDistance();
//        
//        if(distance > 0 && distance < 400) {
//            sprintf(buffer, "¾àÀë: %.1f cm\r\n", distance);
//            UART_SendString(buffer);
//        } else {
//            UART_SendString("²â¾àÊ§°Ü\r\n");
//        }
//        
//        Delay_ms(500);
//    }
//}
//#include "stm32f10x.h"
//#include "ultrasonic.h"
//#include "uart.h"
//#include "Delay.h"
//#include <stdio.h>

//int main(void)
//{
//    SystemInit();
//    UART_Init();
//    Ultrasonic_Init();
//    Delay_ms(500);
//    
//    float distance;
//    char buffer[64];
//    
//    UART_SendString("\r\n================================\r\n");
//    UART_SendString("  ³¬Éù²¨²â¾à²âÊÔ (TIM4²¶»ñ)\r\n");
//    UART_SendString("================================\r\n\r\n");
//    
//    while(1)
//    {
//        Ultrasonic_Trigger();
//        Delay_ms(60);
//        
//        if(Ultrasonic_IsReady()) {
//            distance = Ultrasonic_GetDistance();
//            
//            if(distance > 0 && distance < 400) {
//                sprintf(buffer, "¾àÀë: %.1f cm\r\n", distance);
//                UART_SendString(buffer);
//            } else {
//                UART_SendString("¾àÀë³¬³ö·¶Î§\r\n");
//            }
//        } else {
//            UART_SendString("²â¾àÊ§°Ü\r\n");
//        }
//        
//        Delay_ms(500);
//    }
//}
