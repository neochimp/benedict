#include <ESP32Servo.h>

Servo actuator;
const int actuatorPin = 18; // Any PWM-capable GPIO pin

void setup() {
  // Allow allocation of all timers for ESP32Servo
  ESP32PWM::allocateTimer(0);
  actuator.setPeriodHertz(50); // Standard 50Hz RC servo frequency
  
  // Attach pin with 1000us (retracted) and 2000us (extended) limits
  actuator.attach(actuatorPin, 1000, 2000); 
}

void loop() {
  // Fully retract (1000 microseconds)
  actuator.writeMicroseconds(1000);
  delay(3000); // Wait for actuator to finish moving

  // Move to 50% midpoint (1500 microseconds)
  actuator.writeMicroseconds(1500);
  delay(3000);

  // Fully extend (2000 microseconds)
  actuator.writeMicroseconds(2000);
  delay(3000);
}
