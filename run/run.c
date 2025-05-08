#include <wiringX.h>
#include "gjn.h"
#include "move.h"
#include <unistd.h> // for usleep

void setup_line_sensor() {
    pinMode(LEFT_SENSOR, INPUT);
    pinMode(RIGHT_SENSOR, INPUT);
}

void swing_seek_line() {
    int left_state = digitalRead(LEFT_SENSOR);
    int right_state = digitalRead(RIGHT_SENSOR);

    if (left_state == LOW && right_state == LOW) {
        move_forward(); // 正常前进
    } else if (left_state == LOW && right_state == HIGH) {
        turn_right_soft(); // 摆头右修
    } else if (left_state == HIGH && right_state == LOW) {
        turn_left_soft(); // 摆头左修
    } else {
        // 都未检测到黑线，轻微摆头尝试找线
        stop_motor();
        usleep(100000);
        turn_left_soft();
        usleep(150000);
        turn_right_soft();
        usleep(150000);
    }

    usleep(50000); 
}

int main() {
    setup_motor_pins();
    setup_line_sensor();

    while (1) {
        swing_seek_line();
    }

    return 0;
}
