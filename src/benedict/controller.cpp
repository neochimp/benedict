#include "controller.h"
#include <Arduino.h>

controller::controller(float kp, float kd, float dScale, int threshold, int baseline, int pin) {
    _pin = pin;
    _kp = kp;
    _kd = kd;
    _dScale = dScale;
    _baseline = baseline;
    _threshold = threshold;
    _sensorValue = 0;
    _prevSensorValue = 0;
    _prevTime = 0;
    _isFirstRun = true;
}

float controller::update(int sensorValueRaw){
    unsigned long currTime = millis();
    _sensorValue = sensorValueRaw - _baseline;
    
    double derivative = 0.0;
    if(_isFirstRun){
        _isFirstRun = false;
    }else {
        double dt = (double)(currTime - _prevTime);
        if(dt > 0.0){
            derivative = (_sensorValue - _prevSensorValue)/dt;
        }
    }

    _prevSensorValue = _sensorValue;
    _prevTime = currTime;

    float pRatio = fabsf(_sensorValue) / _dScale;
    pRatio = constrain(pRatio, 0.0f, 1.0f);

    float dRatio = fabsf(derivative) / _kd;
    dRatio = constrain(dRatio, 0.0f, 1.0f);

    float totalGain = _kp + _kd;
    if(totalGain <= 0.0f) return 0.0f;

    float output = ((_kp * pRatio) + (_kd * dRatio) / totalGain);


    return constrain(output, 0.0f, 1.0f);
}

void controller::calibrate(int samples){
    long total = 0;
    Serial.println("Calibrating Sensor...");
    for(int i = 0; i < samples; i++){
        total += analogRead(_pin);
        delay(5);
    }
    _baseline = total/samples;

    _sensorValue = 0;
    _prevSensorValue = 0;
    _prevTime = millis();
    _isFirstRun = true;

    Serial.print("Calibrated Baseline: ");
    Serial.println(_baseline);

}
