#include "gjn.h"
#include "prepare.h"
#include "HC05.h"
#include "ira.h"
#include "move.h"
#include "string.h"
#include <stdio.h>
#include <stdint.h>   
#include <unistd.h>
#include <wiringx.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

// 模式定义
typedef enum {
    MODE_BLUETOOTH,  
    MODE_TRACKING,   
    MODE_AVOIDANCE  
} RobotMode;

RobotMode current_mode = MODE_BLUETOOTH;  // 默认模式
uint8_t speed = 50;

void System_Init(void) {
    delay_init();
    Motor_Init();
    USART1_Init(115200);
    USART2_Init(115200);
    IRSearchInit();
    IRAvoidInit();
    Ultrasonic_Init();
    KeyScan_Init();
    printf("System Init Complete\r\n");
}

void Mode_Switch_Handler(const char* command) {
    if(strcmp(command, "MODE_TRACK") == 0) {
        current_mode = MODE_TRACKING;
        printf("Enter Tracking Mode\r\n");
        ZYSTM32_brake(100);  
    }
    else if(strcmp(command, "MODE_AVOID") == 0) {
        current_mode = MODE_AVOIDANCE;
        printf("Enter Avoidance Mode\r\n");
        ZYSTM32_brake(100);
    }
    else if(strcmp(command, "MODE_BT") == 0) {
        current_mode = MODE_BLUETOOTH;
        printf("Enter Bluetooth Mode\r\n");
        ZYSTM32_brake(100);
    }
}

void HC05_Handler(void) {
    if(USART2_RX_STA & 0x8000) {
        uint8_t reclen = USART2_RX_STA & 0x7FFF;
        USART2_RX_BUF[reclen] = 0;
        
        // 模式切换命令处理
        if(strstr((char*)USART2_RX_BUF, "MODE_")) {
            Mode_Switch_Handler((const char*)USART2_RX_BUF);
        }
        // 蓝牙控制命令处理
        else if(current_mode == MODE_BLUETOOTH) {
            if(strcmp((char*)USART2_RX_BUF, "ONA") == 0) {
                ZYSTM32_run(speed,100);
                u2_printf("go forward!");
            }
            else if(strcmp((char*)USART2_RX_BUF, "ONB") == 0) {
                ZYSTM32_back(speed,100);
                u2_printf("go back!");
            }
            else if(strcmp((char*)USART2_RX_BUF, "ONC") == 0) {
                ZYSTM32_left(speed,100);
                u2_printf("go left!");
            }
            else if(strcmp((char*)USART2_RX_BUF, "OND") == 0) {
                ZYSTM32_right(speed,100);
                u2_printf("go right!");
            }
            else if(strcmp((char*)USART2_RX_BUF, "ONF") == 0 || strcmp((char*)USART2_RX_BUF, "ONE") == 0) {
                ZYSTM32_brake(100);
                u2_printf("stop!");
            }
        }
        USART2_RX_STA = 0;
    }
}

int main(void) {
    System_Init();
    
    while(1) {
        switch(current_mode) {
            case MODE_BLUETOOTH:
                HC05_Handler();  
                KeyScan_Handler(); 
                break;
                
            case MODE_TRACKING:
                SearchRun();     
                UltrasonicWave_Run(); 
                break;
                
            case MODE_AVOIDANCE:
                IRAvoid_Run();   
                UltrasonicWave_Run(); 
                break;
        }
        delay_ms(10);
    }
}