#include "stm32f10x.h"
#include "motor.h"
#include "bluetooth.h"        
#include "IR.h"
#include "Delay.h"
#include "oled.h"
#include "track.h"
#include "ultrasonic.h"
#include "servo.h"

enum
{
    MODE_IR = 0,
    MODE_BLUETOOTH,
    MODE_TRACKING
};

static uint8_t g_Mode_Flag = MODE_IR;

static void SetMode(uint8_t mode)
{
    g_Mode_Flag = mode;

    if (mode == MODE_IR)
    {
        OLED_ShowString(0, 0, "Mode: IR             ");
    }
    else if (mode == MODE_BLUETOOTH)
    {
        OLED_ShowString(0, 0, "Mode: BLUETOOTH      ");
    }
    else
    {
        OLED_ShowString(0, 0, "Mode: LINE FOLLOW    ");
    }
}

static void ProcessBluetoothCommand(uint8_t command)
{
    if (g_Mode_Flag == MODE_TRACKING)
    {
        if (command == 'T' || command == 'S')
        {
            Car_Stop();
            SetMode(MODE_BLUETOOTH);
        }
        return;
    }

    if (g_Mode_Flag != MODE_BLUETOOTH)
    {
        return;
    }

    switch (command)
    {
        case 'F': Car_Forward(800); break;
        case 'B': Car_Backward(800); break;
        case 'L': Car_Turn_Left(600); break;
        case 'R': Car_Turn_Right(600); break;
        case 'J': Car_Stay_Left(400); break;
        case 'K': Car_Stay_Right(400); break;
        case 'S': Car_Stop(); break;
        case 'A':
            Car_Stop();
            SetMode(MODE_TRACKING);
            break;
        case 'T':
            Car_Stop();
            SetMode(MODE_IR);
            break;
        default: break;
    }
}

int main(void)
{
    uint8_t key = 0;
    uint8_t command = 0;

    SystemInit();
    Motor_Init();
    USART1_Init();
    IR_Init();
    Track_Init();
    Ultrasonic_Init();
    Servo_Init();
    OLED_Init();
    Delay_ms(100);
    SetMode(MODE_IR);

    while(1)
    {
        if (Bluetooth_CommandOverflowed())
        {
            Car_Stop();
            if (g_Mode_Flag == MODE_TRACKING)
            {
                SetMode(MODE_BLUETOOTH);
            }
            OLED_ShowString(0, 2, "RX QUEUE OVERFLOW    ");
        }

        while (Bluetooth_ReadCommand(&command))
        {
            ProcessBluetoothCommand(command);
        }

        if (g_Mode_Flag == MODE_IR)
        {
            key = Remote_Scan();

            switch (key)
            {
                case IR_KEY_UP: Car_Forward(800); break;
                case IR_KEY_DOWN: Car_Backward(800); break;
                case IR_KEY_LEFT: Car_Turn_Left(600); break;
                case IR_KEY_RIGHT: Car_Turn_Right(600); break;
                case IR_KEY_OK: Car_Stop(); break;
                case IR_KEY_STAR:
                    Car_Stop();
                    SetMode(MODE_BLUETOOTH);
                    break;
                default: break;
            }
        }
        else if (g_Mode_Flag == MODE_TRACKING)
        {
            Track_FollowStep(700);
        }

        Delay_ms(1);
    }
}
