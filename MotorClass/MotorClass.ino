
#include "Motor.h"


Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Motor motor = Motor(AFMS, 3); // Make sure to put Motor wires in the correct port.

void setup(){
    Serial.begin(115200);
    if (!AFMS.begin()) {
        Serial.println("Could not find Motor Shield. Check wiring.");
        while (1);
  }
}

void loop(){
    Serial.println("Running...");
    motor.setSpeed(100);
    motor.move();
}