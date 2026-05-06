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

extern uint16_t localPort; // 定义端口

/**
 * @brief 主控模块数据储存位置枚举
 * @note 用于统一管理所有设置数据的存储位置
 */
typedef enum
{

    STORAGE_BLE_HID_DEVICE_MODE = 2, // 蓝牙HID设备模式选择

    STORAGE_WIFI_AP_ENABLE = 3,  // WiFi AP模式是否开启
    STORAGE_WIFI_STA_ENABLE = 4, // WiFi STA模式是否开启

    // // 语音模块设置数据 (1-10)
    // STORAGE_VOICE_POWER_ON_ANNOUNCEMENT = 1, // 是否执行上电播报
    // STORAGE_VOICE_VOLUME_LEVEL = 2,          // 语音助手音量

    // // 外设模块设置数据 (11-25)
    // STORAGE_SERVO_INVERT_DIRECTION = 11, // 是否翻转舵机开关时的控制方向

    // // 点灯科技设置 (26-35)
    // STORAGE_BLINKER_ENABLE = 26, // 是否启用点灯科技

    STORAGE_DEVICE_CONFIG_START = 30, // 设备配置存储起始地址
    STORAGE_DEVICE_CONFIG_END = 60,   // 设备配置存储结束地址

} storage_address_t;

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

// /**
//  * Flash Table 串口指令枚举 (commandSign "D")
//  * 用于键值对数据的存储、查询和持久化操作
//  */
// enum FlashTableCmd
// {
//     // ===== 哨兵值：定义Flash Table指令有效范围 =====
//     FT_CMD_MIN = 0,   // Flash Table指令下限
//     FT_CMD_MAX = 255, // Flash Table指令上限

//     FT_DATA_BUFFER = 40,   // 临时存放要写入的数据
//     FT_SAVE_TO_POS = 41,   // 保存数据到指定位置
//     FT_QUERY_DATA = 42,    // 查询指定位置的数据
//     FT_TRAVERSE_ALL = 43,  // 遍历所有数据
//     FT_SAVE_TO_FLASH = 44, // 保存数据到Flash文件
//     FT_REFRESH_LOCAL = 45, // 从Flash刷新数据到本地
// };

// /**
//  * 文件系统(FFAT)串口指令枚举 (commandSign "S")
//  * 用于文件、目录、文件系统空间及系统管理操作
//  */
// enum FileSystemCmd
// {
//     // ===== 哨兵值：定义文件系统指令有效范围 =====
//     FS_CMD_MIN = 0,   // 文件系统指令下限
//     FS_CMD_MAX = 255, // 文件系统指令上限

//     // 基本文件操作 (60-69)
//     FS_TEMP_BUFFER = 60,  // 临时信息缓冲区
//     FS_READ_FILE = 61,    // 读取任意文件
//     FS_DELETE_FILE = 62,  // 删除任意文件
//     FS_LIST_DIR = 63,     // 查询目录
//     FS_RENAME_FILE = 64,  // 重命名文件
//     FS_CREATE_WRITE = 65, // 创建并写入文件

//     // 空间信息操作 (70-74)
//     FS_GET_STORAGE = 70, // 获取存储空间信息
//     FS_GET_MEMORY = 71,  // 获取程序内存信息

//     // 系统管理操作 (75-79)
//     FS_RESERVED_75 = 75,   // 预留
//     FS_MOUNT_FS = 76,      // 挂载FFat文件系统
//     FS_UNMOUNT_FS = 77,    // 解除FFat挂载
//     FS_FORMAT_FS = 78,     // 格式化FFat文件系
//     FS_REBOOT_DEVICE = 79, // 重启ESP32
// };

// extern void handleFileSystemOp(FileSystemCmd commandId, String commandSign);
// extern void handleFlashTableOp(FlashTableCmd commandId, String commandSign);

#endif // APP_GLOBAL_TYPES_H