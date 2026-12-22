#pragma once

#include <Adafruit_VL53L1X.h>

class Sensor{

    private:
        int xShut;
        Adafruit_VL53L1X* sensor;
        // Is a pointer due to how initalizing this class works (there is no default constructor)
        

    public:
        Sensor() = default;
        void setShutdown(int shutdown);
        void begin(Adafruit_VL53L1X* sense, int address);
        void turnOn();
        void turnOff();
        int read();
        int readAverage(int readTimes);
};