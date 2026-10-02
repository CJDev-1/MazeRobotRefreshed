#pragma once

#include <Adafruit_VL53L0X.h>

class Sensor{

    private:
        Adafruit_VL53L0X sensor;
        int xShut;

    public:
        Sensor() = default;
        void begin(int address, int shutdown);
        void turnOn();
        int read();
        int readAverage(int readTimes);
};