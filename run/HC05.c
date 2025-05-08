#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "gjn.h"
#include "move.h"
#define BUF_SIZE 64

uint8_t speed = 50;  // 添加全局速度变量

// 初始化UART串口
int uart_init(const char* device) {
    int uart_fd = serial_open(device, 9600, 0);
    if (uart_fd < 0) {
        perror("Error opening serial port");
        return -1;
    }
    return uart_fd;
}

// 初始化GPIO和PWM
void hardware_init() {
    // 初始化电机控制引脚
    pinMode(M1_IN1, OUTPUT);
    pinMode(M1_IN2, OUTPUT);
    pinMode(M2_IN1, OUTPUT);
    pinMode(M2_IN2, OUTPUT);
    
    
    // 设置PWM频率
    set_pwm_frequency(M1_PWM, 1000);
    set_pwm_frequency(M2_PWM, 1000);
}

void process_bluetooth_command(const char* command) {
    if(strcmp(command, "ONA") == 0) {
        printf("go forward!\n");
        move_forward();
        pwmWrite(M1_PWM, speed);
        pwmWrite(M2_PWM, speed);
    }
    else if(strcmp(command, "ONB") == 0) {
        printf("go back!\n");
        move_backward();
        pwmWrite(M1_PWM, speed);
        pwmWrite(M2_PWM, speed);
    }
    else if(strcmp(command, "ONC") == 0) {
        printf("go left!\n");
        move_left();
        pwmWrite(M1_PWM, speed);
        pwmWrite(M2_PWM, speed);
    }
    else if(strcmp(command, "OND") == 0) {
        printf("go right!\n");
        move_right();
        pwmWrite(M1_PWM, speed);
        pwmWrite(M2_PWM, speed);
    }
    else if(strcmp(command, "ONF") == 0 || strcmp(command, "ONE") == 0) {
        stop_motor();
    }
}

int main() {
    int uart_fd = uart_init("/dev/ttyS1");
    if(uart_fd < 0) return -1;

    hardware_init();
    
    char buffer[BUF_SIZE] = {0};
    int bytes_read = 0;

    while(1) {
        bytes_read = serial_read(uart_fd, buffer, BUF_SIZE-1, 100);
        if(bytes_read > 0) {
            buffer[bytes_read] = '\0';
            
            if(bytes_read == 3 || bytes_read == 4) {
                process_bluetooth_command(buffer);
            }
            
            memset(buffer, 0, BUF_SIZE);
        }
        usleep(10000);
    }

    serial_close(uart_fd);
    return 0;
}