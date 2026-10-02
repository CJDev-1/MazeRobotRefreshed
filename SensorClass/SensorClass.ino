
#include "Sensor.h"


Sensor sensor;

void setup(){
    Serial.begin(115200);
    delay(1000);
    pinMode(13, OUTPUT);
    
    sensor.begin(0x30, 13);
    sensor.turnOn();

}

void loop(){
    Serial.println(sensor.read());
    
    //Serial.println(sensor.read());
   // Serial.print("Average Distance: ");
    //Serial.println(sensor.readAverage(5));
}