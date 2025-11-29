#include "light_controller.h"
#include "peripheral_manager.h" // 外设控制头文件

//====================|全局变量|====================//
unsigned long last_sensor_read_time = 0;
const unsigned long SENSOR_READ_INTERVAL = 5000; // 1秒读取间隔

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

  // 初始化舵机
  servo_init();

  // 初始化所有传感器
  sensors_init();
}

// 外设更新处理
void peripheral_update()
{
  unsigned long current_time = millis();

  // 每1秒读取一次传感器数据
  if (current_time - last_sensor_read_time >= SENSOR_READ_INTERVAL)
  {
    last_sensor_read_time = current_time;

    // 读取SHT40温湿度
    float temperature = sht40_read_temperature();
    float humidity = sht40_read_humidity();

    // 读取BH1750光照强度
    float light_level = bh1750_read_light_level();

    // 打印传感器数据
    if (temperature > -100.0 && humidity > -100.0)
    {
      Serial.printf("[传感器] 温度: %.1f°C, 湿度: %.1f%%\n", temperature, humidity);
    }

    if (light_level > -100.0)
    {
      Serial.printf("[传感器] 光照强度: %.0f lux\n", light_level);
    }
  }
}

// 舵机控制开关灯函数
void control_light_with_servo(String state)
{
  if (state == "on")
  {
    Serial.println("[舵机控制] 接收到开灯指令");
    servo_control_light(LIGHT_CMD_TURN_ON);
    Serial.println("[舵机控制] 开灯操作完成");
  }
  else if (state == "off")
  {
    Serial.println("[舵机控制] 接收到关灯指令");
    servo_control_light(LIGHT_CMD_TURN_OFF);
    Serial.println("[舵机控制] 关灯操作完成");
  }
  else
  {
    Serial.println("[舵机控制] 错误: 未知的指令状态");
  }
}