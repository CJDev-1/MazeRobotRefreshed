#include "Encoder.h"
#include "Encoder.h"

void Encoder::begin(int a, int b){
    pinA = a;
    pinB = b;
    pinMode(pinA, INPUT_PULLUP);
    pinMode(pinB, INPUT_PULLUP);
}

void Encoder::tickInterrupt(){
    
    bool goingForward = digitalRead(pinB);

    if (goingForward){
        ticks++;
    } else {
        ticks--;
    }


}

float Encoder::getDistance(){

    noInterrupts();
    int current_ticks = ticks;
    interrupts();

    return current_ticks / TICKSPERMILLIMETER;
}


void Encoder::resetDistance(){

    noInterrupts();
    ticks = 0;
    interrupts();
}
