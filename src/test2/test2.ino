#include <ESP32Servo.h>

Servo bigBoy;

const int actuatorPin = 32;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("Initializing L16");

    bigBoy.setPeriodHertz(50);

    bigBoy.attach(actuatorPin, 1000, 2000);

    Serial.printf("Servo attached: %s\n",
                  bigBoy.attached() ? "YES" : "NO");

    delay(1000);

    Serial.println("Retracting");
    bigBoy.writeMicroseconds(1000);
}

void loop() {
    Serial.println("Extending");
    bigBoy.writeMicroseconds(2000);
    delay(5000);

    Serial.println("Retracting");
    bigBoy.writeMicroseconds(1000);
    delay(5000);
}
