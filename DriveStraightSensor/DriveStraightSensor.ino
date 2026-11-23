
#include "Motor.h"
#include "Sensor.h"
#include "Bluetooth.h"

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
Bluetooth blue;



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



int correction = 10;
int leftSpeed = 100;
int rightSpeed = 100;
int normDist = 35;
bool running = true;

void loop(){

    int leftDist = leftSensor.read();
    int rightDist = rightSensor.read();


        

    if (running){
         if(leftDist > rightDist){
            driveLeftForward(clamp(leftSpeed - (leftDist - normDist)/2, 110, 90));
            driveRightForward(clamp(rightSpeed + (leftDist - normDist)/2, 110, 90));
        }
        else{
            driveLeftForward(clamp(leftSpeed + (rightDist - normDist)/2, 110, 90));
            driveRightForward(clamp(rightSpeed - (rightDist - normDist)/2, 110, 90));
        }

        blue.printVal("Left Distance: ", leftDist);

        blue.printVal("Right Distance: ", rightDist);

        blue.printVal("Left Speed: ", leftMotor.getSpeed());

        blue.printVal("Right Speed: ", rightMotor.getSpeed());
    } else {
        leftMotor.stop();
        rightMotor.stop();
    }

    char input = blue.read();

    if(input && input == 's'){
        running = !running;
    }


}

