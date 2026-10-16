
#include "Sensor.h"


Sensor sensor;
//Sensor sensor2;

void setup(){

    Serial.begin(115200);
    Wire.begin();

    delay(1000);

    pinMode(13, OUTPUT);
    pinMode(12, OUTPUT);
    
    sensor.turnOff();
    //sensor2.turnOff();
    delay(1000);
    
    sensor.turnOn();
    sensor.begin(0x30, 13);
    
    //sensor2.turnOn();
    //sensor2.begin(0x31, 14);
    //delay(1000);
    Serial.println("Begun!");

}

void loop(){

    Serial.print("Distance 1: ");
    Serial.println(sensor.read());
    //Serial.print("Distance 2: ");
    //Serial.println(sensor2.read());

    
}