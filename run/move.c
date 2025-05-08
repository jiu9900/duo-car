#include "move.h"
#include "gjn.h"
#include <stdio.h>
#include <unistd.h>
#include <wiringX.h>

// 添加PWM速度控制变量
static uint8_t base_speed = 50;  // 基础速度值
static uint8_t turn_speed = 30;  // 转向时对侧轮速

// 控制小车向前移动（全速前进）
void move_forward() {
    set_motor_left_forward();
    set_motor_right_forward();
    pwmWrite(M1_PWM, base_speed);
    pwmWrite(M2_PWM, base_speed);
}

// 控制小车向后移动（保持对称逻辑）
void move_backward() {
    set_motor_left_backward();
    set_motor_right_backward();
    pwmWrite(M1_PWM, base_speed);
    pwmWrite(M2_PWM, base_speed);
}

// 强化转向控制（匹配红外循迹需求）
void move_left() {
    // 左轮后退+右轮前进（差速转向）
    set_motor_left_backward();
    set_motor_right_forward();
    // 设置差速PWM（右轮全速，左轮低速）
    pwmWrite(M1_PWM, turn_speed);
    pwmWrite(M2_PWM, base_speed);
}

void move_right() {
    // 左轮前进+右轮后退（差速转向）
    set_motor_left_forward();
    set_motor_right_backward();
    // 设置差速PWM（左轮全速，右轮低速）
    pwmWrite(M1_PWM, base_speed);
    pwmWrite(M2_PWM, turn_speed);
}

// 增强停止控制
void stop_motor() {
    digitalWrite(M1_IN1, LOW);
    digitalWrite(M1_IN2, LOW);
    digitalWrite(M2_IN1, LOW);
    digitalWrite(M2_IN2, LOW);
    pwmWrite(M1_PWM, 0);
    pwmWrite(M2_PWM, 0);
}


void set_motor_left_forward() {
    digitalWrite(M1_IN1, HIGH);
    digitalWrite(M1_IN2, LOW);
}

void set_motor_left_backward() {
    digitalWrite(M1_IN1, LOW);
    digitalWrite(M1_IN2, HIGH);
}

void set_motor_right_forward() {
    digitalWrite(M2_IN1, HIGH);
    digitalWrite(M2_IN2, LOW);
}

void set_motor_right_backward() {
    digitalWrite(M2_IN1, LOW);
    digitalWrite(M2_IN2, HIGH);
}

void turn_left_soft() {
    // 转换为标准左转控制
    move_left();
}

void turn_right_soft() {
    // 转换为标准右转控制
    move_right();
}