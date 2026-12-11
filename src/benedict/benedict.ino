#include <ESP32Servo.h>
#define NUM_SERVOS 4

Servo servos[NUM_SERVOS];
const int servoPins[NUM_SERVOS] = {5, 18, 19, 21};
const int flexPin1 = 34; // ADC1 pin
const int flexPin2 = 35; // ADC1 pin
const int flexPin3 = 32; // ADC1 pin

int pos = 0;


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
  }

  servos[1].write(0);
  servos[0].write(0);  
  servos[2].write(0);
  servos[3].write(0);

}

void loop() {
  delay(200);
  //servo1.write(180);
  
  //for (pos = 0; pos <= 180; pos+=2) {
  //  servos[1].write(pos);
  //  servos[0].write(180-pos);
  //}
  //servos[0].write(random(0, 180));
  //servos[1].write(random(0, 180));
  //servos[2].write(random(0, 180));
  //servos[3].write(random(0, 180));
  
  int rawValue1 = analogRead(flexPin1);
  int rawValue2 = analogRead(flexPin2);
  int rawValue3 = analogRead(flexPin3);
  float voltage = analogReadMilliVolts(flexPin1) / 1000.0;

  Serial.print("Raw: ");
  Serial.print(rawValue1);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 2);
  Serial.println(" V");

  float bendPercent1 = 1 - rawValue1/4095.0;
  float bendPercent2 = 1 - rawValue2/4095.0;
  float bendPercent3 = 1 - rawValue3/4095.0;
  //servos[0].write(bendPercent*180.0);
  //servos[1].write(bendPercent*180.0);
  //servos[2].write(bendPercent*180.0);
  //servos[3].write(bendPercent*180.0);
  
  servos[0].write(bendPercent1*180.0);
  servos[1].write(bendPercent2*180.0);
  servos[2].write(bendPercent3*180.0);
  servos[3].write(0);
}
