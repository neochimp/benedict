#include "motor.h"
#include <ESP32Servo.h>

#define NUM_MOTORS 4
#define MOTOR_LENGTH_MS 7000 //time for one full extend or retract
//if usb c is facing you
Motor motor[NUM_MOTORS] = {
  {27, 26},   //bottom left
  {25, 33},   //top left
  {21, 19},   //top right right
  {18, 5},    //bottom right
};

Servo bigBoy;
const int actuatorPin = 32;

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("Starting servo");
  ESP32PWM::allocateTimer(0);
  bigBoy.setPeriodHertz(50);
  bigBoy.attach(actuatorPin, 1000, 2000);
  Serial.println("servo initialized");

  for(int i = 0; i < NUM_MOTORS; i++){
    motor[i].begin();
  }
  Serial.println("Motors initialized");
  bigBoy.writeMicroseconds(1000);
  retract_all();
}

void loop() {
  for(int i = 0; i < NUM_MOTORS; i++){
    motor[i].update();
  }

}

static void extend_all(){
  bigBoy.writeMicroseconds(2000);
  for(int i = 0; i < NUM_MOTORS; i++){
    motor[i].extend();
  }
}

static void retract_all(){
  bigBoy.writeMicroseconds(1000);
  for(int i = 0; i < NUM_MOTORS; i++){
    motor[i].retract();
  }
}
