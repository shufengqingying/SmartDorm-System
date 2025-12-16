#include <Arduino.h>
#include <WiFi.h>
#include "SF_UDP_ESP32.h"


//填入需要连接的WiFi名称'ssid'和密码
const char *ssid = "CMCC-ttzT";
const char *password = "usue9745";

// const char *ssid = "SFQY";
// const char *password = "123456789";

#define LED_ 2 // LED引脚
uint16_t localPort = 54321; // 定义端口
// 接收到数据后的回调函数
void sf_udp_callback(String data,String ip)
{
  Serial.print("Recive UDP message Success: ");
  Serial.print(data);
  Serial.print("  fromIP:");
  Serial.println(ip);
}

void setup()
{
  Serial.begin(115200);

  pinMode(LED_, OUTPUT);
  digitalWrite(LED_, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  uint8_t i;
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print('.');
    delay(500);
    digitalWrite(LED_, i);
    i = !i;
  }

  Serial.print("WiFi连接到:");
  Serial.print(WiFi.localIP());
  Serial.printf("   UDP服务在 %d 端口开启\n", localPort);

  sf_udp.begin(localPort, sf_udp_callback);
}

#define buffer_number 100
void loop()
{
  char buffer_read[buffer_number + 1] = {"0"}; // 初始化数组 多一位储存'\0'
  // 检查是否有数据可读
  if (Serial.available() > 0)
  {
    delay(10);
    int i = Serial.available();

    for (int index = 0; index < i; index++)
    {
      int j = Serial.read();
      if (index < buffer_number)
      {
        buffer_read[index] = j;
      }
    }
    Serial.print("Serial recive:");
    Serial.println(buffer_read);

    // 广播消息
    if (sf_udp.sent(localPort, buffer_read))
    {
      Serial.println("UDP Sent Success");
    }
  }
}
