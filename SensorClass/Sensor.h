#pragma once

#include <Adafruit_VL53L0X.h>

class Sensor{

    private:
        Adafruit_VL53L0X sensor = Adafruit_VL53L0X();
        int xShut;

    public:
        Sensor() = default;
        void begin(int address, int shutdown);
        void turnOn();
        void turnOff();
        int read();
        int readAverage(int readTimes);
};