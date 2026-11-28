#include "stm32f10x.h"
#include "motor.h"
#include "bluetooth.h"        
#include "IR.h"
#include "Delay.h"
#include "oled.h"

// 全局模式标志，放在 main 外面，方便其他函数访问
uint8_t g_Mode_Flag = 0;      // 0: 红外模式, 1: 蓝牙模式

int main(void)
{
    SystemInit();
    Motor_Init();
    USART1_Init();
    IR_Init();                
    OLED_Init();
    Delay_ms(500);            // 初始化延时
    
    uint8_t key = 0;          // ← 声明 key
    uint8_t cmd = 0;          // ← 声明 cmd
    
    OLED_ShowString(0, 0, "Mode: IR");
    
    while(1)
    {
        // ================= 模式 0：红外遥控 =================
        if(g_Mode_Flag == 0)              // ← 半角括号
        {
            key = Remote_Scan();
            
            switch(key)
            {
                case IR_KEY_UP:      // ▲ 前进
                    Car_Forward(800);
                    break;
                    
                case IR_KEY_DOWN:    // ▼ 后退
                    Car_Backward(800);
                    break;
                    
                case IR_KEY_LEFT:    //← 左转
                    Car_Turn_Left(600);
                    break;
                    
                case IR_KEY_RIGHT:   //  右转
                    Car_Turn_Right(600);
                    break;
                    
                case IR_KEY_OK:      // OK 停止
                    Car_Stop();
                    break;
                    
                case IR_KEY_STAR:    // ★ 切换到蓝牙模式
                    g_Mode_Flag = 1;           // 赋值
                    OLED_Clear();
                    OLED_ShowString(0, 0, "Mode: BT");
                    break;
                    
                default:
                    break;
            }
            
            Delay_ms(20);
        }
        // ================= 模式 1：蓝牙串口 =================
        else if(g_Mode_Flag == 1)         // 
        {
            if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
            {
                cmd = USART_ReceiveData(USART1);
                
                switch(cmd)
                {
                    case 'F': Car_Forward(800);  break;   // 前进
                    case 'B': Car_Backward(800); break;   // 后退
                    case 'L': Car_Turn_Left(600);  break; // 左转
                    case 'R': Car_Turn_Right(600); break; // 右转
                    case 'J': Car_Stay_Left(400);  break; // 左旋
                    case 'K': Car_Stay_Right(400); break; // 右旋
                    case 'S': Car_Stop(); break;          // 停止
                    case 'T':                             // 切回红外模式
                        Car_Stop();
                        g_Mode_Flag = 0;              //  赋值
                        OLED_Clear();
                        OLED_ShowString(0, 0, "Mode: IR");
                        break;
                    default: break;
                }
            }
        }
    }
}