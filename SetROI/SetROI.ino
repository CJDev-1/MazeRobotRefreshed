#include "Adafruit_VL53L1X.h"

#define SHUT_PIN A0


Adafruit_VL53L1X l1x = Adafruit_VL53L1X(SHUT_PIN);

void setup(){

    Serial.begin(115200);

    Wire.begin();

    if(!l1x.begin(0x29, &Wire)){
        Serial.println("Sensor failed to initalize!");
        delay(200);
    }

    delay(5000);

    uint16_t ROI_X;
    uint16_t ROI_Y;

    l1x.VL53L1X_SetROI(4, 4);
    l1x.VL53L1X_GetROI_XY(&ROI_X, &ROI_Y);

    Serial.println(ROI_X);
    Serial.println(ROI_Y);


    if (!l1x.startRanging()) {
        Serial.print(F("Couldn't start ranging: "));
        Serial.println(l1x.vl_status);
        delay(200);
    }
    
    l1x.setTimingBudget(50);

}


void loop(){


    int distance;

    if(l1x.dataReady()){

        distance = l1x.distance();
        if(distance == -1){
            //Serial.println("Failed to read distance!");
            //Serial.println(l1x.vl_status);
            delay(200);
            return;
        }

        //Serial.println(distance);

        l1x.clearInterrupt();
    }

}