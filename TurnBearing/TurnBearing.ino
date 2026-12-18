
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


#define TURNRADIUS 56.95
#define DISTPERDEG 90.0 / 56.95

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

struct Bearing{
    double left;
    double right;

    Bearing operator-(const Bearing &other) const {
        return {left - other.left, right - other.right};
    }
    
    Bearing operator+(const Bearing &other) const {
        return {left + other.left, right + other.right};
    } 
};


constexpr Bearing RIGHT90 = {TURNRADIUS, -TURNRADIUS};
constexpr Bearing LEFT90 = {-TURNRADIUS, TURNRADIUS};


void leftEncoderTick(){
    leftEncoder.tickInterrupt();
}

void rightEncoderTick(){
    rightEncoder.tickInterrupt();
}

Bearing getCurrentBearing(){
    Bearing currentBearing;
    currentBearing.left = leftEncoder.getDistance();
    currentBearing.right = rightEncoder.getDistance();
    return currentBearing;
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

    double degree = (leftDist - rightDist) * DISTPERDEG;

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

void turnRight(int speed){

    Bearing initialBearing = getCurrentBearing();



    leftMotor.setSpeed(speed);
    rightMotor.setSpeed(-speed);


    double dist = initialBearing.left - initialBearing.right;
    Bearing directionBearing;
    Bearing turnBearing = RIGHT90 - currentBearing;

    directionBearing.left = dist;
    directionBearing.right = -dist;
    
    if(turnBearing.left >= 0){
        // turn left wheel to to turn right
        leftMotor.setSpeed(speed);
    } else {
        // turn left wheel to the left, so that we're aligned to the right at the end.
        leftMotor.setSpeed(-speed);
    }

    if(turnBearing.right <= 0){
        rightMotor.setSpeed(-speed);
        
        } else {
        rightMotor.setSpeed(speed);
        }

    while(1){
        Bearing currentBearing = getCurrentBearing();
        
        if(abs(currentBearing.left - initialLeftDist) < abs(turnBearing.left)){
            leftMotor.move();
        } else {
            leftMotor.stop();
        }

        if(abs(currentBearing.right - initialRightDist) < abs(turnBearing.right)){
            rightMotor.move();
        } else {
            rightMotor.stop();
        }
        
        if(abs(currentBearing.left - initialLeftDist) >= turnBearing.left && abs(currentBearing.right - initialRightDist) >= turnBearing.right){
            break;
        }
    }
    
    
    while(1){
        Bearing currentBearing = getCurrentBearing();
        
        if(abs(currentBearing.left - initialLeftDist) < RIGHT90.left){
            leftMotor.move();
        } else {
            leftMotor.stop();
        }

        if(abs(currentBearing.right - initialRightDist) < RIGHT90.right){
            rightMotor.move();
        } else {
            rightMotor.stop();
        }
        
        if(abs(currentBearing.left - initialLeftDist) >= RIGHT90.left && abs(currentBearing.right - initialRightDist) >= RIGHT90.right){
            break;
        }
    }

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

int leftSpeed = 75;
int rightSpeed = 75;
bool running = false;
bool debugTurn = false;
bool debugSensors = false;

void loop(){

    int input = blue.getButtonPressed();

    
    if(input == 5){
        running = !running;
        leftEncoder.resetDistance();
        rightEncoder.resetDistance();
    }

    if(input == 1){
        debugTurn = true;

    }

    if (debugTurn){
        turnRight(50);
        debugTurn = false;
    }

    blue.println("message");
 
    if (input == 3){
        debugSensors = !debugSensors;
    }
    

}
