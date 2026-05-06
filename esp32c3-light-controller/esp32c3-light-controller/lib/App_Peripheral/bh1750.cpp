#include "peripheral.h"
#include "peripheral_api.h"

#include "BH1750.h"

#define BH1750_ADDRESS 0 // 0=默认地址0x23，1=地址0x5C

BH1750 bh1750_sensor;

/**
 * @brief BH1750传感器状态结构体定义
 */
typedef struct
{
    bool is_initialized; // 是否已初始化
    float light_level;   // 光照强度
} bh1750_status_t;

bh1750_status_t bh1750_status = {
    .is_initialized = false,
    .light_level = 0.0};

sensor_status_t bh1750_init()
{
    if (bh1750_status.is_initialized)
    {
        return SENSOR_ALREADY_INITIALIZED;
    }

    // 根据地址选择初始化
    uint8_t address = (BH1750_ADDRESS == 0) ? 0x23 : 0x5C;

    if (bh1750_sensor.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, address, &Wire))
    {
        bh1750_status.is_initialized = true;
        return SENSOR_INIT_OK;
    }
    else
    {
        return SENSOR_INIT_FAILED;
    }
}

sensor_status_t bh1750_update_data()
{
    if (!bh1750_status.is_initialized)
    {
        return SENSOR_NOT_INITIALIZED;
    }

    if (bh1750_sensor.measurementReady())
    {
        float light_level = bh1750_sensor.readLightLevel();
        if (light_level >= 0)
        {
            bh1750_status.light_level = light_level;
            return SENSOR_OK;
        }
        else
        {
            bh1750_status.light_level = 0.0;
            return SENSOR_READ_FAILURE;
        }
    }
    else
    {
        // 数据未就绪，保持原值
        return SENSOR_OK;
    }
}

sensor_status_t bh1750_get_light_level(float *light_level)
{
    if (light_level == NULL)
    {
        return SENSOR_PARAM_ERROR;
    }

    *light_level = bh1750_status.light_level;

    if (!bh1750_status.is_initialized)
    {
        return SENSOR_NOT_INITIALIZED;
    }

    return SENSOR_OK;
}