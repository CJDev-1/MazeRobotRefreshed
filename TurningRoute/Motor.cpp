
#include "Motor.h"

void Motor::begin(Adafruit_DCMotor* motorp){
    motor = motorp;
}

void Motor::setSpeed(int ex_speed){
    speed = ex_speed;
    motor->setSpeed(abs(speed));
}

int Motor::getSpeed(){
    return speed;
}

void Motor::move(){
    if (speed > 0){
        motor->run(FORWARD);
    } else{
        motor->run(BACKWARD);
    }
}

void Motor::stop(){
    motor->run(RELEASE);
}