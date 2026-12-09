
#include "Motor.h"
#include "Encoder.h"
#include "Sensor.h"
//#include "Bluetooth.h"
#include "Bluetooth32.h"

#define LEFTSHUT A2 // A2
#define FRONTSHUT A1
#define RIGHTSHUT A0 // A0

#define leftA 9 // 9
#define rightA 5 // 5
#define leftB 10 // 10
#define rightB 6 // 6

#define TURNRADIUS 56.95 // 55.5 is actual dist
#define MMPERDEG 90.0 / 56.95

// test zone 1

Adafruit_MotorShield AFMS = Adafruit_MotorShield();

Motor leftMotor; // 4
Motor rightMotor; // 1

Adafruit_VL53L1X sensorPart1 = Adafruit_VL53L1X(LEFTSHUT);
Adafruit_VL53L1X sensorPart2 = Adafruit_VL53L1X(RIGHTSHUT);
Adafruit_VL53L1X sensorPart3 = Adafruit_VL53L1X(FRONTSHUT);



Sensor leftSensor;
Sensor rightSensor;
Sensor frontSensor;

Encoder leftEncoder;
Encoder rightEncoder;
Bluetooth blue;



void leftEncoderTick(){
    leftEncoder.tickInterrupt();
}

void rightEncoderTick(){
    rightEncoder.tickInterrupt();
}

void driveLeftForward(int speed){
    leftMotor.setSpeed(speed);
    leftMotor.move();
}

void driveRightForward(int speed){
    rightMotor.setSpeed(speed);
    rightMotor.move();
}

void driveLeftBackward(int speed){
    leftMotor.setSpeed(-speed);
    leftMotor.move();
}

void driveRightBackward(int speed){
    rightMotor.setSpeed(-speed);
    rightMotor.move();
}

double encoderToDegree(double leftDist, double rightDist){

    double newLeftDist = std::fmod(leftDist, TURNRADIUS);
    double newRightDist = std::fmod(rightDist, TURNRADIUS);

    double magnitude = sqrt((newLeftDist*newLeftDist) + (newRightDist*newRightDist));
    magnitude *= PI;
    
    blue.printVal("Magnitude: ", magnitude);
    double degree = magnitude * MMPERDEG;

    if(leftDist < rightDist){
        degree *= -1;
    }

    return degree;
}


void turnLeft(int speed){
    double initialLeftDist = leftEncoder.getDistance();
    double initialRightDist = rightEncoder.getDistance();

    leftEncoder.resetDistance();
    rightEncoder.resetDistance();

    leftMotor.setSpeed(-speed);
    rightMotor.setSpeed(speed);
    
    while(abs(leftEncoder.getDistance()) + abs(rightEncoder.getDistance()) < TURNRADIUS * 2.0){
        leftMotor.move();
        rightMotor.move();
    }

    double leftOffset = TURNRADIUS - abs(leftEncoder.getDistance());
    double rightOffset = TURNRADIUS - rightEncoder.getDistance();

    leftEncoder.setDistance(initialLeftDist - leftOffset);
    rightEncoder.setDistance(initialRightDist - rightOffset);
}

void turnRight(int speed, double targetDistance){

    double initialLeftDist = leftEncoder.getDistance();
    double initialRightDist = rightEncoder.getDistance();

    blue.printVal("Initial Left: ", initialLeftDist);
    blue.printVal("Initial Right: ", initialRightDist);



    leftMotor.setSpeed(speed);
    rightMotor.setSpeed(-speed);

    double current_degrees = encoderToDegree(leftEncoder.getDistance(), rightEncoder.getDistance());
    
    while(current_degrees <= 90){
        blue.printVal("Degrees: ", encoderToDegree(leftEncoder.getDistance(), rightEncoder.getDistance()));
        leftMotor.move();
        rightMotor.move();
        current_degrees = encoderToDegree(leftEncoder.getDistance(), rightEncoder.getDistance());
    }

    stopMotors();


    blue.printVal("After turn Left: ", leftEncoder.getDistance());
    blue.printVal("After turn Right: ", rightEncoder.getDistance());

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

    blue.blueSetup();

    
    if(!AFMS.begin()){ // Make sure motor battery is plugged in.
        Serial.println("AFMS Failed to boot!");
    }

    leftMotor.begin(AFMS.getMotor(4));
    rightMotor.begin(AFMS.getMotor(1));
    leftEncoder.begin(leftA, leftB);
    rightEncoder.begin(rightA, rightB, true);

    attachInterrupt(leftA, leftEncoderTick, RISING);
    attachInterrupt(rightA, rightEncoderTick, RISING);
    
    pinMode(LEFTSHUT, OUTPUT);
    pinMode(FRONTSHUT, OUTPUT);
    pinMode(RIGHTSHUT, OUTPUT);
    
    
    leftSensor.setShutdown(LEFTSHUT);
    rightSensor.setShutdown(RIGHTSHUT);
    frontSensor.setShutdown(FRONTSHUT);

    leftSensor.turnOff();
    rightSensor.turnOff();
    frontSensor.turnOff();
    delay(1000);

    leftSensor.turnOn();
    delay(100);
    leftSensor.begin(&sensorPart1, 0x30);
    delay(100);

    rightSensor.turnOn();
    delay(100);
    rightSensor.begin(&sensorPart2, 0x31);
    delay(100);

    frontSensor.turnOn();
    delay(100);
    frontSensor.begin(&sensorPart3, 0x32);
}


const int maxDist = 120, minDist = 120;

int sensorCorrection = 0;
int encoderCorrection = 0;

int majorEncoderCorrection = 20;
int minorEncoderCorrection = 5;
int majorSensorCorrection = 20;
int minorSensorCorrection = 10;

int turnDist = 57;

int leftSpeed = 75;
int rightSpeed = 75;
bool running = false;
bool debugEncoders = false;
bool debugSensors = false;
bool adjustUp = false;
bool adjustDown = false;
bool turn = false;

void loop(){


    float leftDist = leftEncoder.getDistance();
    float rightDist = rightEncoder.getDistance();
    

    int input = blue.getButtonPressed(); 

    if(input == 5){
        adjustUp = true;
    }

    if(input == 6){
        adjustDown = true;
    }
    if(input == 8){
        turn = true;
    }

    if(adjustUp){
        turnDist += 1;
        blue.printVal("Turn Dist: ", turnDist);
        adjustUp = false;
    }

    if(adjustDown){
        turnDist -= 1;
        blue.printVal("Turn Dist: ", turnDist);
        adjustDown = false;
    }

    if(turn){
        turnRight(50, turnDist);
        blue.printVal("Turn Dist: ", turnDist);
        turn = false;
    }

    Serial.println(encoderToDegree(-56.95, 56.95));
    

}
