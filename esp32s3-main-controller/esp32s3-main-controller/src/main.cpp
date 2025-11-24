#include "smart_terminal.h" // 智能终端头文件

#include "FFat.h"
void ffat_bgein() // 挂载FFat文件系统
{
  if (!FFat.begin(false))
  {
    Serial.println("FFat Mount Failed. Attempting to format...");
    if (FFat.format())
    {
      Serial.println("Format successful. Restarting...");
      delay(5000);
      ESP.restart();
    }
    else
    {
      Serial.println("Format failed! Check partition table.");
    }
  }
}

void setup()
{
  Serial.begin(115200);
  ffat_bgein(); // 文件系统为最高优先初始化

  smart_terminal_init(); // 初始化智能终端
  Serial.println("Setup done");
}

void loop()
{
  smart_terminal_loop(); // 智能终端主循环
}