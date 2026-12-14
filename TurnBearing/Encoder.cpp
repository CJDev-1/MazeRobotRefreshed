#include "Encoder.h"

void Encoder::begin(int a, int b, bool reversed){
    pinA = a;
    pinB = b;
    isReversed = reversed;
    pinMode(pinA, INPUT_PULLUP);
    pinMode(pinB, INPUT_PULLUP);
}

void Encoder::tickInterrupt(){
    
    bool goingForward = (digitalRead(pinB) && !isReversed) || (!digitalRead(pinB) && isReversed);
    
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

void Encoder::setDistance(double mm)
{
    noInterrupts();
    ticks = mm / (1.0/ TICKSPERMILLIMETER);
    interrupts();
}