#include "peripheral_manager.h"

//====================|BH1750全局变量|====================//
BH1750 bh1750_sensor;
bh1750_status_t bh1750_status = {false, 0.0, 0};

/**
 * @brief 初始化BH1750传感器
 * @return bool 初始化是否成功
 */
bool bh1750_init()
{
    if (bh1750_status.is_initialized)
    {
        Serial.println("[BH1750] 已经初始化过了");
        return true;
    }

    Serial.println("[BH1750] 开始初始化...");

    // 根据地址选择初始化
    uint8_t address = (BH1750_ADDRESS == 0) ? 0x23 : 0x5C;

    if (bh1750_sensor.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, address, &Wire))
    {
        bh1750_status.is_initialized = true;
        Serial.printf("[BH1750] 初始化成功，地址: 0x%02X\n", address);
        return true;
    }
    else
    {
        Serial.println("[BH1750] 初始化失败");
        return false;
    }
}

/**
 * @brief 读取BH1750光照强度
 * @return float 光照强度(lux)
 */
float bh1750_read_light_level()
{
    if (!bh1750_status.is_initialized)
    {
        Serial.println("[BH1750] 错误: 传感器未初始化");
        return -999.0;
    }

    if (bh1750_sensor.measurementReady())
    {
        float light_level = bh1750_sensor.readLightLevel();
        if (light_level >= 0)
        {
            bh1750_status.light_level = light_level;
            bh1750_status.read_error_count = 0;
            return light_level;
        }
        else
        {
            bh1750_status.read_error_count++;
            Serial.printf("[BH1750] 读取光照失败，错误码: %.0f\n", light_level);
            return -999.0;
        }
    }
    else
    {
        // 数据未就绪，返回上次的有效值
        return bh1750_status.light_level;
    }
}