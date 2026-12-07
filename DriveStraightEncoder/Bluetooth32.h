#pragma once
#include <bluefruit.h>

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

class Bluetooth{

    private:
  
                // ---- BLE (Nordic UART Service, as used by the Bluefruit app) --------------
        static const char *NUS_SERVICE_UUID = "6E400001-B5A3-F393-E0A9-E50E24DCCA9E";
        static const char *NUS_RX_UUID      = "6E400002-B5A3-F393-E0A9-E50E24DCCA9E";
        static const char *NUS_TX_UUID      = "6E400003-B5A3-F393-E0A9-E50E24DCCA9E";

        static BLEServer         *pServer           = nullptr;
        static BLECharacteristic *pTxCharacteristic = nullptr;
        static volatile bool      deviceConnected   = false;

        // Button presses arrive on the Bluetooth task, but the sketch runs on the
        // loop() task.  A small queue hands each press/release across safely, so a
        // quick tap (press + release close together) is never lost or half-read.
        struct ButtonEvent {
        uint8_t btn;       // 1-8, or 0 meaning "release whatever was held"
        bool    pressed;
        };
        static QueueHandle_t buttonQueue = nullptr;

        // State the sketch reads through getButton() / isPressed() / newButtonEvent()
        static int  currentButton = 0;
        static bool currentPressed = false;
        static bool gotNewEvent    = false;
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