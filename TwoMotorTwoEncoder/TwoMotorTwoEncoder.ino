#include "Motor.h"
#include "Encoder.h"

Adafruit_MotorShield AFMS = Adafruit_MotorShield();

Encoder encoder1;
Encoder encoder2;
Motor motor1 = Motor(1);
Motor motor2 = Motor(2);

void setup(){
    Serial.begin(115200);
    encoder1.begin(13, 12);
    encoder2.begin(11, 10);
    attachInterrupt(13, interrupt1, RISING)
}

void loop(){}

