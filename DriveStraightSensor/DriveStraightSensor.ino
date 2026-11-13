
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


// test zone 1

// test zone 2

void driveLeftForward(int speed){
    leftMotor.setSpeed(speed);
    leftMotor.move();
}

void driveRightForward(int speed){
    rightMotor.setSpeed(speed);
    rightMotor.move();
}

// test zone 2

// test zone 3

void stopMotors(){
    leftMotor.stop();
    rightMotor.stop();
}

// test zone 3


// test zone 4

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

// test zone 4

// test zone 5

bool rightCorrected = false;

void loop(){

    
    if(leftSensor.read() < 40){
        driveLeftForward(85);
        driveRightForward(60);
        rightCorrected = false;
    }
    else if(rightSensor.read() < 40){
        driveRightForward(85);
        driveLeftForward(60);
        rightCorrected = true;
    }
    else {
        if(rightCorrected){
            driveRightForward(73);
            driveLeftForward(80);
        }
        else{
            driveLeftForward(73);
            driveRightForward(80);
            
        }
    }
}

// test zone 5