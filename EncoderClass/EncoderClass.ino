#include "Encoder.h"

Encoder encoder;

#define pinA 5
#define pinB 9

void tickInterrupt(){
    encoder.tickInterrupt();
}

void setup(){

    Serial.begin(115200);
    encoder.begin(pinA, pinB);
    attachInterrupt(pinA, tickInterrupt, RISING);
}

void loop(){
    Serial.println(encoder.getDistance());
    if (encoder.getDistance() > 500){
        encoder.resetDistance();
    }
}