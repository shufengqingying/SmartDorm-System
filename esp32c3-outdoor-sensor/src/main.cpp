#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include "esp_wifi.h"
#include "esp_sleep.h"
#include <Wire.h>
#include <BH1750.h>
#include <7semi_SHT4x.h>

// ==================== 配置定义 ====================
#define SLEEP_DURATION_SECONDS 3
#define SEND_DELAY_MS 5
#define ESPNOW_CHANNEL 1

#define I2C_SDA 4
#define I2C_SCL 5

// ==================== 全局变量 ====================
uint8_t broadcastAddr[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
SHT4x_7semi sht40_sensor;
BH1750 bh1750_sensor;

const uint8_t channel_sequence[] = {1, 7, 13, 6, 12, 5, 11, 4, 10, 3, 9, 2, 8};
const uint8_t channel_count = sizeof(channel_sequence) / sizeof(channel_sequence[0]);

// ==================== 函数声明 ====================
bool switchESPNOWChannel(uint8_t channel);
void sendAllChannelsOnce(const uint8_t *data, size_t len);
void configure_idle_pins();

// ==================== 空闲引脚配置 ====================
void configure_idle_pins()
{
  pinMode(2, INPUT_PULLUP);
  pinMode(8, INPUT_PULLUP);
  pinMode(9, INPUT_PULLUP);

  pinMode(0, OUTPUT);
  digitalWrite(0, LOW);
  pinMode(1, OUTPUT);
  digitalWrite(1, LOW);
  pinMode(3, OUTPUT);
  digitalWrite(3, LOW);
  pinMode(10, OUTPUT);
  digitalWrite(10, LOW);
  pinMode(18, OUTPUT);
  digitalWrite(18, LOW);
  pinMode(19, OUTPUT);
  digitalWrite(19, LOW);
}

// ==================== 信道切换 ====================
bool switchESPNOWChannel(uint8_t channel)
{
  esp_now_deinit();

  esp_err_t err = esp_wifi_set_channel(channel, WIFI_SECOND_CHAN_NONE);
  if (err != ESP_OK)
  {
    esp_now_init();
    return false;
  }

  if (esp_now_init() != ESP_OK)
  {
    return false;
  }

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, broadcastAddr, 6);
  peerInfo.channel = channel;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK)
  {
    return false;
  }
  return true;
}

// ==================== 按顺序发送 ====================
void sendAllChannelsOnce(const uint8_t *data, size_t len)
{
  if (data == NULL || len == 0)
    return;

  for (uint8_t i = 0; i < channel_count; i++)
  {
    uint8_t ch = channel_sequence[i];
    if (switchESPNOWChannel(ch))
    {
      esp_now_send(broadcastAddr, (uint8_t *)data, len);
    }
    delay(SEND_DELAY_MS);
  }

  delay(10);
}

// ==================== 初始化 ====================
void setup()
{
  // Serial.begin(115200);

  configure_idle_pins();

  // 设置WiFi为STA模式
  WiFi.mode(WIFI_STA);

  // 初始化ESP-NOW
  if (esp_now_init() != ESP_OK)
  {
    // Serial.println("ESP-NOW初始化失败，重启...");
    ESP.restart();
  }

  // 添加广播对等设备
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, broadcastAddr, 6);
  peerInfo.channel = ESPNOW_CHANNEL;
  peerInfo.encrypt = false;
  if (esp_now_add_peer(&peerInfo) != ESP_OK)
  {
    // Serial.println("初始添加广播设备失败");
  }

  // BH1750使能引脚
  pinMode(6, OUTPUT);
  digitalWrite(6, HIGH);

  // 初始化I2C总线
  Wire.begin(I2C_SDA, I2C_SCL);

  // 初始化传感器
  sht40_sensor.begin();
  bh1750_sensor.begin();

  delay(100);

  // 读取SHT40数据
  float temperature = 0.0f;
  float humidity = 0.0f;
  if (sht40_sensor.readTemperatureHumidity(temperature, humidity))
  {
    // Serial.printf("[传感器] 温度读取: 成功 (值: %.1f°C)\n", temperature);
    // Serial.printf("[传感器] 湿度读取: 成功 (值: %.1f%%)\n", humidity);
  }
  else
  {
    // Serial.println("[传感器] SHT40读取失败");
  }

  // 读取BH1750数据
  float light_level = bh1750_sensor.readLightLevel();
  if (light_level >= 0)
  {
    // Serial.printf("[传感器] 光照读取: 成功 (值: %.1f lux)\n", light_level);
  }
  else
  {
    // Serial.println("[传感器] BH1750读取失败");
  }

  // 将数据x10后转为整数（温度湿度用16位，光照用24位）
  uint16_t temp_raw = (uint16_t)(temperature * 10.0f + 0.5f);
  uint16_t humi_raw = (uint16_t)(humidity * 10.0f + 0.5f);
  uint32_t lux_raw = (uint32_t)(light_level * 10.0f + 0.5f);

  /* 数据格式 (9字节):
   *   字节0: 温度高八位
   *   字节1: 温度低八位  (实际值÷10=°C)
   *   字节2: 湿度高八位
   *   字节3: 湿度低八位  (实际值÷10=%)
   *   字节4: 光照高八位
   *   字节5: 光照中八位
   *   字节6: 光照低八位  (实际值÷10=lux)
   */
  uint8_t sensor_data[7] = {
      (uint8_t)(temp_raw >> 8),         // 温度高字节
      (uint8_t)(temp_raw & 0xFF),       // 温度低字节
      (uint8_t)(humi_raw >> 8),         // 湿度高字节
      (uint8_t)(humi_raw & 0xFF),       // 湿度低字节
      (uint8_t)(lux_raw >> 16),         // 光照高字节
      (uint8_t)((lux_raw >> 8) & 0xFF), // 光照中字节
      (uint8_t)(lux_raw & 0xFF)         // 光照低字节
  };

  // Serial.printf("传感器原始数据 - 温度: %d (%.1f°C), 湿度: %d (%.1f%%), 光照: %d (%.1flux)\n", temp_raw, temperature, humi_raw, humidity, lux_raw, light_level);

  // 按最大间隔顺序在所有信道发送传感器数据
  sendAllChannelsOnce(sensor_data, sizeof(sensor_data));

  // 进入深度睡眠
  // Serial.printf("进入深度睡眠 %d 秒...\n", SLEEP_DURATION_SECONDS);
  // Serial.flush();
  esp_deep_sleep(SLEEP_DURATION_SECONDS * 1000000ULL);
}

void loop()
{
}