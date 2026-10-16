#include "Adafruit_VL53L1X.h"

#define SHUT_PIN 13
#define SHUT_PIN2 12

Adafruit_VL53L1X l1x = Adafruit_VL53L1X(SHUT_PIN);
Adafruit_VL53L1X l1x2 = Adafruit_VL53L1X(SHUT_PIN2);

void setup(){

    Serial.begin(115200);

    Wire.begin();


    pinMode(SHUT_PIN, OUTPUT);
    pinMode(SHUT_PIN2, OUTPUT);

    digitalWrite(SHUT_PIN, LOW);
    digitalWrite(SHUT_PIN2, LOW);

    delay(10000);

    digitalWrite(SHUT_PIN, HIGH);

    delay(100);


    Serial.println("Begun program");

    if(!l1x.begin(0x30, &Wire)){
        Serial.println("Sensor failed to initalize!");
        delay(200);
    }


    if (!l1x.startRanging()) {
        Serial.print(F("Couldn't start ranging: "));
        Serial.println(l1x.vl_status);
        delay(200);
    }


    digitalWrite(SHUT_PIN2, HIGH);
    

    if(!l1x2.begin(0x31, &Wire)){
        Serial.println("Sensor failed to initalize!");
        delay(200);
    }


    if (!l1x2.startRanging()) {
        Serial.print(F("Couldn't start ranging: "));
        Serial.println(l1x2.vl_status);
        delay(200);
    }
    

    l1x.setTimingBudget(50);
    l1x2.setTimingBudget(50);
    
    delay(200);

}


void loop(){


    int distance1;
    int distance2;

    

    
    if(l1x.dataReady() && l1x2.dataReady()){
        
        distance1 = l1x.distance();
        distance2 = l1x2.distance();
        if(distance1 == -1 || distance2 == -1){
            Serial.println("Failed to read distance!");
            Serial.println(l1x.vl_status);
            delay(200);
            return;
        }

        Serial.print("Distance 1: ");
        Serial.println(distance1);

        Serial.print("Distance 2: ");
        Serial.println(distance2);
        

        l1x.clearInterrupt();
        l1x2.clearInterrupt();
        

        delay(1000);

    } else{
        Serial.println("Data not ready");
    }


}