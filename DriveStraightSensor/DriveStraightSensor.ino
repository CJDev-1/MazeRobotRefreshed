
#include "Motor.h"
#include "Sensor.h"

#define LEFTSHUT 13
#define RIGHTSHUT 11

// test zone 1

Adafruit_MotorShield AFMS = Adafruit_MotorShield();

Motor leftMotor; // 1
Motor rightMotor; // 4

Adafruit_VL53L1X sensorPart1 = Adafruit_VL53L1X(LEFTSHUT);
Adafruit_VL53L1X sensorPart2 = Adafruit_VL53L1X(RIGHTSHUT);
Sensor leftSensor;
Sensor rightSensor;




void driveLeftForward(int speed){
    leftMotor.setSpeed(speed);
    leftMotor.move();
}

void driveRightForward(int speed){
    rightMotor.setSpeed(speed);
    rightMotor.move();
}



void stopMotors(){
    leftMotor.stop();
    rightMotor.stop();
}


int clamp(int val, int upper, int lower){
    if (val > upper){
        return upper;
    }
    if (val < lower){
        return lower;
    }
    return val;
}


void setup(){
    Serial.begin(115200);
    Wire.begin();
    
    if(!AFMS.begin()){ // Make sure motor battery is plugged in.
        Serial.println("AFMS Failed to boot!");
    }

    leftMotor.begin(AFMS.getMotor(1));
    rightMotor.begin(AFMS.getMotor(4));
    
    
    pinMode(LEFTSHUT, OUTPUT);
    pinMode(RIGHTSHUT, OUTPUT);
    
    
    leftSensor.setShutdown(LEFTSHUT);
    rightSensor.setShutdown(RIGHTSHUT);
    

    leftSensor.turnOff();
    rightSensor.turnOff();
    delay(1000);

    leftSensor.turnOn();
    delay(100);
    leftSensor.begin(&sensorPart1, 0x30);
    delay(100);

    rightSensor.turnOn();
    delay(100);
    rightSensor.begin(&sensorPart2, 0x31);
    
}


int correctionCap = 10;
int correction = 0;


void loop(){

    int leftDist = leftSensor.read();
    int rightDist = rightSensor.read();
    
    if (leftDist > rightDist){
        correction = clamp(correction + 1, correctionCap, -correctionCap);
    }
    else{
        correction = clamp(correction - 1, correctionCap, -correctionCap);
    }

    driveLeftForward(100 - correction);
    driveRightForward(100 + correction);
}

