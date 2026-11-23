
#include "Bluetooth.h"


Bluetooth blue;

void setup()
{
  Serial.begin(115200);

  
  Serial.println("Bluefruit52 BLEUART Example");
  Serial.println("---------------------------\n");

  blue.start();

  // Set up and start advertising
  blue.startAdv();


}


void loop(){
  int val = blue.getButtonPressed();
  if(val != -1){
    Serial.println(val);
  }
}


