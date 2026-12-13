#include <ESP32Servo.h>
#define NUM_SERVOS 4
#define SERVO_MIN 80
#define SERVO_MAX 120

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
}

void loop() {
  delay(100);

  int rawValue1 = analogRead(flexPin1);
  int rawValue2 = analogRead(flexPin2);
  int rawValue3 = analogRead(flexPin3);
  float voltage = analogReadMilliVolts(flexPin1) / 1000.0;

  Serial.print("1: ");
  Serial.print(rawValue1);
  Serial.print(" | 2: ");
  Serial.print(rawValue2);
  Serial.print(" | 3: ");
  Serial.println(rawValue3);
 
  int jumpInterval = 30;
  
  if (rawValue2 < 2000){
    react = true;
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

}
