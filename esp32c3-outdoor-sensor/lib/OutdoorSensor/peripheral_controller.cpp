#include "outdoor_sensor.h"     // 户外传感器主控头文件
#include "peripheral_manager.h" // 外设控制头文件

//====================|全局变量|====================//
unsigned long last_sensor_update_time = 0;
const unsigned long SENSOR_UPDATE_INTERVAL = 5000; // 1秒更新间隔

//====================|I2C初始化|====================//

/**
 * @brief 初始化I2C总线
 */
void i2c_init()
{
  Serial.println("[I2C] 初始化I2C总线...");
  Wire.begin(I2C_SDA, I2C_SCL);
  Serial.println("[I2C] I2C总线初始化完成");
}

//====================|传感器初始化调用|====================//

/**
 * @brief 初始化所有传感器
 */
void sensors_init()
{
  Serial.println("[传感器] 开始初始化所有传感器...");

  // 初始化I2C总线
  i2c_init();

  vTaskDelay(pdMS_TO_TICKS(100)); // 确保I2C稳定

  // 初始化SHT40
  if (sht40_init())
  {
    Serial.println("[传感器] SHT40初始化成功");
  }
  else
  {
    Serial.println("[传感器] SHT40初始化失败");
  }

  vTaskDelay(pdMS_TO_TICKS(100)); // 确保传感器稳定

  // 初始化BH1750
  if (bh1750_init())
  {
    Serial.println("[传感器] BH1750初始化成功");
  }
  else
  {
    Serial.println("[传感器] BH1750初始化失败");
  }

  Serial.println("[传感器] 所有传感器初始化完成");
}

// 外设初始化
void peripheral_setup()
{
  Serial.println("[外设] 开始初始化...");

  // 初始化所有传感器
  sensors_init();
}

// 外设更新处理
void peripheral_update()
{
  unsigned long current_time = millis();

  // 每1秒更新一次传感器数据
  if (current_time - last_sensor_update_time >= SENSOR_UPDATE_INTERVAL)
  {
    last_sensor_update_time = current_time;

    // 更新传感器数据
    sht40_update_data();
    bh1750_update_data();

    // 获取传感器数据
    float temperature = sht40_get_temperature();
    float humidity = sht40_get_humidity();
    float light_level = bh1750_get_light_level();

    // 打印传感器数据
    // Serial.printf("[传感器] 温度: %.1f°C, 湿度: %.1f%%, 光照: %.0f lux\n",
    //               temperature, humidity, light_level);
  }
}