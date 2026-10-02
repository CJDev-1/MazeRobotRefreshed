#include "Sensor.h"


void Sensor::begin(int address, int shutdown){

    /**
     * Must follow the reset of the sensor.
     * Must follow turnOff turnOn funtions.
     *  */ 
    
    if (address <= 0x29 || address >= 0x7F){
        Serial.println("Error! Address is not in range!");
    }

    if(!sensor.begin(address, true)){
        Serial.println("Error! Sensor failed to start.");
        delay(500);
    }

    xShut = shutdown;

}

void Sensor::turnOff(){
    digitalWrite(xShut, LOW);
}

void Sensor::turnOn(){
    digitalWrite(xShut, HIGH);
}


int Sensor::read(){
    VL53L0X_RangingMeasurementData_t measure;
    sensor.rangingTest(&measure);
    
    if(measure.RangeStatus != 0 || measure.RangeStatus != 2){
        Serial.print("Distance: ");
        Serial.println(measure.RangeMilliMeter);
    }
    else{
        Serial.println("Errror!");
    }


    return 0;
}

int Sensor::readAverage(int readTimes){
    int sum = 0;

    for(int i = 0; i < readTimes; i++){
        sum += read();
    }

 
    return sum / readTimes;
}