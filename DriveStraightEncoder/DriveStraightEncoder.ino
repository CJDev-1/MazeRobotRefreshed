
#include "Motor.h"
#include "Encoder.h"

#define LEFTSHUT 13
#define RIGHTSHUT 12

#define leftA 11
#define leftB 10
#define rightA 9
#define rightB 8

// test zone 1

Adafruit_MotorShield AFMS = Adafruit_MotorShield();

Motor leftMotor(AFMS, 1);
Motor rightMotor(AFMS, 3);

Encoder leftEncoder;

Encoder rightEncoder;

void leftTickInterrupt(){
    leftEncoder.tickInterrupt();}
void rightTickInterrupt(){
    rightEncoder.tickInterrupt()
}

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

    

}

// test zone 4

// test zone 5

bool rightCorrected = false;

void loop(){


    if(leftSensor.read() < 40){
        driveLeftForward(115);
        driveRightForward(85);
        rightCorrected = false;
    }
    else if(rightSensor.read() < 40){
        driveRightForward(115);
        driveLeftForward(85);
        rightCorrected = true;
    }
    else {
        if(rightCorrected){
            driveRightForward(92);
            driveLeftForward(107);
        }
        else{
            driveLeftForward(92);
            driveRightForward(107);
        }
    }


}

// test zone 5