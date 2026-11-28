#include "servo.h"
#include "delay.h"

// 定义两个全局变量，用于存储舵机的角度值
int Angle_J1;
int Angle_J2;

/**
 * Servo_J1 控制函数
 * 生成PWM脉冲来控制编号为1的舵机到指定角度
 * 
 * @param v_iAngle 要设置的角度值，范围0到180度
 */
void Servo_J1(int v_iAngle) {
    int pulsewidth; // 定义脉宽变量，用于计算PWM信号的高电平持续时间

    // 将角度转换为脉宽值，公式为脉宽 = 角度 * 11 + 500（微秒）
    pulsewidth = (v_iAngle * 11) + 500;

    // 设置舵机接口电平为高，开始PWM信号的高电平部分
    GPIO_SetBits(Servo_J1_PORT, Servo_J1_PIN);
    // 延时相应的脉宽时间
    delay_us(pulsewidth);

    // 设置舵机接口电平为低，结束PWM信号的高电平部分，开始低电平部分
    GPIO_ResetBits(Servo_J1_PORT, Servo_J1_PIN);
    // 延时以完成一个完整的PWM周期，周期为20ms，减去高电平时间
    delay_us(20000 - pulsewidth);
}

/**
 * Servo_J2 控制函数
 * 生成PWM脉冲来控制编号为2的舵机到指定角度
 * 
 * @param v_iAngle 要设置的角度值，范围0到180度
 */
void Servo_J2(int v_iAngle) {
    int pulsewidth; // 定义脉宽变量，用于计算PWM信号的高电平持续时间

    // 与Servo_J1相同，将角度转换为相应的脉宽值
    pulsewidth = (v_iAngle * 11) + 500;

    // 设置舵机接口电平为高，开始PWM信号的高电平部分
    GPIO_SetBits(Servo_J2_PORT, Servo_J2_PIN);
    // 延时相应的脉宽时间
    delay_us(pulsewidth);

    // 设置舵机接口电平为低，结束PWM信号的高电平部分，开始低电平部分
    GPIO_ResetBits(Servo_J2_PORT, Servo_J2_PIN);
    // 延时以完成一个完整的PWM周期，周期为20ms，减去高电平时间
    delay_us(20000 - pulsewidth);
}