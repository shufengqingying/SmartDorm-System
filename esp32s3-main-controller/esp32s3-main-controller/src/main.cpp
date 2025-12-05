#include "smart_terminal.h" // 智能终端头文件

void setup()
{
  Serial.begin(115200);
  smart_terminal_init(); // 初始化智能终端
  Serial.println("Setup done");
}

void loop()
{
  smart_terminal_loop(); // 智能终端主循环
}