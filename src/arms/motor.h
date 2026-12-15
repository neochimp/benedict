#ifndef MOTOR_H
#define MOTOR_H
#include <Arduino.h>


class Motor {
public:
    Motor(int pinA, int pinB);

    void begin();
    void setSpeed(int speed);
    void stop();
    void extend();
    void retract();
    void update();
    void poke();

private:
    enum MotorState {
        IDLE,
        EXTENDING,
        RETRACTING
    };

    int _pinA;
    int _pinB;
    bool _moving;
    unsigned long _timeStart;
    MotorState _state;
};

#endif
