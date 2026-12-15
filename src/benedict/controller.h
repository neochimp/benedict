#ifndef CONTROLLER_H
#define CONTROLLER_H

class controller{
    public: 
        controller(float kp, float kd, float dScale, int threshold, int baseline, int pin);
        float update(int sensorValueRaw);
        void calibrate(int samples);
    private:
        int _pin;
        float _kp;
        float _kd;
        float _dScale;
        int _baseline;
        float _threshold;
        int _sensorValue;
        int _prevSensorValue;
        unsigned long _prevTime;
        bool _isFirstRun;
};

#endif
