#include <Adafruit_VL53L0X.h>

Adafruit_VL53L0X sensor = Adafruit_VL53L0X();

void setup(){
    Serial.begin(115200);

    if(!sensor.begin()){
        Serial.println("Failed to boot VL53L0x");
        while(1);
    }

}

void loop(){
    VL53L0X_RangingMeasurementData_t measure;
    sensor.rangingTest(&measure, true);

    if(measure.RangeStatus != 0 || measure.RangeStatus != 4){
        Serial.print("Distance: ");
        Serial.println(measure.RangeMilliMeter);
    }
    else{
        Serial.println("Errror!");
    }

 
    delay(100);
}