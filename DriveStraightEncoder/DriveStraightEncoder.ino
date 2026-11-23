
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
    rightEncoder.begin(rightA, rightB);

    attachInterrupt(leftA, leftEncoderTick, RISING);
    attachInterrupt(leftB, rightEncoderTick, RISING);
    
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
int correction = 5;
int leftSpeed = 100;
int rightSpeed = 100;
int normDist = 35;
bool running = true;
bool rightCorrected = true;

void loop(){

    int leftRead = leftSensor.read();
    int rightRead = rightSensor.read();

    float leftDist = leftEncoder.getDistance();
    float rightDist = leftEncoder.getDistance();
        

    if (running){

        if (leftDist == rightDist){
            if (abs(leftRead - rightRead) > 20){
                correction = 5;
                if (leftRead > rightRead){
                    driveLeftForward(leftSpeed - correction);
                    driveRightForward(rightSpeed + correction);
                    rightCorrected = true;
                }
                else{
                    driveLeftForward(leftSpeed + correction);
                    driveRightForward(rightSpeed - correction);
                    rightCorrected = false;
                }
            } else {
                if (rightCorrected){
                    driveLeftForward(leftSpeed + correction);
                    driveRightForward(rightSpeed - correction);
                }
                else{
                    driveLeftForward(leftSpeed - correction);
                    driveRightForward(rightSpeed + correction);
                }
                
            }
        } else {
            
            driveLeftForward(leftSpeed - (leftDist - rightDist));
            driveRightForward(rightSpeed + (leftDist - rightDist));

        }

        blue.printVal("Left Distance: ", leftDist);
        blue.printVal("Right Distance: ", rightDist);
        blue.printVal("Left Speed: ", leftMotor.getSpeed());
        blue.printVal("Right Speed: ", rightMotor.getSpeed());
        
    } else {
        leftMotor.stop();
        rightMotor.stop();
        blue.printVal("Sum of Sensor Readings", leftRead + rightRead);
    }

    char input = blue.read();

    if(input && input == 's'){
        running = !running;
    }


}

