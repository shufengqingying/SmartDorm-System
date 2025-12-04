#include "peripheral_manager.h"

//====================|BH1750全局变量|====================//
BH1750 bh1750_sensor;
bh1750_status_t bh1750_status = {
    .is_initialized = false,
    .light_level = 0.0
};

/**
 * @brief 初始化BH1750传感器
 * @return sensor_status_t 初始化状态枚举
 */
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

/**
 * @brief 更新BH1750传感器数据到结构体
 * @return sensor_status_t 错误枚举
 */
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

/**
 * @brief 查询BH1750光照强度
 * @param light_level 光照强度指针，成功时写入光照强度值
 * @return sensor_status_t 错误枚举
 */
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