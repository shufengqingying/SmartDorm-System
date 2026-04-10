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

//==========|蓝牙HID设备|==========

typedef enum
{
    Disabled = 0,        // 0: 未启用
    Mouse = 1,           // 1: 鼠标
    KeyboardMouse = 2,   // 2: 键鼠
    Keyboard = 3,        // 3: 键盘
    TouchPad = 4,        // 4: 触摸板
    AbsoluteMouse = 5,   // 5: 绝对坐标鼠标
    DEVICE_MODE_MAX = 10 // 枚举上限
} DeviceMouseMode_t;
/**
 * @brief 设置蓝牙HID设备模式
 * @param mode 设备模式
 */
extern void ble_hid_set_mode(DeviceMouseMode_t mode);

// ==--==|蓝牙鼠标接口|==--==

/**
 * @brief 初始化BLE鼠标
 */
extern void network_BleMouse_init();
/**
 * @brief 停止BLE鼠标
 */
extern void network_BleMouse_end();
/**
 * @brief 获取BLE鼠标连接状态
 * @return true 已连接，false 未连接
 */
extern bool network_BleMouse_get_status();
/**
 * @brief 查询蓝牙鼠标是否已启用
 * @return true 已启用，false 已禁用
 */
extern bool ble_mouse_is_enabled(void);
/**
 * @brief 查询蓝牙鼠标是否已初始化
 * @return true 已初始化，false 未初始化
 */
extern bool ble_mouse_is_initialized(void);
/**
 * @brief 检查BLE鼠标按钮是否被按下
 * @param button 按钮类型
 * @return true 按钮被按下，false 按钮被释放
 */
extern bool network_BleMouse_is_pressed(uint8_t button);
/**
 * @brief 设置BLE鼠标电池电量
 * @param level 电池电量等级（0-100）
 */
extern void network_BleMouse_set_battery(uint8_t level);
/**
 * @brief 移动BLE鼠标光标和滚轮
 * @param x 水平移动量（-127 到 127）
 * @param y 垂直移动量（-127 到 127）
 * @param wheel 垂直滚轮移动量（-127 到 127）
 * @param hWheel 水平滚轮移动量（-127 到 127）
 */
extern void network_BleMouse_move(signed char x, signed char y, signed char wheel, signed char hWheel);
/**
 * @brief 点击BLE鼠标按钮
 * @param button 按钮类型
 */
extern void network_BleMouse_click(uint8_t button);

/**
 * @brief 按下BLE鼠标按钮
 * @param button 按钮类型
 */
extern void network_BleMouse_press(uint8_t button);

/**
 * @brief 释放BLE鼠标按钮
 * @param button 按钮类型
 */
extern void network_BleMouse_release(uint8_t button);

//==========|WiFi接口|==========

/**
 * @brief 设置STA模式启用状态
 * @param enable 启用状态：1-启用，0-禁用
 */
extern void wifi_config_set_sta_enable(bool enable);
/**
 * @brief 设置AP模式启用状态
 * @param enable 启用状态：1-启用，0-禁用
 */
extern void wifi_config_set_ap_enable(bool enable);

/**
 * @brief 获取STA模式启用状态
 * @return uint8_t 1-启用，0-禁用
 */
extern uint8_t wifi_config_get_sta_enable(void);
/**
 * @brief 获取AP模式启用状态
 * @return uint8_t 1-启用，0-禁用
 */
extern uint8_t wifi_config_get_ap_enable(void);

#endif // SMART_TERMINAL_DEFS_H