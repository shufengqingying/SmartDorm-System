#ifndef LIGHT_CONTROLLER_H
#define LIGHT_CONTROLLER_H

#include <Arduino.h>

#define BLINKER_ENABLE_DEFAULT 1 // 点灯科技功能默认使能标志：1=启用点灯科技，0=禁用点灯科技
#define CONNECT_WIFI_DEFAULT 0   // WiFi连接功能默认使能标志：1=启用WiFi连接，0=禁用WiFi连接
#define CONNECT_TO_AP_DEFAULT 1  // 主机AP连接模式默认值：1=连接主机AP热点，0=连接路由器WiFi

// 事件组系统事件
typedef enum
{
    EVENT_STORAGE_INIT_DONE = (1 << 0), // 存储服务模块初始化完成
    EVENT_NETWORK_CONNECTED = (1 << 1), // WiFi网络服务模块初始化完成
    EVENT_WIFI_ENABLED = (1 << 2),      // WiFi连接已启用
    EVENT_WIFI_HOST_AP = (1 << 3),      // WiFi连接为主机AP网络

    EVENT_BLINKER_CONNECTED = (1 << 10),    // Blinker服务器心跳建立
    EVENT_BLINKER_DISCONNECTED = (1 << 11), // Blinker服务器心跳断开

    EVENT_MAX = (1 << 31) // 最大事件位（可选）
} SystemEvent_t;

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
 * @brief 灯控模块数据储存位置枚举
 * @note 用于统一管理所有设置数据的存储位置
 */
typedef enum
{
    // 语音模块设置数据 (1-10)
    STORAGE_VOICE_POWER_ON_ANNOUNCEMENT = 1, // 是否执行上电播报
    STORAGE_VOICE_VOLUME_LEVEL = 2,          // 语音助手音量

    // 外设模块设置数据 (11-25)
    STORAGE_SERVO_INVERT_DIRECTION = 11, // 是否翻转舵机开关时的控制方向

    // 点灯科技设置 (26-35)
    STORAGE_BLINKER_ENABLE = 26, // 是否启用点灯科技

    // 网络相关设置 (36-39)
    STORAGE_NETWORK_CONNECT_TO_AP = 36, // 是否连接主控模块的AP热点进行通讯
    STORAGE_NETWORK_CONNECT_WIFI = 37,  // 是否连接WiFi
} storage_address_t;

/**
 * Flash Table 串口指令枚举 (commandSign "D")
 * 用于键值对数据的存储、查询和持久化操作
 */
enum FlashTableCmd
{
    // ===== 哨兵值：定义Flash Table指令有效范围 =====
    FT_CMD_MIN = 0,   // Flash Table指令下限
    FT_CMD_MAX = 255, // Flash Table指令上限

    FT_DATA_BUFFER = 40,   // 临时存放要写入的数据
    FT_SAVE_TO_POS = 41,   // 保存数据到指定位置
    FT_QUERY_DATA = 42,    // 查询指定位置的数据
    FT_TRAVERSE_ALL = 43,  // 遍历所有数据
    FT_SAVE_TO_FLASH = 44, // 保存数据到Flash文件
    FT_REFRESH_LOCAL = 45, // 从Flash刷新数据到本地
};

/**
 * 文件系统(FFAT)串口指令枚举 (commandSign "S")
 * 用于文件、目录、文件系统空间及系统管理操作
 */
enum FileSystemCmd
{
    // ===== 哨兵值：定义文件系统指令有效范围 =====
    FS_CMD_MIN = 0,   // 文件系统指令下限
    FS_CMD_MAX = 255, // 文件系统指令上限

    // 基本文件操作 (60-69)
    FS_TEMP_BUFFER = 60,  // 临时信息缓冲区
    FS_READ_FILE = 61,    // 读取任意文件
    FS_DELETE_FILE = 62,  // 删除任意文件
    FS_LIST_DIR = 63,     // 查询目录
    FS_RENAME_FILE = 64,  // 重命名文件
    FS_CREATE_WRITE = 65, // 创建并写入文件

    // 空间信息操作 (70-74)
    FS_GET_STORAGE = 70, // 获取存储空间信息
    FS_GET_MEMORY = 71,  // 获取程序内存信息

    // 系统管理操作 (75-79)
    FS_RESERVED_75 = 75,   // 预留
    FS_MOUNT_FS = 76,      // 挂载FFat文件系统
    FS_UNMOUNT_FS = 77,    // 解除FFat挂载
    FS_FORMAT_FS = 78,     // 格式化FFat文件系
    FS_REBOOT_DEVICE = 79, // 重启ESP32
};

// 系统初始化状态事件组
extern EventGroupHandle_t system_events;
// 控制点灯科技是否启用的信号量
extern SemaphoreHandle_t blinker_enable_semaphore;

struct NTPTime
{
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t weekday;
};

extern NTPTime ntptime;
extern void light_controller_steup();
extern void light_controller_update();

extern void network_setup();
extern void network_update();

extern void peripheral_setup();
extern void peripheral_update();

//=--==|Flash数据储存管理|==--==//
extern void storage_setup(void);
extern void storage_update(void);
extern void handleFileSystemOp(FileSystemCmd commandId, String commandSign);
extern void handleFlashTableOp(FlashTableCmd commandId, String commandSign);

// 点灯科技
extern void blinker_setup();
extern void blinker_update();
// 点灯科技WiFi管理函数
#endif // LIGHT_CONTROLLER_H