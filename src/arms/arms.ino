#include "motor.h"
#include <ESP32Servo.h>

//if usb c is facing you
Motor motor1(27, 26); //bottom left
Motor motor2(25, 33); //top left
Motor motor3(21, 19); //top right
Motor motor4(18, 5);  //bottom right
Servo bigBoy;
const int actuatorPin = 32;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Starting servo");
  ESP32PWM::allocateTimer(0);
  bigBoy.setPeriodHertz(50);
  bigBoy.attach(actuatorPin, 1000, 2000);
  Serial.println("servo initialized");

  motor1.begin();
  motor2.begin();
  motor3.begin();
  motor4.begin();
  Serial.println("Motors initialized");
  bigBoy.writeMicroseconds(1000);
}

void loop() {
  Serial.println("retracting");
  motor1.setSpeed(-200);
  motor2.setSpeed(-200);
  motor3.setSpeed(-200);
  motor4.setSpeed(-200);
  bigBoy.writeMicroseconds(1000);
  delay(3000);
  Serial.println("extending");
  motor1.setSpeed(200);
  motor2.setSpeed(200);
  motor3.setSpeed(200);
  motor4.setSpeed(200);
  bigBoy.writeMicroseconds(1500);
  delay(3000);
  Serial.println("stop");
  motor1.stop();
  motor2.stop();
  motor3.stop();
  motor4.stop();
  delay(3000);
}
