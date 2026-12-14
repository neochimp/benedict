#include "motor.h"

Motor::Motor(int pinA, int pinB){
    _pinA = pinA;
    _pinB = pinB;
}

void Motor::begin(){
    pinMode(_pinA, OUTPUT);
    pinMode(_pinB, OUTPUT);
    stop();
}

void Motor::setSpeed(int speed){
    speed = constrain(speed, -255, 255);

    if(speed > 0){
        analogWrite(_pinA, speed);
        analogWrite(_pinB, 0);
    }else if(speed < 0){
        analogWrite(_pinA, 0);
        analogWrite(_pinB, -speed);
    }else{
        stop();
    }
}

void Motor::stop(){
    analogWrite(_pinA, 0);
    analogWrite(_pinB, 0);
}
