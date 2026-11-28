#include "main.h"

// 定义卡类型数组
uint8_t Card_Type1[2];
// 定义用户卡号数组
uint8_t Card_ID[4];
// 用户卡号数组，初始化主卡卡号
uint8_t User_Card[10][4] = { {0x29, 0x43, 0x1c, 0xbd}, 0x41, 0xea };
// 状态变量，用于存储程序运行状态
uint8_t status;
// 用户信息结构体定义
typedef struct USER {
    uint8_t name[10];
    uint8_t age[2];
    uint8_t sex[2];
    uint8_t num[14];
    uint8_t Id[8];
    uint8_t addr[30];
} USE;
// 定义模式枚举，包括默认模式和串口模式
enum {
    MODE_DEFAULT,
    MODE_UART,
};
// 定义按键状态枚举
enum {
    KEY_NOT_UP,
    KEY_UP,
};
// 定义root权限状态枚举
enum {
    ROOT_FALSE,
    ROOT_TRUE,
};
// 定义门状态枚举
enum {
    DOOR_CLOSE,
    DOOR_OPEN,
};
// 定义卡片查找状态枚举
enum {
    CARD_NOTE_FIND
};
void handle_uart_communication();
void handle_key_up_event();
int main(void) {
    // 声明局部变量
    int key, i, j, n, strlen, t, p;
    float getlength; // 用于存储距离传感器的读数
    char id[17]; // 用于存储和显示卡号
    char buff[10]; // 用于存储和显示缓冲信息
    USE User[2]; // 声明用户信息数组
    uint8_t UserCard[4]; // 声明用户卡号数组
    uint8_t command[9]; // 声明命令数组
    uint8_t time[16]="2022122123350003"; // 声明时间数组
    // 初始化变量
    int CardIndex = CARD_NOTE_FIND; // 初始化卡索引为未找到
    int root = ROOT_FALSE; // 初始化root权限为false
    int rootkey = ROOT_FALSE; // 初始化root模式标志位为false
    int doorstatu = DOOR_CLOSE; // 门初始状态为关闭
    int mode = MODE_DEFAULT; // 初始模式为默认模式
    int action = 0; // 串口初始模式为命令模式
    int Len = 0; // 初始化长度变量

    // 硬件初始化代码
    delay_init(); // 初始化延时函数
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); // 设置NVIC中断分组
    uart_init(115200); // 初始化串口为115200波特率
    printf("\r\n****SERIAL PORT TEST****\r\n");

    // 继续其他硬件初始化...
    DS1302_Init(); // 初始化DS1302实时时钟
    SystemInit(); // 系统初始化
    RC522_IO_Init(); // 初始化RC522 RFID模块IO
    BEEP_Init(); // 初始化蜂鸣器
    LED_Init(); // 初始化LED
    DIANJI_Init(); // 初始化按键
    KEY_Init(); // 初始化键盘
    Hcsr05Init(); // 初始化HC-SR05超声波传感器
    Lcd_Init(); // 初始化LCD显示屏
    W25QXX_Init(); // 初始化W25QXX串行闪存

    // 设置LCD背光和芯片选择信号
    LCD_BL_SET;
    LCD_CS_CLR;
    // 显示启动图像
    showimageALL(gImage_2);
    delay_ms(1000);
    // 清除LCD屏幕
    Lcd_Clear(WHITE);
    // 获取保存的用户数量
    Len = R_SaveNumC();

    // RFID模块初始化
    PcdReset(); // 复位RC522
    PcdAntennaOff(); // 关闭天线
    delay_ms(100);
    PcdAntennaOn(); // 开启天线

    // 测试代码，实际使用时可能不需要
    // doorstatu=Door_control(0);
    printf("\r\n****HJT SERIAL PORT TEST****\r\n");

    // 添加用户信息，这里添加的是主卡用户
    Usermessage_Add(0, "ROOT", "NU", "NU", "NULL", User_Card[0], "NULL");
    // 显示用户和日志数量
    sprintf(buff, "USER:%d LOG:%d\n", R_SaveNumA(), R_SaveNumB());
    Gui_DrawFont_GBK16(0, 64, BLUE, WHITE, (u8*)buff);

    while (1) {
        key = KEY_Scan(0);
        if (mode == MODE_DEFAULT) {
            if (rootkey == ROOT_FALSE)
                Gui_DrawFont_GBK16(144, 00, BLACK, WBLUE, "  ");
            getlength = Hcsr05GetLength(); // 得到距离
            if (getlength <= Len) {
                if (doorstatu == DOOR_CLOSE) {
                    LED1_OUT(0);
                    BEEP_OUT(0);
                }
                if (doorstatu == DOOR_OPEN) {
                    LED2_OUT(1);
                    BEEP_once();
                    doorstatu = Door_control(DOOR_CLOSE);
                    root = 0;
                    rootkey = ROOT_FALSE;
                }
            }
            if (getlength > 600)
                getlength = -1;

            DS1302_GetTime();
            sprintf(buff, "%3.0f", getlength);
            Gui_DrawFont_GBK16(132, 64, BLUE, WHITE, (u8*)buff); // 屏幕打印距离

            key = KEY_Scan(0);
            delay_ms(10);
            if (MI_OK == PcdRequest(0x26, Card_Type1)) // 寻卡函数，如果成功返回MI_OK  打印一次卡号
            {
                status = PcdAnticoll(Card_ID); // 防冲撞 如果成功返回MI_OK
                if (status != MI_OK) {
                    // printf("Anticoll Error\r\n");
                } else {
                    sprintf(id, "ID:%02X%02X%02X%02X  ", Card_ID[0], Card_ID[1], Card_ID[2], Card_ID[3]); // 读取卡号
                    Gui_DrawFont_GBK16(16, 16, BLUE, WHITE, (u8*)id);
                    for (i = 0; i < R_SaveNumA(); i++) // 与库中卡号做对比
                    {
                        GetUserID(i, UserCard);
                        for (j = 0; j < 4; j++) {
                            if (Card_ID[j] == UserCard[j])
                                CardIndex = i + 1; // 利用flag可以读取到卡的序号
                            else
                                CardIndex = CARD_NOTE_FIND;
                            break;
                        }
                        if (CardIndex != CARD_NOTE_FIND) // flag不等0判断是否是主卡，然后跳出
                        {
                            if (i == 0)
                                root = root + 1; // 检测IC卡是否为主卡
                            if (i != 0)
                                root = 0;
                            break;
                        }
                    }

                    status = PcdSelect(Card_ID); // 选卡 如果成功返回MI_OK
                    if (status != MI_OK) {
                        printf("Select Card Error\r\n");
                    } else {
                        BEEP_once(); // 蜂鸣器响一下
                    }

                    if (root >= 2) // 主卡连续刷超过两次，进入管理员模式
                    {
                        rootkey = ROOT_TRUE;
                        Gui_DrawFont_GBK16(144, 00, WHITE, BLACK, "锕");// 锕 为 rootlog 图片
                    }

                    status = PcdHalt(); // 卡片进入休眠状态防止重复读卡
                    if (status != MI_OK) {
                        printf("PcdHalt Error\r\n");
                    } else {
                        if (rootkey == ROOT_TRUE) // 如果已经进入了root模式
                        {
                            if (CardIndex != CARD_NOTE_FIND && CardIndex != 1) // 如果卡在库中，且不是主卡
                            {
                                n = CardIndex - 1; // 得到卡的序号，也就是数组的行标
                                DelUser(n);              // 删除该用户信息
                                sprintf(buff, "USER:%d LOG:%d\n", R_SaveNumA(), R_SaveNumB());
                                Gui_DrawFont_GBK16(0, 64, BLUE, WHITE, (u8*)buff);
                                rootkey = ROOT_FALSE;
                                Gui_DrawFont_GBK16(0, 32, BLACK, WHITE, "DEL √ ");
                            } else if (CardIndex == CARD_NOTE_FIND) // 卡不在库中
                            {
                                AddUser(Card_ID); // 添加一个只有卡号的用户信息
                                sprintf(buff, "USER:%d LOG:%d\n", R_SaveNumA(), R_SaveNumB());
                                Gui_DrawFont_GBK16(0, 64, BLUE, WHITE, (u8*)buff);
                                rootkey = ROOT_FALSE;
                                Gui_DrawFont_GBK16(0, 32, BLACK, WHITE, "ADD √ ");
                            }
                        } else {
                            if (CardIndex != CARD_NOTE_FIND) // 检测卡号是否正确
                            {
                                Gui_DrawFont_GBK16(0, 16, BLUE, WHITE, "√");
                                Log_save(CardIndex);
                                sprintf(buff, "USER:%d LOG:%d\n", R_SaveNumA(), R_SaveNumB());
                                Gui_DrawFont_GBK16(0, 64, BLUE, WHITE, (u8*)buff);
                                LED1_OUT(1);
                                BEEP_OUT(1);
                                if (doorstatu == DOOR_CLOSE) {
                                    LED2_OUT(0);
                                    doorstatu = Door_control(DOOR_OPEN);
                                }
                            } else {
                                Gui_DrawFont_GBK16(0, 16, RED, WHITE, "×");
                                if (doorstatu == DOOR_OPEN) {
                                    LED2_OUT(1);
                                    doorstatu = Door_control(DOOR_OPEN);
                                }
                            }
                        }
                    }
                }
            }
        }
        if (mode == MODE_UART) {
       handle_uart_communication();
        }

        if (key == KEY_UP) {
		handle_key_up_event();
        }
    }
}


