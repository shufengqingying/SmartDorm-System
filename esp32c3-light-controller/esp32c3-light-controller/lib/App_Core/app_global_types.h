#ifndef APP_GLOBAL_TYPES_H
#define APP_GLOBAL_TYPES_H

#include "Arduino.h"

// ==--==|功能开关基值|==--==
#define FEATURE_OFF 0
#define FEATURE_ON 1

// ==--==|外设模块功能开关|==--==
#define FEATURE_PERIPHERAL_ENABLE FEATURE_ON // 外设模块总开关
#define FEATURE_BUTTON_ENABLE FEATURE_OFF    // 按钮功能（虚拟/实体）
#define FEATURE_PARSER_ENABLE FEATURE_ON     // 数据解析库功能

// ==--==|存储模块功能开关|==--==
#define FEATURE_STORAGE_ENABLE FEATURE_ON // 存储模块总开关

// ==--==|显示模块功能开关|==--==
#define FEATURE_DISPLAY_ENABLE FEATURE_OFF    // 显示模块总开关
#define FEATURE_TOUCH_MULTI_ENABLE FEATURE_ON // 触摸多点功能

// ==--==|网络模块功能开关|==--==
#define FEATURE_NETWORK_ENABLE FEATURE_ON      // 网络模块总开关
#define FEATURE_WIFI_NTP_ENABLE FEATURE_ON     // WiFi NTP 时间同步
#define FEATURE_WIFI_NETWORK_ENABLE FEATURE_ON // WiFi 网络云平台
#define FEATURE_TCP_ENABLE FEATURE_ON          // TCP 通讯
#define FEATURE_UDP_ENABLE FEATURE_ON          // UDP 通讯

/*
 * 全局数据类型定义
 * 存放整个系统共享的枚举、结构体、联合体、类型别名等
 */

//==--==|工具中间件库|==--==
#include "SF_Log.h" // 全局日志

/**
 * @brief 主控模块数据储存位置枚举
 * @note 用于统一管理所有设置数据的存储位置
 */
typedef enum
{
    STORAGE_INVALID = 0, // 无效/未使用

    STORAGE_BLE_HID_DEVICE_MODE, // 蓝牙HID设备模式选择

    STORAGE_DEVICE_CONFIG_START = 1, // 设备配置存储起始地址

    STORAGE_DEVICE_CONFIG_END = 5, // 设备配置存储结束地址

    // 语音模块设置数据 (1-10)
    STORAGE_VOICE_POWER_ON_ANNOUNCEMENT = 6, // 是否执行上电播报
    STORAGE_VOICE_VOLUME_LEVEL,              // 语音助手音量

    // 外设模块设置数据 (11-25)
    STORAGE_SERVO_INVERT_DIRECTION, // 是否翻转舵机开关时的控制方向

    // 点灯科技设置 (26-35)
    STORAGE_BLINKER_ENABLE, // 是否启用点灯科技

    // 网络相关设置 (36-39)
    STORAGE_NETWORK_CONNECT_TO_AP, // 是否连接主控模块的AP热点进行通讯
    STORAGE_NETWORK_CONNECT_WIFI,  // 是否连接WiFi

    // STORAGE_WIFI_AP_ENABLE,  // WiFi AP模式是否开启
    // STORAGE_WIFI_STA_ENABLE, // WiFi STA模式是否开启

    // // 语音模块设置数据 (1-10)
    // STORAGE_VOICE_POWER_ON_ANNOUNCEMENT = 1, // 是否执行上电播报
    // STORAGE_VOICE_VOLUME_LEVEL = 2,          // 语音助手音量

    // // 外设模块设置数据 (11-25)
    // STORAGE_SERVO_INVERT_DIRECTION = 11, // 是否翻转舵机开关时的控制方向

    // // 点灯科技设置 (26-35)
    // STORAGE_BLINKER_ENABLE = 26, // 是否启用点灯科技

    // STORAGE_DEVICE_CONFIG_START, // 设备配置存储起始地址
    // STORAGE_DEVICE_CONFIG_END,   // 设备配置存储结束地址

    STORAGE_MAX = 300 // 最大值上限，用于边界检查
} storage_address_t;

/**
 * @brief 传感器状态枚举
 */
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

/**
 * @brief NTP时间结构体
 */
struct NTPTime
{
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t weekday;
};
extern NTPTime ntptime;

#endif // APP_GLOBAL_TYPES_H