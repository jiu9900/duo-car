#ifndef GJN_H
#define GJN_H

#define INPUT  0
#define OUTPUT 1

// 电机 M1 控制引脚
#define M1_IN1 2   // GP2, 电机M1输入1, pin 4
#define M1_IN2 3   // GP3, 电机M1输入2, pin 5
#define M1_PWM 9   // GP9, 电机M1 PWM,   pin 12

// 电机 M2 控制引脚
#define M2_IN1 6   // GP6, 电机M2输入1, pin 9
#define M2_IN2 8   // GP8, 电机M2输入2, pin 11
#define M2_PWM 7  // GP7, 电机M2 PWM,   pin 10

// 黑线循迹传感器引脚
#define LEFT_SENSOR  10  // GP10, 左循迹, pin 14
#define RIGHT_SENSOR 11  // GP11, 右循迹, pin 15

//蜂鸣器引脚
#define BUZZ_IO   4   
#define BUZZ_VCC  5 

// 蓝牙通信引脚
#define BT_TX 12   // GP12, TXD, pin 16
#define BT_RX 13   // GP13, RXD, pin 27

// 红外避障1
#define OB1_OUT 16 // GP16, OUT, pin 21
#define OB1_VCC 17 // GP17, VCC, pin 22

// 红外避障2
#define OB2_VCC1 18 // GP18, VCC, pin 24
#define OB2_VCC2 19 // GP19, VCC, pin 25

#endif
