#include "stm32f10x.h"          // 包含STM32F10x系列微控制器的标准头文件
#include "dianji.h"            // 包含自定义按键控制功能的头文件
#include "delay.h"             // 包含延时函数定义的头文件
#include "GUI.h"               // 包含图形用户界面功能的头文件
#include "Lcd_Driver.h"        // 包含LCD驱动函数的头文件

/**
 * @brief 初始化用于控制外部设备的GPIO引脚。
 */
void DIANJI_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure; // 定义一个GPIO初始化结构体变量
    
    // 使能GPIOB的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    // 配置PB0和PB1为推挽输出模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    // 使能GPIOA的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    // 配置PA0和PA3为推挽输出模式（注释中的PB.5似乎是指错了，应该是PA0和PA3）
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 初始化后先设置所有引脚为高电平
    GPIO_SetBits(GPIO_Pin_A0); // 假设AA被定义为GPIO_Pin_A0
    GPIO_SetBits(GPIO_Pin_A3); // 假设BB被定义为GPIO_Pin_A3
    GPIO_SetBits(GPIO_Pin_C0); // 假设CC被定义为GPIO_Pin_C0
    GPIO_SetBits(GPIO_Pin_D0); // 假设DD被定义为GPIO_Pin_D0
    
    // 短暂延时后复位所有引脚
    delay_ms(100);
    GPIO_ResetBits(GPIO_Pin_A0);
    GPIO_ResetBits(GPIO_Pin_A3);
    GPIO_ResetBits(GPIO_Pin_C0);
    GPIO_ResetBits(GPIO_Pin_D0);
}

/**
 * @brief 正转操作。
 */
void ZhengZhuan(void)
{
    u8 i;
    for (i = 0; i < JIAODU; i++) // JIAODU应在别处定义
    {
        // 正转序列
        GPIO_SetBits(GPIO_Pin_A0);
        GPIO_ResetBits(GPIO_Pin_D0);
        GPIO_ResetBits(GPIO_Pin_B0);
        GPIO_ResetBits(GPIO_Pin_C0);
        delay_us(TIMEA / 4 * 3); // TIMEA也应预先定义
        // ... 继续完成正转序列 ...
    }
}

/**
 * @brief 反转操作。
 */
void FanZhuan(void)
{
    u8 i;
    for (i = 0; i < JIAODU; i++) // 与正转操作相似，但顺序相反
    {
        GPIO_SetBits(GPIO_Pin_D0);
        GPIO_ResetBits(GPIO_Pin_A0);
        // ... 完成反转序列，类似于ZhengZhuan函数 ...
    }
}

/**
 * @brief 根据输入值控制LED状态。
 */
void dledout(u8 i)
{
    switch(i)
    {
        case 1: GPIO_SetBits(GPIOB, GPIO_Pin_13); break;
        case 2: GPIO_SetBits(GPIOB, GPIO_Pin_5); break;
        case 3: GPIO_SetBits(GPIOB, GPIO_Pin_6); break;
        case 4: GPIO_SetBits(GPIOB, GPIO_Pin_7); break;
        case 10: GPIO_ResetBits(GPIOB, GPIO_Pin_13); break;
        case 20: GPIO_ResetBits(GPIOB, GPIO_Pin_5); break;
        case 30: GPIO_ResetBits(GPIOB, GPIO_Pin_6); break;
        case 40: GPIO_ResetBits(GPIOB, GPIO_Pin_7); break;
        default: break; // 处理或忽略无效输入
    }
}

/**
 * @brief 根据标志位控制门的开关。
 * @param flag 0表示关闭，1表示开启。
 * @return 返回执行的操作对应的标志位。
 */
int Door_control(int flag)
{
    if (flag == 0)
    {
        Gui_DrawFont_GBK16(0, 32, BLUE, WHITE, "正在关闭");
        FanZhuan();
        Gui_DrawFont_GBK16(0, 32, BLUE, WHITE, "关闭完成");
    }
    else if (flag == 1)
    {
        Gui_DrawFont_GBK16(0, 32, BLUE, WHITE, "正在开启");
        ZhengZhuan();
        Gui_DrawFont_GBK16(0, 32, BLUE, WHITE, "开启完成");
    }
    
    return flag; // 返回执行的操作标志位
}