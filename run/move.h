#ifndef MOVE_H
#define MOVE_H

#include <wiringX.h>  // 使用 wiringX 库
#include "gjn.h"       // 包含你的引脚配置

// 小车的运动方向控制
void move_forward();  // 向前移动
void move_backward(); // 向后移动
void move_left();     // 向左转
void move_right();    // 向右转
void stop_motor();    // 停止运动

// 控制电机的方向
void set_motor_left_forward();  // 左轮前进
void set_motor_left_backward(); // 左轮后退
void set_motor_right_forward(); // 右轮前进
void set_motor_right_backward(); // 右轮后退

// 黑线循迹控制
void line_follower(); // 控制循迹

#endif
