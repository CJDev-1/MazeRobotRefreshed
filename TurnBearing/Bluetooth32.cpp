
#include "Bluetooth32.h"

BLEServer* Bluetooth::pServer = nullptr;
BLECharacteristic* Bluetooth::pTxCharacteristic = nullptr;
BLECharacteristic* Bluetooth::pRxCharacteristic = nullptr;


void Bluetooth::blueSetup(){
  BLEDevice::init("MkII");
  buttonQueue = xQueueCreate(16, sizeof(ButtonEvent));

  // Create the BLE Server
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  // Create the BLE Service
  BLEService *pService = pServer->createService(SERVICE_UUID);

  // Create a BLE Characteristic
  pTxCharacteristic = pService->createCharacteristic(CHARACTERISTIC_UUID_TX, BLECharacteristic::PROPERTY_NOTIFY);

  pRxCharacteristic = pService->createCharacteristic(CHARACTERISTIC_UUID_RX, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);

  pRxCharacteristic->setCallbacks(new RxCallbacks());
  
  // Start the service
  pService->start();

  // Start advertising
  pServer->getAdvertising()->start();
  Serial.println("Started Advertizing");
}

void Bluetooth::printVal(String msg, float val){

      // Set the value of the characteristic
      pTxCharacteristic->setValue((msg + String(val) + String("\n")).c_str());
      
      // Push the data out to the connected client
      pTxCharacteristic->notify(); 
}

void Bluetooth::println(String msg){

      // Set the value of the characteristic
      pTxCharacteristic->setValue(msg.c_str() + String("\n"));
      
      // Push the data out to the connected client
      pTxCharacteristic->notify(); 
}

int Bluetooth::getButtonPressed(){
    ButtonEvent ev;
    if (buttonQueue && xQueueReceive(buttonQueue, &ev, 0) == pdTRUE) {
      if (ev.btn != 0 && ev.pressed) return ev.btn;
  }
  return -1;
}