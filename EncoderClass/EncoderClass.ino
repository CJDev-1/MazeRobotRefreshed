#include "Encoder.h"

Encoder encoder;

#define pinA 13
#define pinB 12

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
    if (encoder.getDistance() > 50){
        encoder.resetDistance();
    }
}