void handle_uart_communication(){
     if (USART_RX_STA & 0x8000 && action == 0) {
                strlen = USART_RX_STA & 0x3f; // 得到此次接收到的数据长度
                if (strlen > 9 | strlen < 9) {
                    printf("请输入正确的命令...\n");
                    USART_RX_STA = 0;
                } else {
                    printf("\r\n Your message is:\r\n\r\n");
                    for (t = 0; t < 9; t++) {
                        USART_SendData(USART1, USART_RX_BUF[t]);
                        // 向串口 1 发送数据
                        command[t] = USART_RX_BUF[t];
                        while (USART_GetFlagStatus(USART1, USART_FLAG_TC) != SET)
                            ; // 等待//发送结束
                    }
                    printf("\r\n\r\n"); // 插入换行

                    if (strcmp((const char*)command, "HELP11111") == 0) {
                        printf("CHANGEMES:修改用户信息\n"); // 帮助
                        printf("CHANGELEN:修改检测阈值\n");
                        printf("RETURNUSE:返回用户信息\n");
                        printf("CLEARUSE1:清空用户信息\n");
                        printf("RETURNLOG:返回日志\n");
                        printf("CLEARLOG1:清空日志\n");
                        printf("CHANGETIM:修改时间\n");
                        printf("OPENDOOR1:开门\n");
                        printf("CLOSEDOOR:关门\n");
                        printf("ESC111111:退出命令模式\n");
                        printf("END...\n请输入命令:\n");
                    } else if (strcmp((const char*)command, "CHANGEMES") == 0) {
                        action = 1; // 修改用户信息
                        UserMessage_display();
                        printf("请输入您要修改的用户编号:\n");
                        USART_RX_STA = 0;
                    } else if (strcmp((const char*)command, "CHANGELEN") == 0) {
                        action = 7; // 修改检测阈值
                        printf("当前检测阈值为: %d\n", R_SaveNumC());
                        printf("请输入您修改后的检测阈值:\n");
                        USART_RX_STA = 0;
                    } else if (strcmp((const char*)command, "CLEARLOG1") == 0) {
                        Change_SaveNumB(1, 0);
                        printf("已清空日志...\n请输入命令:\n"); // 清空日志
                        sprintf(buff, "USER:%d LOG:%d\n", R_SaveNumA(), R_SaveNumB());
                        Gui_DrawFont_GBK16(0, 64, WHITE, BLACK, (u8*)buff);
                    } else if (strcmp((const char*)command, "CLEARUSE1") == 0) {
                        Change_SaveNumA(1, 1);
                        printf("已清空用户信息...\n请输入命令:\n"); // 清空日志
                        sprintf(buff, "USER:%d LOG:%d\n", R_SaveNumA(), R_SaveNumB());
                        Gui_DrawFont_GBK16(0, 64, WHITE, BLACK, (u8*)buff);
                    } else if (strcmp((const char*)command, "CHANGETIM") == 0) {
                        action = 8; // 修改时间
                        printf("请输入时间(实例:2020010112000001):\n");
                        USART_RX_STA = 0;
                    } else if (strcmp((const char*)command, "OPENDOOR1") == 0) {
                        if (doorstatu == DOOR_CLOSE)
                            doorstatu = Door_control(DOOR_OPEN);
                        USART_RX_STA = 0;
                        printf("执行完毕！\n请输入命令:\n");
                    } // 开门
                    else if (strcmp((const char*)command, "CLOSEDOOR") == 0) {
                        if (doorstatu == DOOR_OPEN)
                            doorstatu = Door_control(DOOR_CLOSE);
                        USART_RX_STA = 0;
                        printf("执行完毕！\n请输入命令:\n");
                    } // 关门
                    else if (strcmp((const char*)command, "ESC111111") == 0) {
                        mode = 0;
                        printf("已退出串口命令模式:\n");
                        rootkey = ROOT_FALSE;
                        Lcd_Clear(WHITE);
                        sprintf(buff, "USER:%d LOG:%d\r\n", R_SaveNumA(), R_SaveNumB());
                        Gui_DrawFont_GBK16(0, 64, BLUE, WHITE, (u8*)buff);
                        USART_RX_STA = 0;
                    } // 退出串口调试模式
                    else if (strcmp((const char*)command, "RETURNLOG") == 0) {
                        Log_display();
                        USART_RX_STA = 0;
                        printf("请输入命令:\n");
                    } // 返回日志
                    else if (strcmp((const char*)command, "RETURNUSE") == 0) {
                        UserMessage_display();
                        USART_RX_STA = 0;
                        printf("请输入命令:\n");
                    } // 返回用户信息
                    else if (strcmp((const char*)command, "SHOWMYJPG") == 0) {
                        showimageALL(gImage_2);
                        printf("请输入命令:\n");
                    } // 返回用户信息

                    else {
                        printf("找不到命令...\n");
                        USART_RX_STA = 0;
                    }
                    USART_RX_STA = 0;
                }
            }

            else if (USART_RX_STA & 0x8000 && action == 1) {
                strlen = USART_RX_STA & 0x3f;
                printf("\r\n 你输入的用户编号为:");
                for (t = 0; t < strlen; t++) {
                    USART_SendData(USART1, USART_RX_BUF[t]);
                    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) != SET)
                        ;
                }
                p = atoi((char*)USART_RX_BUF);
                printf("\n");
                if (p >= R_SaveNumA()) {
                    printf("编号输入有误\n请输入从新输入编号:\n");
                    action = 1;
                    USART_RX_STA = 0;
                } else {
                    action = 2;
                    USART_RX_STA = 0;
                    printf("请输入用户姓名:\n");
                }
            } else if (USART_RX_STA & 0x8000 && action == 2) {
                strlen = USART_RX_STA & 0x3f;
                printf("\r\n 你输入的用户姓名为:\n");
                for (t = 0; t < strlen; t++) {
                    User[0].name[t] = USART_RX_BUF[t];
                    USART_SendData(USART1, USART_RX_BUF[t]);
                    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) != SET)
                        ;
                }
                printf("\n");
                action = 3;
                USART_RX_STA = 0;
                printf("请输入用户性别:\n");
                action = 3;
                USART_RX_STA = 0;
            } else if (USART_RX_STA & 0x8000 && action == 3) {
                strlen = USART_RX_STA & 0x3f;
                printf("\r\n 你输入的用户性别为:\n");
                for (t = 0; t < strlen; t++) {
                    User[0].sex[t] = USART_RX_BUF[t];
                    USART_SendData(USART1, USART_RX_BUF[t]);
                    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) != SET)
                        ;
                }
                printf("\n");
                action = 3;
                USART_RX_STA = 0;
                printf("请输入用户年龄:\n");
                action = 4;
                USART_RX_STA = 0;
            } else if (USART_RX_STA & 0x8000 && action == 4) {
                strlen = USART_RX_STA & 0x3f;
                printf("\r\n 你输入的用户年龄为:\n");
                for (t = 0; t < strlen; t++) {
                    User[0].age[t] = USART_RX_BUF[t];
                    USART_SendData(USART1, USART_RX_BUF[t]);
                    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) != SET)
                        ;
                }
                printf("\n");
                action = 3;
                USART_RX_STA = 0;
                printf("请输入用户电话:\n");
                action = 5;
                USART_RX_STA = 0;
            } else if (USART_RX_STA & 0x8000 && action == 5) {
                strlen = USART_RX_STA & 0x3f;
                printf("\r\n 你输入的用户电话为:\n");
                for (t = 0; t < strlen; t++) {
                    User[0].num[t] = USART_RX_BUF[t];
                    USART_SendData(USART1, USART_RX_BUF[t]);
                    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) != SET)
                        ;
                }
                printf("\n");
                action = 3;
                USART_RX_STA = 0;
                printf("请输入用户住址:\n");
                action = 6;
                USART_RX_STA = 0;
            } else if (USART_RX_STA & 0x8000 && action == 6) {
                strlen = USART_RX_STA & 0x3f;
                printf("\r\n 你输入的用户住址为:\n");
                for (t = 0; t < strlen; t++) {
                    User[0].addr[t] = USART_RX_BUF[t];
                    USART_SendData(USART1, USART_RX_BUF[t]);
                    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) != SET)
                        ;
                }
                printf("\n");
                GetUserID(p, User_Card[4]);
                Usermessage_Add(p, User[0].name, User[0].age, User[0].sex, User[0].num, User_Card[4], User[0].addr);
                printf("-----------信息录入完成--------\n请输入命令:\n");
                action = 0;
                USART_RX_STA = 0;
            } else if (USART_RX_STA & 0x8000 && action == 7) {
                strlen = USART_RX_STA & 0x3f;
                printf("\r\n 你输入的检测阈值为:\n");
                for (t = 0; t < strlen; t++) {
                    USART_SendData(USART1, USART_RX_BUF[t]);
                    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) != SET)
                        ;
                }
                p = atoi((char*)USART_RX_BUF);
                printf("\n");
                if (p >= 750) {
                    printf("编号阈值有误\n请输入重新输入阈值(MAX=750):\n");
                    action = 7;
                    USART_RX_STA = 0;
                } else {
                    Change_SaveNumC(1, p);
                    Len = R_SaveNumC();
                    action = 0;
                    USART_RX_STA = 0;
                    printf("-----------阈值修改完成--------\n请输入命令:\n");
                }
            } else if (USART_RX_STA & 0x8000 && action == 8) {
                strlen = USART_RX_STA & 0x3f;
                printf("\r\n 你输入的时间为:\n");
                for (t = 0; t < strlen; t++) {
                    USART_SendData(USART1, USART_RX_BUF[t]);
                    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) != SET)
                        ;
                }
                DS1302_ChangeTime(USART_RX_BUF);
                printf("\n");
                action = 0;
                USART_RX_STA = 0;
                printf("-----------时间修改完成--------\n请输入命令:\n");
            } else {
                LED1_OUT(1);
                LED2_OUT(0);
            }

}

void handle_key_up_event(){

            root = 0;
            BEEP_once();

            if (rootkey == ROOT_TRUE & mode == MODE_DEFAULT) // 如果进入了root模式
            {
                Lcd_Clear(WHITE);
                showimage1(gImage_3, 40, 0, 120, 45);
                mode = 1; // 进入串口调试模式

                Gui_DrawFont_GBK16(0, 48, BLACK, WHITE, "*已进入串口命令模式*");
                Gui_DrawFont_GBK16(0, 64, BLACK, WHITE, "*请在串口上位机操作*");
                printf("已进入串口调试模式，请输入命令......\n");
            } else if (mode == MODE_DEFAULT) {
                LED1_OUT(1);
                LED2_OUT(0);
                Log_display();
                Gui_DrawFont_GBK16(0, 64, BLUE, WHITE, "LOG Send OK! ");
            } else if (mode == MODE_UART) {
                mode = MODE_DEFAULT;
                rootkey = ROOT_FALSE;
                Lcd_Clear(WHITE);
                sprintf(buff, "USER:%d LOG:%d\r\n", R_SaveNumA(), R_SaveNumB());
                Gui_DrawFont_GBK16(0, 64, BLUE, WHITE, (u8*)buff);
            }
}
