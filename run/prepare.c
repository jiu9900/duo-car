#include "gjn.h"
#include <stdio.h>
#include <wiringx.h>
#include <unistd.h>
#include <stdlib.h>


#define M1_IN1    378  // GP2 (物理引脚4)
#define M1_IN2    377  // GP3 (物理引脚5)
#define M1_PWM    370  // PWM4 (物理引脚12)

#define M2_IN1    375  // GP6 (物理引脚9)
#define M2_IN2    373  // GP8 (物理引脚11)
#define M2_PWM    374  // PWM8 (物理引脚10)

#define TRACK_L   425  // GP10 (物理引脚14)
#define TRACK_R   426  // GP11 (物理引脚15)

#define BT_TX     496  // GP12 (物理引脚16)
#define BT_RX     497  // GP13 (物理引脚17)

#define IR_OB1_OUT 503 // GP16 (物理引脚21)
#define IR_OB1_VCC 504 // GP17 (物理引脚22)

#define IR_OB2_VCC1 502 // GP18 (物理引脚24)
#define IR_OB2_VCC2 505 // GP19 (物理引脚25)

void hardware_init() {
    if(wiringXSetup("milkv_duo", NULL) == -1) {
        exit(1);
    }


    int motor_pins[] = {M1_IN1, M1_IN2, M2_IN1, M2_IN2};
    const char* motor_names[] = {"M1_IN1", "M1_IN2", "M2_IN1", "M2_IN2"};
    for(int i=0; i<4; i++) {
        if(wiringXValidGPIO(motor_pins[i]) != 0) {
            printf("错误：%s (GPIO%d) 无效\n", motor_names[i], motor_pins[i]);
            exit(1);
        }
        pinMode(motor_pins[i], PINMODE_OUTPUT);
        printf("%s 设置为输出模式\n", motor_names[i]);
    }


    int pwm_pins[] = {M1_PWM, M2_PWM};
    const char* pwm_names[] = {"M1_PWM", "M2_PWM"};
    for(int i=0; i<2; i++) {
        if(wiringXPWMCheck(pwm_pins[i]) != 0) {
            printf("错误：%s (PWM通道%d) 无效\n", pwm_names[i], pwm_pins[i]);
            exit(1);
        }
        pinMode(pwm_pins[i], PINMODE_PWM);
        pwmSetPeriod(pwm_pins[i], 20000);  
        pwmSetDutyCycle(pwm_pins[i], 0);   
        printf("%s 初始化为PWM模式\n", pwm_names[i]);
    }


    int track_pins[] = {TRACK_L, TRACK_R};
    const char* track_names[] = {"TRACK_L", "TRACK_R"};
    for(int i=0; i<2; i++) {
        if(wiringXValidGPIO(track_pins[i]) != 0) {
            printf("错误：%s (GPIO%d) 无效\n", track_names[i], track_pins[i]);
            exit(1);
        }
        pinMode(track_pins[i], PINMODE_INPUT);
        printf("%s 设置为输入模式\n", track_names[i]);
    }

    system("duo-pinmux -w GP13/UART0_RX");  // 设置GP13为UART0_RX
    printf("蓝牙UART引脚复用设置完成\n");


    // 避障传感器1（OUT引脚输入，VCC引脚输出）
    pinMode(IR_OB1_OUT, PINMODE_INPUT);
    pinMode(IR_OB1_VCC, PINMODE_OUTPUT);
    digitalWrite(IR_OB1_VCC, 1);  
    
    // 避障传感器2（VCC引脚输出）
    pinMode(IR_OB2_VCC1, PINMODE_OUTPUT);
    pinMode(IR_OB2_VCC2, PINMODE_OUTPUT);
    digitalWrite(IR_OB2_VCC1, 1); 
    digitalWrite(IR_OB2_VCC2, 1);

}


void pwm_test() {
    printf("\nPWM测试开始...\n");
    for(int duty=0; duty<=100; duty+=20) {
        pwmSetDutyCycle(M1_PWM, duty);
        pwmSetDutyCycle(M2_PWM, duty);
        usleep(1000000);
    }
    pwmSetDutyCycle(M1_PWM, 0);
    pwmSetDutyCycle(M2_PWM, 0);
}

int main() {
    hardware_init();
    pwm_test();
    return 0;
}