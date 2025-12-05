#ifndef _smart_terminal_H_
#define _smart_terminal_H_
#include <Arduino.h>

// 事件组系统事件
typedef enum
{
    EVENT_STORAGE_INIT_DONE = (1 << 0), // 存储初始化完成
    EVENT_NETWORK_CONNECTED = (1 << 1), // WiFi网络初始化完成
    // EVENT_MQTT_READY = (1 << 2),        // MQTT服务就绪
    // EVENT_SENSOR_DATA_READY = (1 << 3), // 传感器数据就绪
    EVENT_UI_INIT_DONE = (1 << 4), // 用户界面初始化完成
    // 可以继续添加，最多32个事件
    EVENT_MAX = (1 << 31) // 最大事件位（可选）
} SystemEvent_t;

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

extern EventGroupHandle_t system_events;

extern uint16_t localPort; // 定义端口

// 用于向智能宿舍管理系统页面传递传感器数据
extern QueueHandle_t sensorDataQueue;
// 户外传感器数据队列
extern QueueHandle_t outdoorSensorDataQueue;

extern void smart_terminal_init(); // 初始化
extern void smart_terminal_loop(); // 循环运行

//=--==|网络相关|==--==//
extern void network_setup();
extern void network_update();

//=--==|LVGL后端管理|==--==//
extern void lvgl_backend_setup();
extern void lvgl_backend_update();

//=--==|外设相关|==--==//
void peripheral_setup();
void peripheral_update();

//=--==|Flash数据储存管理|==--==//
void storage_setup(void);
void storage_update(void);

/*******
    -----
    SFQY:
    2025-8-27
    增加了FlashTable库，实现本地数据储存功能
    2025-11-19
    完全重构程序框架，实现三层分层架构


    B站主页链接：【疏风轻影的个人空间-哔哩哔哩】 https://b23.tv/c9Fy7Dj 按住Ctrl+单击打开
    QQ群：疏风的嵌入式交流群【378338535】 答案：疏风
*/

#endif