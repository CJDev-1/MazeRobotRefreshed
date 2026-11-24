
#include "Motor.h"
#include "Encoder.h"
#include "Sensor.h"
#include "Bluetooth.h"

#define LEFTSHUT 13
#define RIGHTSHUT 11

#define leftA 6
#define rightA 5
#define leftB 10
#define rightB 9


// test zone 1

Adafruit_MotorShield AFMS = Adafruit_MotorShield();

Motor leftMotor; // 1
Motor rightMotor; // 4

Adafruit_VL53L1X sensorPart1 = Adafruit_VL53L1X(LEFTSHUT);
Adafruit_VL53L1X sensorPart2 = Adafruit_VL53L1X(RIGHTSHUT);
Sensor leftSensor;
Sensor rightSensor;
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
    blue.start();
    blue.startAdv();


    
    if(!AFMS.begin()){ // Make sure motor battery is plugged in.
        Serial.println("AFMS Failed to boot!");
    }

    leftMotor.begin(AFMS.getMotor(1));
    rightMotor.begin(AFMS.getMotor(4));
    leftEncoder.begin(leftA, leftB);
    rightEncoder.begin(rightA, rightB, true);

    attachInterrupt(leftA, leftEncoderTick, RISING);
    attachInterrupt(rightA, rightEncoderTick, RISING);
    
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


const int maxDist = 90;
float sensorSensitivity = 0.1;
int maxCorrection = 5;

int correction = 0;

int leftSpeed = 100;
int rightSpeed = 100;
int normDist = 35;
bool running = false;
bool debugEncoders = false;
bool rightCorrected = true;

void loop(){

    int leftRead = leftSensor.read();
    int rightRead = rightSensor.read();

    float leftDist = leftEncoder.getDistance();
    float rightDist = rightEncoder.getDistance();
        

    if (running){

        correction = (leftDist - rightDist) / 4;

        correction = clamp(correction, maxCorrection, -maxCorrection);

            
        driveLeftForward(leftSpeed);
        driveRightForward(rightSpeed);

        blue.printVal("Left Distance: ", leftDist);
        blue.printVal("Right Distance: ", rightDist);
        blue.printVal("Left Speed: ", leftMotor.getSpeed());
        blue.printVal("Right Speed: ", rightMotor.getSpeed());
        
    } else {
        leftMotor.stop();
        rightMotor.stop();
    }

    int input = blue.getButtonPressed();

    if(input == 5){
        running = !running;
        leftEncoder.resetDistance();
        rightEncoder.resetDistance();
    }

    if(input == 1){
        debugEncoders = !debugEncoders;

    }


    if (debugEncoders){
        blue.printVal("Left Distance: ", leftDist);
        blue.printVal("Right Distance: ", rightDist);
    }

}

