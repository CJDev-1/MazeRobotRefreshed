
#include <Adafruit_TinyUSB.h>
#include <Adafruit_MotorShield.h>


Adafruit_MotorShield AFMS = Adafruit_MotorShield();

Adafruit_DCMotor *myMotor = AFMS.getMotor(3);

void setup(){
    Serial.begin(115200);
    if (!AFMS.begin()) {
        Serial.println("Could not find Motor Shield. Check wiring.");
        while (1);
  }

    myMotor->setSpeed(50);
    myMotor->run(FORWARD);
    myMotor->run(RELEASE);
    
}

void loop(){
    Serial.println("Running!");    
    myMotor->run(FORWARD);

}