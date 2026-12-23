#include "Sensor.h"

void Sensor::setShutdown(int shutdown){
    xShut = shutdown;
}

void Sensor::begin(Adafruit_VL53L1X* sense, int address){


    /**
     * Must follow the reset of the sensor
     * Must follow turnOff turnOn funtions.
     *  */ 

    
    sensor = sense;

    
    if (address <= 0x29 || address >= 0x7F){
        Serial.println("Error! Address is not in range!");
    }

    if(!sensor->begin(address, &Wire)){
        Serial.println("Error! Sensor failed to start.");
        delay(500);
    }

    sensor->VL53L1X_SetROI(4, 4);


    if (!sensor->startRanging()) {
        Serial.print(F("Couldn't start ranging: "));
        Serial.println(sensor->vl_status);
        delay(200);
    }

    
    sensor->setTimingBudget(20);

    
}

void Sensor::turnOff(){
    digitalWrite(xShut, LOW);
}

void Sensor::turnOn(){
    digitalWrite(xShut, HIGH);
}


int Sensor::read(){

    while(!sensor->dataReady()){
        
        delay(10);
    }

    int distance = sensor->distance();
    sensor->clearInterrupt();

    if(distance == -1)
        return 0;

    return distance;


}

    
    
    

int Sensor::readAverage(int readTimes){
    int sum = 0;

    for(int i = 0; i < readTimes; i++){
        sum += read();
    }

 
    return sum / readTimes;
}