/*
本程序为SmartDorm智能宿舍项目的ESP32-C3户外传感器盒主控程序
设备类型标识 outdoor_sensor_box
主机类型标识 Im_host_box


*/

/*
io4   SDA
io5   SCL
io6   BH1750使能(拉高关闭)
io19  LED
io10  理想二极管电源切换路径提示 电池供电高电平 USB或者光伏板供电低电平
*/

#include <Arduino.h>
#include "outdoor_sensor.h"
void setup()
{
  outdoor_sensor_setup();
}

void loop()
{
  outdoor_sensor_update();
}