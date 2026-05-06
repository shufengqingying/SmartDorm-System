#ifndef PERIPHERAL_H
#define PERIPHERAL_H

#include "Arduino.h"
#include "app_global_types.h"   // 系统全局类型定义
#include "app_rtos_resources.h" // 系统 RTOS 全局资源

#include <Wire.h> // 用于SHT40和BH1750传感器的I2C通信

#define I2C_SDA 4
#define I2C_SCL 5
#define I2C_FREQ 100000 // I2C频率100kHz

#define FACTORY_RESET_HOLD_TIME 5000                       // 恢复出厂设置长按时间（毫秒）
#define SHT40_UPDATE_INTERVAL_MS 3000                      // SHT40传感器更新间隔
#define BH1750_UPDATE_INTERVAL_MS SHT40_UPDATE_INTERVAL_MS // BH1750传感器更新间隔

//==--==|工具中间件库|==--==
#if (FEATURE_STORAGE_ENABLE == FEATURE_ON) // 判断存储模块功能是否开启
#include "SF_FlashTable.h"                 // Flash 表格
#endif

#if (FEATURE_PARSER_ENABLE == FEATURE_ON) // 判断数据解析库功能是否开启
#include "SF_Parsing.h"                   //数据解析库
#endif

#if (FEATURE_BUTTON_ENABLE == FEATURE_ON) // 判断按键功能是否开启
#include "SF_button.h"                    // 按键库
#endif

#include "SF_HeartLink.h" //网络心跳管理库

//==========|传感器内部API|==========

/**
 * @brief 初始化舵机控制
 * @return bool 初始化是否成功
 */
extern bool servo_init();

/**
 * @brief 初始化SHT40传感器
 * @return sensor_status_t 初始化状态枚举
 */
extern sensor_status_t sht40_init();

/**
 * @brief 初始化BH1750传感器
 * @return sensor_status_t 初始化状态枚举
 */
extern sensor_status_t bh1750_init();

//==========|语音助手内部API|==========

/**
 * 语音助手指令枚举 (commandSign "R")
 * 用于语音模块控制的环境传感、设备控制和参数设置
 */
enum VoiceAssistantCmd
{
    // ===== 哨兵值：定义主指令有效范围 =====
    VOICE_CMD_MIN = 0,   // 主指令下限
    VOICE_CMD_MAX = 255, // 主指令上限

    // ===== 功能操作指令 (指令码 21) =====
    VOICE_CMD_MAIN = 21, // 主功能指令通道，具体功能由value值区分

    // ===== 参数设置指令 (独立指令码) =====
    VOICE_SET_TIMER_BASE = 22,     // 设置定时基础分钟
    VOICE_ADD_TIMER_EXTRA = 23,    // 增加定时额外分钟
    VOICE_SET_BOOT_ANNOUNCE = 24,  // 开关上电播报
    VOICE_SET_VOLUME_DIRECT = 25,  // 直接设置音量
    VOICE_SET_BLINKER_ENABLE = 26, // 设置点灯科技开关
};
/**
 * VOICE_CMD_MAIN (21) 指令的具体功能子枚举
 * 对应语音指令中的 value 值
 */
enum VoiceMainSubCmd
{
    // ===== 哨兵值：定义子功能有效范围 =====
    VOICE_SUB_MIN = 0,   // 子功能下限
    VOICE_SUB_MAX = 255, // 子功能上限

    // 设备控制
    VOICE_SUB_SERVO_ON = 1,      // 打开舵机
    VOICE_SUB_SERVO_OFF = 0,     // 关闭舵机
    VOICE_SUB_INVERT_SERVO = 10, // 翻转舵机方向

    // 环境数据查询
    VOICE_SUB_GET_TEMP = 2,     // 返回温度
    VOICE_SUB_GET_HUMIDITY = 3, // 返回湿度
    VOICE_SUB_GET_LIGHT = 4,    // 返回光照度
    VOICE_SUB_GET_TIME = 5,     // 返回时间
    VOICE_SUB_GET_IP = 6,       // 返回IP地址

    // 系统功能
    VOICE_SUB_BOOT_ANNOUNCE = 7, // 上电播报
    VOICE_SUB_TIMER_ALERT = 8,   // 定时提醒
    VOICE_SUB_QUERY_TIMER = 9,   // 查询定时
    VOICE_SUB_REBOOT = 11,       // 重启ESP32

    // 音量控制
    VOICE_SUB_VOLUME_UP = 12,   // 增大音量
    VOICE_SUB_VOLUME_DOWN = 13, // 减小音量
};

/**
 * @brief 处理语音助手的定时提醒功能
 */
extern void timer_handler();

/**
 * @brief 处理语音助手命令
 * @param commandId 命令ID
 * @param commandSign 命令标识
 */
extern void handleVoiceCommand(VoiceAssistantCmd commandId, String commandSign);

/**
 * @brief 语音助手初始化
 */
extern void voice_assistant_init();
#endif // PERIPHERAL_H