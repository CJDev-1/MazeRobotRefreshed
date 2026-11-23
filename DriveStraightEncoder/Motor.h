#pragma once

#include <Adafruit_TinyUSB.h>
#include <Adafruit_MotorShield.h>


class Motor{

    private:
        Adafruit_DCMotor* motor;
        int speed;

    public:
        Motor() = default;
        void begin(Adafruit_DCMotor* motorp);
        void setSpeed(int speed);
        int getSpeed();
        void move();
        void stop();
};
