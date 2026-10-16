#pragma once

#include <Adafruit_VL53L1X.h>

class Sensor{

    private:
        int xShut;
        Adafruit_VL53L1X sensor = Adafruit_VL53L1X();
        

    public:
        Sensor() = default;
        void begin(int address, int shutdown);
        void turnOn();
        void turnOff();
        int read();
        int readAverage(int readTimes);
};