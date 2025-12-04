/*
本程序为SmartDorm智能宿舍项目的ESP32-C3四路开关模块
设备类型标识 quad_power_box
主机类型标识 Im_host_box


*/

/*
io19  舵机
io4   SDA
io5   SCL
// UART1连接ASRPro语音模块UART2
io0   TX1
io1   RX1
ASR:
PA2   TX2
PA3   RX2
*/

#include <Arduino.h>
#include "light_controller.h"
void setup()
{
  Serial.begin(115200);
  light_controller_steup();
}

void loop()
{
  vTaskDelay(pdMS_TO_TICKS(30000)); // 延时30秒
  light_controller_update();        // 打印系统任务栈最高水位信息
}