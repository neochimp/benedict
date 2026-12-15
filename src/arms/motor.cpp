#include "motor.h"
#include <Arduino.h>

#define MOTOR_LENGTH_MS 7000 //time for one full extend or retract

Motor::Motor(int pinA, int pinB){
    _pinA = pinA;
    _pinB = pinB;
    _moving = false;
    _timeStart = 0;
    _state = IDLE;
    Serial.println("MOTOR CONSTRUCTED");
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
    _state = IDLE;
    Serial.print(_pinA);
    Serial.println(": stop");
}

void Motor::extend(){
    setSpeed(200);
    _state = EXTENDING;
    _timeStart = millis();
    Serial.print(_pinA);
    Serial.println(": extend");
}

void Motor::retract(){
    setSpeed(-200);
    _state = RETRACTING;
    _timeStart = millis();
    Serial.print(_pinA);
    Serial.println(": retract");
}

void Motor::poke(){
    if(_state != IDLE) return;
    extend();
}

void Motor::update(){
    if(_state == IDLE) return;

    if(millis() - _timeStart >= MOTOR_LENGTH_MS){
        if(_state == EXTENDING){
            retract();
        }else{
            stop();
        }
    }
}
