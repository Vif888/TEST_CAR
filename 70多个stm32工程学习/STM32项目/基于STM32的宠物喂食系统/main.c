#include "stm32f10x.h"
#include "bsp_usart1.h"      // USART1 驱动头文件
#include "bsp_SysTick.h"     // SysTick 驱动头文件
#include "bsp_esp8266.h"     // ESP8266 WiFi 模块驱动头文件
#include "bsp_dht11.h"       // DHT11 温湿度传感器驱动头文件
#include <stdio.h>           // 标准输入输出库
#include <string.h>          // 字符串处理库

// 注释掉未使用的库
//#include "spi_flash.h"

#include "test.h"            // 测试相关函数
#include "network.h"         // 网络连接相关函数
#include "flash.h"           // Flash 存储操作函数
#include "rtc.h"             // 实时时钟(RTC)相关函数
#include "linked_list.h"     // 链表数据结构操作
#include "device.h"          // 设备管理相关函数
#include "HX711.h"           // HX711 压力传感器驱动
#include "tim2.h"            // TIM2 定时器配置
#include "led.h"             // LED 控制函数

pNode pList = NULL;         // 链表头指针

uint8_t *Rx_Data;           // 用于接收数据的缓冲区
uint8_t Tx_Data[1024];      // 发送数据缓冲区
char* clientID;             // 设备ID存储指针
char ch;                    // 字符变量
int w;                      // 压力传感器读数

// 函数声明
void rtc_Init(int);          // RTC 初始化函数
void Delay(__IO uint32_t nCount); // 延时函数

/**
 * @brief 主函数
 */
int main(void)
{
    int ifu;                  // 是否首次使用标志

    // 系统初始化
    led_Init();               // 初始化LED
    USARTx_Config();          // 配置USART1
    SysTick_Init();           // 初始化SysTick定时器
    ESP8266_Init();          // 初始化ESP8266 WiFi模块
    rtc_Init(1);              // 初始化RTC（实时时钟）
    tim2_Nvic();              // 配置TIM2中断
    tim2_Init();              // 初始化TIM2定时器
    motor_init();             // 初始化电机控制
    Init_HX711pin();          // 初始化HX711压力传感器引脚
    NVIC_Configuration();     // 配置NVIC中断
    Get_Maopi();              // 获取某种状态或数据的函数（具体功能需根据实际项目定义）

    // 从Flash中获取数据
    Rx_Data = getFlashData();
    // 判断是否为首次使用，并执行相应初始化
    ifu = isFirstUse();
    // 获取并打印设备ID
    clientID = getClientID();
    printf("\r\n[Main]%s\r\n", clientID);
    // 根据Flash中的饮食计划数据创建链表
    pList = list_saveDiet(flash_getData("diet"));
    // 连接到服务器
    printf("[Main]ifu = %d", ifu);
    net_linkToServer(ifu);
    // 获取初始重量
    Get_Weight();
    w = Weight_Shiwu;         // 记录初始重量
    tim2_Start();             // 启动TIM2定时器
    // motor_status(1);       // 激活电机状态（示例注释）

    // 主循环
    while (1) {
        net_bind();            // 维持网络连接
        // apk_flag = 1;        // 示例代码，实际应根据应用逻辑调整
        // plan_Action();       // 执行计划动作（示例注释）
    }
}

/**
 * @brief RTC 初始化函数
 * @param flag 是否首次配置标志
 */
void rtc_Init(int flag) {
    // 判断是否需要进行RTC配置
    if (!flag) {
        printf("\r\n[RTC]RTC未配置，开始配置...\r\n");
        RTC_Configuration();  // 配置RTC
        printf("\r\n[RTC]配置RTC完成...\r\n");
        // 时间调整等其他初始化操作
    } else {
        // 检查复位标志并相应处理
    }
    // 其他RTC初始化逻辑
    // ...
}

/**
 * @brief 简单延时函数
 * @param nCount 延时期数
 */
void Delay(__IO uint32_t nCount) {
    while(nCount--) { ; } // 空循环延时
}