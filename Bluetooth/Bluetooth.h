#pragma once
#include <bluefruit.h>


class Bluetooth{

    private:
        BLEDfu  bledfu;  // OTA DFU service
        BLEDis  bledis;  // device information
        BLEBas  blebas;  // battery
        BLEUart bleuart; // uart over ble

    public:
        
        
        Bluetooth() = default;
        void start();
        void startAdv();
        void println(String str);
        void printVal(String str, int val);
        String read();

};