
#include "Motor.h"


Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Motor motor = Motor(AFMS, 3); // Make sure to put Motor wires in the correct port.

void setup(){
    Serial.begin(115200);
    
}

void loop(){
    Serial.println("Running...");
    motor.setSpeed(100);
    motor.move();
}