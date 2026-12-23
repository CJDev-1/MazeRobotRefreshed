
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

constexpr double WHEELTRACK = 76.25;
constexpr double TURNRADIUS = (WHEELTRACK * PI) / 4.0;
constexpr int TILEDIST = 254;
constexpr int MIDTILE = 40.0;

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
double distance[] = {2, 2, 1};
char turns[] = {'L', 'L', 'L'};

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

Bearing getCurrentBearing(){
    Bearing currentBearing;
    currentBearing.left = leftEncoder.getDistance();
    currentBearing.right = rightEncoder.getDistance();
    return currentBearing;
}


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


void turnStraight(int speed){

    leftMotor.setSpeed(-speed);
    rightMotor.setSpeed(speed);

    Bearing initialBearing = getCurrentBearing();

    Bearing straight;

    straight.left = initialBearing.left - (initialBearing.left - initialBearing.right) / 2.0;
    straight.right = initialBearing.right + (initialBearing.left - initialBearing.right) / 2.0;


    //blue.printVal("Left Straight: ", straight.left);
    //blue.printVal("Right Straight : ", straight.right);

    Bearing turnDistance = straight - initialBearing;

    if(turnDistance.left > 0){
        leftMotor.setSpeed(speed);
    }

    if(turnDistance.right < 0){
        rightMotor.setSpeed(-speed);
    }

    Bearing currentBearing;

    while(1){
        
        currentBearing = getCurrentBearing();

        if(abs(currentBearing.left - initialBearing.left) < abs(turnDistance.left)){
            leftMotor.move();
        } else{
            leftMotor.stop();
        }

        if(abs(currentBearing.right - initialBearing.right) < abs(turnDistance.right)){
            rightMotor.move();
        } else{
            rightMotor.stop();
        }
        
        if(abs(currentBearing.left - initialBearing.left) >= abs(turnDistance.left) && abs(currentBearing.right - initialBearing.right) >= abs(turnDistance.right)){
            break;
        }
    }
}

double getDistanceTraveled(Bearing lastTurn){
    Bearing distanceBearing = getCurrentBearing() - lastTurn;
    return (distanceBearing.left + distanceBearing.right) / 2.0;
}


void turnLeft(int speed){
    turnStraight(speed);

    Bearing initialBearing = getCurrentBearing();
    
    //blue.printVal("Left Pre-Turn: ", initialBearing.left);
    //blue.printVal("Right Pre-turn: ", initialBearing.right);

    leftMotor.setSpeed(-speed);
    rightMotor.setSpeed(speed);

    while(1){
        Bearing currentBearing = getCurrentBearing();

        
        if(abs(currentBearing.left - initialBearing.left) < abs(LEFT90.left)){
            leftMotor.move();
            //blue.printVal("Left During Turn: ", currentBearing.left);
        } else {
            leftMotor.stop();
        }

        if(abs(currentBearing.right - initialBearing.right) < abs(LEFT90.right)){
            rightMotor.move();
        } else {
            rightMotor.stop();
        }
        
        if(abs(currentBearing.left - initialBearing.left) >= abs(LEFT90.left) && abs(currentBearing.right - initialBearing.right) >= abs(LEFT90.right)){
            break;
        }
    }

    Bearing newBearing = getCurrentBearing() - LEFT90;

    leftEncoder.setDistance(newBearing.left);
    rightEncoder.setDistance(newBearing.right);

    //blue.printVal("Left Post-Turn: ", newBearing.left);
    //blue.printVal("Right Post-turn: ", newBearing.right);
}

