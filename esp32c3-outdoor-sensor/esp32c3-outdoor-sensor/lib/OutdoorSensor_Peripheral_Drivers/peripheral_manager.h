#ifndef PERIPHERAL_MANAGER_H
#define PERIPHERAL_MANAGER_H

#include <Arduino.h>
#include <Wire.h>
#include "BH1750.h"
#include <7semi_SHT4x.h>

//====================|I2C引脚定义|====================//
#define I2C_SDA 4
#define I2C_SCL 5

//====================|BH1750地址选择|====================//
#define BH1750_ADDRESS 0 // 0=默认地址0x23，1=地址0x5C

//====================|传感器状态结构体|====================//
typedef struct
{
    bool is_initialized;      // 是否已初始化
    float temperature;        // 温度值
    float humidity;           // 湿度值
    uint8_t read_error_count; // 读取错误计数
} sht40_status_t;

typedef struct
{
    bool is_initialized;      // 是否已初始化
    float light_level;        // 光照强度
    uint8_t read_error_count; // 读取错误计数
} bh1750_status_t;

//====================|函数声明|====================//
// I2C初始化函数
void i2c_init();

// 传感器初始化函数
bool sht40_init();
bool bh1750_init();

// 传感器数据更新函数
void sht40_update_data();
void bh1750_update_data();

// 传感器数据查询函数
float sht40_get_temperature();
float sht40_get_humidity();
float bh1750_get_light_level();

#endif