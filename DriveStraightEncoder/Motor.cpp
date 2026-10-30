
#include "Motor.h"

Motor::Motor(Adafruit_MotorShield AFMS, int motor_port){
    motor = AFMS.getMotor(motor_port);
}

void Motor::setSpeed(int ex_speed){
    speed = ex_speed;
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