#ifndef MOTOR_H
#define MOTOR_H
#include <Arduino.h>


class Motor {
public:
    Motor(int pinA, int pinB);

    void begin();
    void setSpeed(int speed);
    void stop();

private:
    int _pinA;
    int _pinB;
};

#endif
