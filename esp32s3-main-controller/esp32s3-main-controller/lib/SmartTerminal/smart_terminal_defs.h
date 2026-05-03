#ifndef SMART_TERMINAL_DEFS_H
#define SMART_TERMINAL_DEFS_H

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

extern void handleFileSystemOp(FileSystemCmd commandId, String commandSign);
extern void handleFlashTableOp(FlashTableCmd commandId, String commandSign);

#endif // SMART_TERMINAL_DEFS_H