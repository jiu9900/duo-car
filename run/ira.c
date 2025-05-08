#include <stdio.h>
#include <unistd.h>
#include <wiringx.h>
#include "gjn.h"
#include "move.h"
#include "ira.h"

// === 蜂鸣器控制 ===
#define BUZZ_PWM_CHANNEL 5  // PWM5
#define BUZZ_FREQ 2000      // 频率 2kHz
#define BUZZ_DUTY 50        // 占空比 50%
// 避障状态定义
#define BARRIER_Y 1 // 有障碍物
#define BARRIER_N 0 // 无障碍物

void buzzer_init(void) {
    wiringXExport(BUZZ_IO);
    wiringXSetMode(BUZZ_IO, OUTPUT);
    pwmSetMode(BUZZ_PWM_CHANNEL, PWM_OUTPUT);
    pwmSetFrequency(BUZZ_PWM_CHANNEL, BUZZ_FREQ);
    pwmSetDutyCycle(BUZZ_PWM_CHANNEL, BUZZ_DUTY);
    pwmWrite(BUZZ_PWM_CHANNEL, 0); // 初始关闭
}

void car_beep_on(void) {
    pwmWrite(BUZZ_PWM_CHANNEL, 1); // 开启蜂鸣器
}

void car_beep_off(void) {
    pwmWrite(BUZZ_PWM_CHANNEL, 0); // 关闭蜂鸣器
}



void IRAvoidInit(void) {
    wiringXExport(OB1_OUT); 
    wiringXSetMode(OB1_OUT, INPUT);
}

#define AVOID_R_IO wiringXRead(OB1_OUT)
#define AVOID_L_IO wiringXRead(OB1_OUT) 

void AVoidRun(void) {
    // 无障碍情况
    if (AVOID_R_IO == BARRIER_N && AVOID_L_IO == BARRIER_N) {
        car_forward(70);
        printf("go forward!\n");
        car_beep_off();
        car_led_off();
    }
    // 同时两边有障碍
    else if (AVOID_R_IO == BARRIER_Y && AVOID_L_IO == BARRIER_Y) {
        car_beep_on();
        car_led_on();
        car_brake();
        usleep(300 * 1000);
        car_backward(60);
        usleep(400 * 1000);
        car_brake();
        usleep(300 * 1000);
        car_turn_left(50);
        printf("go left!\n");
        usleep(400 * 1000);
        usleep(50 * 1000);
    }
    // 左边有障碍
    else if (AVOID_L_IO == BARRIER_Y && AVOID_R_IO == BARRIER_N) {
        car_beep_on();
        car_led_on();
        car_brake();
        usleep(300 * 1000);
        car_backward(60);
        usleep(400 * 1000);
        car_brake();
        usleep(300 * 1000);
        car_turn_right(60);
        printf("go right!\n");
        usleep(500 * 1000);
        usleep(100 * 1000);
    }
    // 右边有障碍
    else if (AVOID_R_IO == BARRIER_Y && AVOID_L_IO == BARRIER_N) {
        car_beep_on();
        car_led_on();
        car_brake();
        usleep(300 * 1000);
        car_backward(60);
        usleep(400 * 1000);
        car_brake();
        usleep(300 * 1000);
        car_turn_left(50);
        printf("go left!\n");
        usleep(500 * 1000);
        usleep(100 * 1000);
    }
}
