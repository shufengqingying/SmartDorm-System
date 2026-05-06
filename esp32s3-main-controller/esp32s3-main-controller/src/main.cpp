#include <Arduino.h>
#include "app_interface.h"

void setup()
{
  Serial.begin(115200);
  app_init(); // 初始化智能终端
  Serial.println("Setup done");
}

void loop()
{
  app_loop(); // 智能终端主循环
}