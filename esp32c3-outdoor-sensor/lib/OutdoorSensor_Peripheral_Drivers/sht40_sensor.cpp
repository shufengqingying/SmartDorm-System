#include "peripheral_manager.h"

//====================|SHT40全局变量|====================//
SHT4x_7semi sht40_sensor;
sht40_status_t sht40_status = {false, 0.0, 0.0, 0};

/**
 * @brief 初始化SHT40传感器
 * @return bool 初始化是否成功
 */
bool sht40_init()
{
    if (sht40_status.is_initialized)
    {
        Serial.println("[SHT40] 已经初始化过了");
        return true;
    }

    Serial.println("[SHT40] 开始初始化...");

    if (sht40_sensor.begin())
    {
        sht40_status.is_initialized = true;
        sht40_sensor.setPrecision(REPEATABILITY_HIGH);
        Serial.println("[SHT40] 初始化成功");
        return true;
    }
    else
    {
        Serial.println("[SHT40] 初始化失败");
        return false;
    }
}

/**
 * @brief 更新SHT40传感器数据
 */
void sht40_update_data()
{
    if (!sht40_status.is_initialized)
    {
        return;
    }

    float temp, hum;
    if (sht40_sensor.readTemperatureHumidity(temp, hum))
    {
        sht40_status.temperature = temp;
        sht40_status.humidity = hum;
        sht40_status.read_error_count = 0;
    }
    else
    {
        sht40_status.read_error_count++;
        Serial.println("[SHT40] 读取数据失败");
    }
}

/**
 * @brief 获取SHT40温度值
 * @return float 温度值(摄氏度)
 */
float sht40_get_temperature()
{
    return sht40_status.temperature;
}

/**
 * @brief 获取SHT40湿度值
 * @return float 湿度值(%RH)
 */
float sht40_get_humidity()
{
    return sht40_status.humidity;
}