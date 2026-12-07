
#include "Bluetooth32.h"




void Bluetooth::blueSetup(){
  BLEDevice::init("UART Service");

  // Create the BLE Server
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  // Create the BLE Service
  BLEService *pService = pServer->createService(SERVICE_UUID);

  // Create a BLE Characteristic
  pTxCharacteristic = pService->createCharacteristic(CHARACTERISTIC_UUID_TX, BLECharacteristic::PROPERTY_NOTIFY);

  // Descriptor 2902 is not required when using NimBLE as it is automatically added based on the characteristic properties
  pTxCharacteristic->addDescriptor(new BLE2902());

  BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(CHARACTERISTIC_UUID_RX, BLECharacteristic::PROPERTY_WRITE);

  pRxCharacteristic->setCallbacks(new MyCallbacks());
  
  // Start the service
  pService->start();

  // Start advertising
  pServer->getAdvertising()->start();
}

void Bluetooth::printVal(String msg, float val){

      // Set the value of the characteristic
      pTxCharacteristic->setValue((msg + String(val)).c_str());
      
      // Push the data out to the connected client
      pTxCharacteristic->notify(); 
}

void Bluetooth::println(String msg){

      // Set the value of the characteristic
      pTxCharacteristic->setValue(msg.c_str());
      
      // Push the data out to the connected client
      pTxCharacteristic->notify(); 
}

