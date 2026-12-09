#pragma once

#include <Adafruit_MotorShield.h>

#define TICKSPERMILLIMETER 2.38732415

class Encoder{

    private:
        volatile int ticks = 0;
        int pinA;
        int pinB;
        bool isReversed;

    public:
        Encoder() = default;
        void begin(int a, int b, bool reversed=false);
        void tickInterrupt();
        float getDistance();
        void setDistance(double mm);
        void resetDistance();
};