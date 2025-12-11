#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#include <Arduino.h>
#include <Wire.h>
#include "BH1750.h"
#include <7semi_SHT4x.h>

//====================|I2C引脚定义|====================//
#define I2C_SDA 4
#define I2C_SCL 5

//====================|BH1750地址选择|====================//
#define BH1750_ADDRESS 0 // 0=默认地址0x23，1=地址0x5C

//====================|舵机控制枚举|====================//
typedef enum
{
    SERVO_ANGLE_0 = 0,
    SERVO_ANGLE_45 = 45,
    SERVO_ANGLE_90 = 90,
    SERVO_ANGLE_135 = 135,
    SERVO_ANGLE_180 = 180,
    SERVO_OFF = -1
} servo_angle_t;

//====================|灯光控制枚举|====================//
typedef enum
{
    LIGHT_CMD_TURN_ON = 0,
    LIGHT_CMD_TURN_OFF = 1
} light_control_cmd_t;

//====================|传感器状态枚举|====================//
typedef enum
{
    // 操作成功状态
    SENSOR_OK = 0, // 操作成功

    // 初始化相关状态
    SENSOR_INIT_OK,             // 初始化成功
    SENSOR_ALREADY_INITIALIZED, // 已经初始化过

    // 错误状态
    SENSOR_NOT_INITIALIZED, // 传感器未初始化
    SENSOR_READ_FAILURE,    // 读取失败
    SENSOR_INVALID_DATA,    // 无效数据
    SENSOR_PARAM_ERROR,     // 参数错误
    SENSOR_INIT_FAILED,     // 初始化失败
    SENSOR_INVALID_PARAM    // 无效参数
} sensor_status_t;

//====================|传感器状态结构体|====================//
typedef struct
{
    bool is_initialized;      // 是否已初始化
    float temperature;        // 温度值
    float humidity;           // 湿度值
    uint8_t read_error_count; // 读取错误计数（可选）
} sht40_status_t;

typedef struct
{
    bool is_initialized;      // 是否已初始化
    float light_level;        // 光照强度
    uint8_t read_error_count; // 读取错误计数（可选）
} bh1750_status_t;

//====================|舵机状态结构体|====================//
typedef struct
{
    uint8_t invert_direction; // 方向反转：0=正常，1=反转
    uint16_t current_angle;   // 当前角度
    bool is_initialized;      // 是否已初始化
} servo_status_t;

extern servo_status_t g_servo_status;

//====================|语音助手数据结构体|====================//
typedef struct
{
    bool enable_power_on_announcement; // 是否启用上电播报
    uint8_t volume_level;              // 音量等级
} voice_assistant_data_t;

extern voice_assistant_data_t g_voice_assistant_data;

//====================|函数声明|====================//
// I2C初始化函数
extern void i2c_init();

// 舵机控制函数
extern void servo_control_light(light_control_cmd_t cmd);
extern bool servo_init();
extern void servo_set_angle(servo_angle_t angle);

// SHT40传感器函数
extern sensor_status_t sht40_init();
extern sensor_status_t sht40_update_data();
extern sensor_status_t sht40_get_temperature(float *temperature);
extern sensor_status_t sht40_get_humidity(float *humidity);

// BH1750传感器函数
extern sensor_status_t bh1750_init();
extern sensor_status_t bh1750_update_data();
extern sensor_status_t bh1750_get_light_level(float *light_level);

#endif