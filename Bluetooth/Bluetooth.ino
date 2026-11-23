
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
  String lines = blue.read();
  if(lines != ""){
    Serial.println(lines);
  }
}