void turnRight(int speed){

    turnStraight(speed);

    Serial.println("Turn Straight Works");

    Bearing initialBearing = getCurrentBearing();

    leftMotor.setSpeed(speed);
    rightMotor.setSpeed(-speed);

    while(1){
        Bearing currentBearing = getCurrentBearing();

        //blue.printVal("Left: ", currentBearing.left);
        //blue.printVal("Right: ", currentBearing.right);
        
        if(abs(currentBearing.left - initialBearing.left) < abs(RIGHT90.left)){
            leftMotor.move();
        } else {
            leftMotor.stop();
        }

        if(abs(currentBearing.right - initialBearing.right) < abs(RIGHT90.right)){
            rightMotor.move();
        } else {
            rightMotor.stop();
        }
        
        if(abs(currentBearing.left - initialBearing.left) >= abs(RIGHT90.left) && abs(currentBearing.right - initialBearing.right) >= abs(RIGHT90.right)){
            break;
        }
    }

    Bearing newBearing = getCurrentBearing() - RIGHT90;

    leftEncoder.setDistance(newBearing.left);
    rightEncoder.setDistance(newBearing.right);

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
    leftEncoder.begin(leftA, leftB, false); // Some of the exploratory robots have them plugged in backwards, if one or two of the encoders are negative when they both move foward, adjust if its reversed or not.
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
int turnSpeed = 40;
int idx = 0;
Bearing lastTurn = {0, 0};
bool running = false;

void driveStraight(bool running){
    if (running){

        int leftRead = leftSensor.read();
        int rightRead = rightSensor.read();
    

        float leftDist = leftEncoder.getDistance();
        float rightDist = rightEncoder.getDistance();

        

          encoderCorrection = (leftDist - rightDist) / 4;
          
          sensorCorrection = (leftRead - rightRead) / 2;

          if(leftRead + rightRead > maxDist || leftRead + rightRead < maxDist - 10){
            encoderCorrection = clamp(encoderCorrection, majorEncoderCorrection, -majorEncoderCorrection);
          } else{
            encoderCorrection = clamp(encoderCorrection, minorEncoderCorrection, -minorEncoderCorrection);
          }
        
          
          if(leftRead > 160 || rightRead > 160){
            sensorCorrection = 0;
          } else{
            sensorCorrection = clamp(sensorCorrection, minorSensorCorrection, -minorSensorCorrection);
          }
          
          driveLeftForward(leftSpeed - encoderCorrection - sensorCorrection);
          driveRightForward(rightSpeed + encoderCorrection + sensorCorrection);
        /*
            blue.printVal("Left Distance: ", leftDist);
            blue.printVal("Right Distance: ", rightDist);

            
            blue.printVal("Left Speed: ", leftMotor.getSpeed());
            blue.printVal("Right Speed: ", rightMotor.getSpeed());
         
            blue.printVal("Left Reading: ", leftDist);
            blue.printVal("Right Reading: ", rightDist);
            */ 

    } else {
        leftMotor.stop();
        rightMotor.stop();
    }
    
}


void loop(){

    Serial.println("Hello!");

    if(getDistanceTraveled(lastTurn) >= (distance[idx] * TILEDIST)){
        blue.println("Reached Distance!");

        stopMotors();
        turnStraight(35);
        turnStraight(35);
        delay(500);

        int frontRead = frontSensor.read();
        
        int distFromTile = (frontRead % TILEDIST);

        blue.printVal("Distance From Tile: ", distFromTile);
        blue.printVal("Front Sensor Reading: ", frontRead);
        blue.printVal("Left Encoder: ", getCurrentBearing().left);
        blue.printVal("Right Encoder: ", getCurrentBearing().right);

        while(1){
            blue.printVal("Front Sensor Reading: ", frontSensor.read());
        }
    
        /*
        while (distFromTile > 40){
                distFromTile = (frontSensor.read() % TILEDIST);
                // approach middle, until we reach close enough to be considered in the middle.
                driveStraight(running);
            }
            
            if (turns[idx] == 'R'){ // We know we've reached the distance, and so now we must turn.
                turnRight(turnSpeed);
            } else {
                turnLeft(turnSpeed);
            }
           
        */
        
        lastTurn = getCurrentBearing(); 
        idx++; // Since we know we've completed the distance and turn
    } else {
        driveStraight(running);
    }
   

    // The current turning and driving straight algorithm works as of now.
    

    int input = blue.getButtonPressed();

    if(input == 5){
        running = !running;
        leftEncoder.resetDistance();
        rightEncoder.resetDistance();
        idx = 0;
    }


}
