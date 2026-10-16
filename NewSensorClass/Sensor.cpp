#include "Sensor.h"


void Sensor::begin(int address, int shutdown){


    /**
     * Must follow the reset of the sensor.
     * Must follow turnOff turnOn funtions.
     *  */ 
    
    if (address <= 0x29 || address >= 0x7F){
        Serial.println("Error! Address is not in range!");
    }

    if(!sensor.begin(address, &Wire)){
        Serial.println("Error! Sensor failed to start.");
        delay(500);
    }


    if (!sensor.startRanging()) {
        Serial.print(F("Couldn't start ranging: "));
        Serial.println(sensor.vl_status);
        delay(200);
    }

    xShut = shutdown;
    sensor = Adafruit_VL53L1X(xShut);
    sensor.setTimingBudget(15);

    
}

void Sensor::turnOff(){
    digitalWrite(xShut, LOW);
}

void Sensor::turnOn(){
    digitalWrite(xShut, HIGH);
}


int Sensor::read(){

    while(!sensor.dataReady()){
        
        Serial.println("Not ready yet");
    }

    int distance = sensor.distance();
    sensor.clearInterrupt();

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