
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


void correctAlignment(){
    blue.println("Correcting Alignment!!!"); // doesn't work...
    int encoderError = leftEncoder.getDistance() - rightEncoder.getDistance();
    int encoderCorrection = clamp(encoderError, 10, -10);
    
    while(abs(encoderError) > 10){
        blue.printVal("Encoder error: ", encoderError);
        if(encoderError > 0){
            driveLeftBackward(50 - encoderCorrection / 2);
            driveRightForward(50 + encoderCorrection / 2);
        }
        else{
            driveLeftForward(50 - encoderCorrection / 2);
            driveRightBackward(50 + encoderCorrection / 2);
        }
        encoderError = leftEncoder.getDistance() - rightEncoder.getDistance();
    }

    leftEncoder.resetDistance();
    rightEncoder.resetDistance();
}

void turnLeft(int speed){
    correctAlignment();

    leftMotor.setSpeed(-speed);
    rightMotor.setSpeed(speed);
    
    while(leftEncoder.getDistance() + abs(rightEncoder.getDistance()) < 56.95){
        leftMotor.move();
        rightMotor.move();
    }

    leftEncoder.resetDistance();
    rightEncoder.resetDistance();
}

void turnRight(int speed){
    correctAlignment();

    leftMotor.setSpeed(speed);
    rightMotor.setSpeed(-speed);
    while(1){
        if(leftEncoder.getDistance() - 56.95 > 5){
            leftMotor.move();

        }
        else(leftMotor.stop());
        if(abs(rightEncoder.getDistance()) - 56.95 > 5){
        rightMotor.move();
        } else {
            rightMotor.stop();
        }

        if(leftEncoder.getDistance() - 56.95 < 5 && abs(rightEncoder.getDistance()) - 56.95 > 5)
    }
    leftEncoder.resetDistance();
    rightEncoder.resetDistance();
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
int normDist = 35;
bool running = false;
bool debugEncoders = false;
bool debugSensors = false;
bool testAlignment = false;

void loop(){

    int leftRead = leftSensor.read();
    int rightRead = rightSensor.read();
    int frontRead = frontSensor.read();

    float leftDist = leftEncoder.getDistance();
    float rightDist = rightEncoder.getDistance();
    

    if (running){

        if (frontRead < 60){
            turnRight(50);
        }

          encoderCorrection = (leftDist - rightDist) / 4;
          
          sensorCorrection = (leftRead - rightRead) / 2;

          if(leftRead + rightRead > maxDist || leftRead + rightRead < maxDist - 10){
            encoderCorrection = clamp(encoderCorrection, majorEncoderCorrection, -majorEncoderCorrection);
          }
        
          encoderCorrection = clamp(encoderCorrection, minorEncoderCorrection, -minorEncoderCorrection);

          if(leftRead > 160 || rightRead > 160){
            sensorCorrection = 0;
          } else{
            sensorCorrection = clamp(sensorCorrection, minorSensorCorrection, -minorSensorCorrection);
          }
          
              
          driveLeftForward(leftSpeed - encoderCorrection - sensorCorrection);
          driveRightForward(rightSpeed + encoderCorrection + sensorCorrection);
        
            blue.printVal("Left Distance: ", leftDist);
            blue.printVal("Right Distance: ", rightDist);
            blue.printVal("Left Reading: ", leftRead);
            blue.printVal("Right Reading: ", rightRead);
            blue.printVal("Left Speed: ", leftMotor.getSpeed());
            blue.printVal("Right Speed: ", rightMotor.getSpeed());
            

        Serial.println(leftDist);
        Serial.println(rightDist);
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

    if(input == 2){
        testAlignment = !testAlignment;
    }

    if (input == 3){
        debugSensors = !debugSensors;
    }

    if (testAlignment){
        correctAlignment();
    }


    if (debugEncoders){
        leftEncoder.resetDistance();
        rightEncoder.resetDistance();
        blue.printVal("Left Distance: ", leftDist);
        blue.printVal("Right Distance: ", rightDist);
    }

    if (debugSensors){
        blue.printVal("Left Reading: ", leftRead);
        blue.printVal("Right Reading: ", rightRead);
    }
    

}
