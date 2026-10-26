
#include "Sensor.h"

Adafruit_VL53L1X component = Adafruit_VL53L1X(13);
Adafruit_VL53L1X component2 = Adafruit_VL53L1X(12);
Sensor sensor;
Sensor sensor2;


void setup(){

    Serial.begin(115200);
    Wire.begin();

    delay(1000);

    pinMode(13, OUTPUT);
    
    sensor.setShutdown(13);
    sensor2.setShutdown(12);
    sensor.turnOff();
    sensor2.turnOff();
    delay(1000);
    
    sensor.turnOn();
    delay(100);
    sensor.begin(&component, 0x30);
    delay(100);

    sensor2.turnOn();
    delay(100);
    sensor2.begin(&component2, 0x31);
    



}

void loop(){

    Serial.print("Distance 1: ");
    Serial.println(sensor.read());
    Serial.print("Distance 2: ");
    Serial.println(sensor2.read());

    
}