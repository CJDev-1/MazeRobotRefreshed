#pragma once
#include <bluefruit.h>


class Bluetooth{

    private:
        BLEDfu  bledfu;  // OTA DFU service
        BLEDis  bledis;  // device information
        BLEBas  blebas;  // battery
        BLEUart bleuart; // uart over ble
        uint8_t readPacket (BLEUart *ble_uart, uint16_t timeout);

        uint8_t packetbuffer[21];


    public:
        
        
        Bluetooth() = default;
        void start();
        void startAdv();
        int getButtonPressed();
        void println(String str);
        void printVal(String str, int val);
        String read();

};