#pragma once

#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"  // UART service UUID
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>


static QueueHandle_t buttonQueue;

struct ButtonEvent {
  uint8_t btn;       // 1-8, or 0 meaning "release whatever was held"
  bool    pressed;
};

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) {
    Serial.println("Device connected");
  };

  void onDisconnect(BLEServer *pServer) {
    Serial.println("Device disconnected");
        ButtonEvent ev = { 0, false };
    if (buttonQueue) xQueueSend(buttonQueue, &ev, 0);
  }
};

class RxCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pChar) override {
    auto val = pChar->getValue();
    const char *data = val.c_str();
    int len = (int)val.length();

    // Bluefruit button packet, 5 bytes:  '!' 'B' <'1'-'8'> <'0'|'1'> <checksum>
    // One write can carry more than one packet.
    int idx = 0;
    while (idx + 4 < len) {
      char start   = data[idx];
      char type    = data[idx + 1];
      int  btn     = data[idx + 2] - '0';
      bool pressed = data[idx + 3] == '1';
      idx += 5;

      if (start != '!' || type != 'B' || btn < 1 || btn > 8) continue;

      ButtonEvent ev = { (uint8_t)btn, pressed };
      if (buttonQueue) xQueueSend(buttonQueue, &ev, 0);
    }
  }
};


class Bluetooth{

    private:
        static BLEServer *pServer;
        static BLECharacteristic *pTxCharacteristic;
        static BLECharacteristic *pRxCharacteristic;
        
  
    public:
        static void blueSetup();
        static void printVal(String msg, float val);
        static void println(String msg);
        static int getButtonPressed();
};