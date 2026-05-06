#include <Arduino.h>
#include "app_interface.h"


void setup()
{
  Serial.begin(115200);
  app_init();
  Serial.println("Setup done");
}

void loop()
{
  app_loop();
}