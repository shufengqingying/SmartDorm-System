#include "peripheral.h"
#include "peripheral_api.h"

#include <7semi_SHT4x.h> // SHT40传感器库

//====================|SHT40全局变量|====================//
SHT4x_7semi sht40_sensor;

/**
 * @brief SHT40传感器状态结构体定义
 */
typedef struct
{
    bool is_initialized;      // 是否已初始化
    float temperature;        // 温度值
    float humidity;           // 湿度值
    uint8_t read_error_count; // 读取错误计数（可选）
} sht40_status_t;

sht40_status_t sht40_status = {
    .is_initialized = false,
    .temperature = 0.0,
    .humidity = 0.0 //
};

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