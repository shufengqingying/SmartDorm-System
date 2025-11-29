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

//====================|舵机状态结构体|====================//
typedef struct
{
    uint8_t invert_direction; // 方向反转：0=正常，1=反转
    uint16_t current_angle;   // 当前角度
    bool is_initialized;      // 是否已初始化
} servo_status_t;

//====================|函数声明|====================//
// I2C初始化函数
void i2c_init();

// 舵机控制函数
void servo_control_light(light_control_cmd_t cmd);
bool servo_init();
void servo_set_angle(servo_angle_t angle);

// 传感器初始化函数
bool sht40_init();
bool bh1750_init();

// 传感器数据读取函数
float sht40_read_temperature();
float sht40_read_humidity();
float bh1750_read_light_level();

// 外设控制函数
void control_light_with_servo(String state);

#endif