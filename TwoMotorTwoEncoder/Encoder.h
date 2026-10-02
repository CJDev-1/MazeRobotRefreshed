#pragma once

#include <Adafruit_MotorShield.h>

#define TICKSPERMILLIMETER 2.38732415

class Encoder{

    private:
        volatile int ticks;
        int pinA;
        int pinB;
        // bool isReversed (I don't know if we would actually need this yet.)

    public:
        Encoder() = default;
        void begin(int a, int b);
        void tickInterrupt();
        float getDistance();
        void resetDistance();
};