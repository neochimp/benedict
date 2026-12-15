#include <ESP32Servo.h>
#include "controller.h"

#define NUM_SERVOS 4
#define SERVO_MIN 90
#define SERVO_MAX 120
#define THRESHOLD 3000

Servo servos[NUM_SERVOS];
const int servoPins[NUM_SERVOS] = {5, 18, 19, 21};
const int flexPin1 = 34; // ADC1 pin
const int flexPin2 = 35; // ADC1 pin
const int flexPin3 = 32; // ADC1 pin

int pos = 0;
// servo position 80 = neutral
// servo position 120 = maxa
int servoPosition[NUM_SERVOS];
bool react = false;

controller flexController1(0.7, 0.3, 1500, THRESHOLD, 4095, flexPin1);
controller flexController2(0.7, 0.3, 1500, THRESHOLD, 4095, flexPin2);
controller flexController3(0.7, 0.3, 1500, THRESHOLD, 4095, flexPin3);

void setup() {
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  Serial.begin(115200);
  analogReadResolution(12); // 0 - 4095

  for (int i = 0; i < NUM_SERVOS; i++) {
    servos[i].setPeriodHertz(50);
    servos[i].attach(servoPins[i], 500, 2400);
    servos[i].write(SERVO_MIN);
  }

  flexController1.calibrate(1000);
  flexController2.calibrate(1000);
  flexController3.calibrate(1000);
}

void loop() {
  delay(100);

  int rawValue1 = analogRead(flexPin1);
  int rawValue2 = analogRead(flexPin2);
  int rawValue3 = analogRead(flexPin3);
  float voltage = analogReadMilliVolts(flexPin1) / 1000.0;

  float pd1 = flexController1.update(rawValue1);
  float pd2 = flexController2.update(rawValue2);
  float pd3 = flexController3.update(rawValue3);
  float pdAll = constrain((pd1 + pd2 + pd3)/3, 0.0f, 1.0f);
  int jumpInterval = pdAll*50;
  
  if (pdAll > 0.3){
    react = true;
    //Serial.println("AHHHHH!!!1");
  }else{
    react = false;
  }
  
  for(int i = 0; i < NUM_SERVOS; i++){
    if(react){
      servoPosition[i] += random(0, 2) ? jumpInterval : -jumpInterval;
    }else{
      servoPosition[i] -= 5;
    }
    servoPosition[i] = constrain(servoPosition[i], SERVO_MIN, SERVO_MAX);
    servos[i].write(servoPosition[i]);
  } 
  
  Serial.print("1: ");
  Serial.print(pd1);
  Serial.print(" | 2: ");
  Serial.print(pd2);
  Serial.print(" | 3: ");
  Serial.print(pd3);
  Serial.print(" | pd: ");
  Serial.println(pdAll);
  

}
