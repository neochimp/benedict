#include "motor.h"
#include <ESP32Servo.h>

#define NUM_MOTORS 4
#define MOTOR_LENGTH_MS 7000 //time for one full extend or retract
//if usb c is facing you
Motor motor[1] = {
  //{27, 26},   //bottom left
  {25, 33},   //top left
  //{21, 19},   //top right right
  //{18, 5},    //bottom right
};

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

  for(int i = 0; i < NUM_MOTORS; i++){
    motor[i].begin();
  }
  Serial.println("Motors initialized");
  bigBoy.writeMicroseconds(1000);
  extend_all();
  retract_all();
  //motor[0].setSpeed(-200);
  //delay(2000);
}

void loop() {
  /*
  Serial.println("retracting");
  for(int i = 0; i < NUM_MOTORS; i++){
    motor[i].setSpeed(-200);
  }
  bigBoy.writeMicroseconds(1000);
  delay(3000);

  Serial.println("extending");
  for(int i = 0; i < NUM_MOTORS; i++){
    motor[i].setSpeed(200);
  }
  bigBoy.writeMicroseconds(1500);
  delay(3000);

  Serial.println("stop");
  for(int i = 0; i < NUM_MOTORS; i++){
    motor[i].stop();
  }
  delay(3000);
  */
}

static void extend_all(){
  for(int i = 0; i < NUM_MOTORS; i++){
    motor[i].setSpeed(200);
  }

  delay(MOTOR_LENGTH_MS);

  for(int i = 0; i < NUM_MOTORS; i++){
    motor[i].stop();
  }
}

static void retract_all(){
  for(int i = 0; i < NUM_MOTORS; i++){
    motor[i].setSpeed(-200);
  }

  delay(MOTOR_LENGTH_MS);

  for(int i = 0; i < NUM_MOTORS; i++){
    motor[i].stop();
  }
}
