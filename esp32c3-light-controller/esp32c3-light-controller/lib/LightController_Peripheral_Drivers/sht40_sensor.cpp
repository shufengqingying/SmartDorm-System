#include "peripheral_manager.h"

//====================|SHT40全局变量|====================//
SHT4x_7semi sht40_sensor;
sht40_status_t sht40_status = {
    .is_initialized = false,
    .temperature = 0.0,
    .humidity = 0.0 //
};

//====================|函数实现|====================//
/**
 * @brief 初始化SHT40传感器
 * @return sensor_status_t 初始化状态枚举
 */
sensor_status_t sht40_init()
{
    if (sht40_status.is_initialized)
    {
        return SENSOR_ALREADY_INITIALIZED;
    }
    if (sht40_sensor.begin())
    {
        sht40_status.is_initialized = true;
        sht40_sensor.setPrecision(REPEATABILITY_HIGH);
        return SENSOR_INIT_OK;
    }
    else
    {
        return SENSOR_INIT_FAILED;
    }
}

/**
 * @brief 更新SHT40传感器数据到结构体
 * @return sensor_status_t 错误枚举
 */
sensor_status_t sht40_update_data()
{
    if (!sht40_status.is_initialized)
    {
        return SENSOR_NOT_INITIALIZED;
    }

    float temp, hum;
    if (sht40_sensor.readTemperatureHumidity(temp, hum))
    {
        sht40_status.temperature = temp;
        sht40_status.humidity = hum;
        return SENSOR_OK;
    }
    else
    {
        sht40_status.temperature = 0.0;
        sht40_status.humidity = 0.0;
        return SENSOR_READ_FAILURE;
    }
}

/**
 * @brief 查询SHT40温度值
 * @param temperature 温度值指针，成功时写入温度值
 * @return sensor_status_t 错误枚举
 */
sensor_status_t sht40_get_temperature(float *temperature)
{
    if (temperature == NULL)
    {
        return SENSOR_PARAM_ERROR;
    }

    *temperature = sht40_status.temperature;

    if (!sht40_status.is_initialized)
    {
        return SENSOR_NOT_INITIALIZED;
    }

    return SENSOR_OK;
}

/**
 * @brief 查询SHT40湿度值
 * @param humidity 湿度值指针，成功时写入湿度值
 * @return sensor_status_t 错误枚举
 */
sensor_status_t sht40_get_humidity(float *humidity)
{
    if (humidity == NULL)
    {
        return SENSOR_PARAM_ERROR;
    }

    *humidity = sht40_status.humidity;

    if (!sht40_status.is_initialized)
    {
        return SENSOR_NOT_INITIALIZED;
    }

    return SENSOR_OK;
}