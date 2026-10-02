
#include <Adafruit_MotorShield.h>

#define ENCODER_A   13
#define ENCODER_B   12

volatile int lastA = 0;

volatile int ticks = 0;

void interruptA() {

  uint32_t currA = micros();
  bool motorDir = digitalRead(ENCODER_B);
  if (lastA < currA){
    if (motorDir){
        ticks++;
    } else {
        ticks--;
    }
  }
  
  lastA = currA;
  digitalWrite(LED_BUILTIN, LOW);
}


void setup(){
    Serial.begin(115200);
    pinMode(ENCODER_B, INPUT_PULLUP);
    pinMode(ENCODER_A, INPUT_PULLUP);
    attachInterrupt(ENCODER_A, interruptA, RISING);
}

void loop(){
    delay(50);

    Serial.println(ticks);
}