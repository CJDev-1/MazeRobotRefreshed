#pragma once

#include <Adafruit_TinyUSB.h>
#include <Adafruit_MotorShield.h>


class Motor{

    private:
        Adafruit_DCMotor* motor;
        int speed;

    public:
        Motor(Adafruit_MotorShield AFMS, int motor_port);
        void setSpeed(int speed);
        void move();
        void stop();
};
