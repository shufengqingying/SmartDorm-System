#ifndef LVGLBACKENDMANAGER_H
#define LVGLBACKENDMANAGER_H

#include <Arduino.h>
#include "esp_log.h"
#include <lvgl.h>

// 项目内部头文件
#include "smart_terminal_defs.h" // 类型定义：枚举、结构体、常量
#include "smart_terminal_rtos.h" // FreeRTOS相关：队列、事件组、任务句柄

// EEZ Studio生成的界面库
#include <ui.h>      // 包含
#include "screens.h" // 包含所有LVGL对象和页面的定义
#include "images.h"  // 包含所有图像资源
#include "fonts.h"   // 包含所有字体资源

#include <TFT_eSPI.h>    // TFT显示屏驱动库
#include <bb_captouch.h> // GT911触摸芯片库

// #include <BleCombo.h>          //蓝牙键鼠
#include <PubSubClient.h>      // MQTT协议库
#include "Adafruit_MAX1704X.h" // 电量检测芯片库
#include <Arduino_JSON.h>      // JSON数据处理库

// WiFi 库
#include <WiFi.h>
#include "esp_wifi.h" // ESP32 WiFi底层库

#include <BleMouse.h> // 蓝牙鼠标库

// 疏风的工具链
#include "SF_Parsing.h"    //数据解析库
#include "SF_UDP_ESP32.h"  //UDP通讯库
#include "SF_HeartLink.h"  //网络心跳管理库
#include "ESP32_FS.h"      //文件系统操作
#include "SF_FlashTable.h" //Flash表格操作
#include "SF_button.h"     //按键处理库

#define SAVE_DATA_TIME 60000 // 保存数据到Flash的间隔时间(毫秒)

// 用于向智能宿舍管理系统页面传递传感器数据
extern QueueHandle_t sensorDataQueue;

// 户外传感器数据队列
extern QueueHandle_t outdoorSensorDataQueue;

// 储存触摸点的信息
struct TouchPoint
{
    uint8_t id; // 触摸点编号
    int32_t x;
    int32_t y;
    uint8_t isActive;   // 生命周期判断
    uint8_t touchstate; // 触摸的更新状态
    uint32_t time;      // 记录生命周期
    uint32_t area;      // 触摸点的面积
};
extern TouchPoint point[5]; // 定义5个触摸点

extern uint8_t isOpen_Touch; // 选择使用多点触摸还是单点 1单点 0多点

extern String uart_buffer_screen;

// 全字库
extern const lv_font_t ui_font_ui_font_16_chinese_all;

//==--==|主界面模块|==--==

/**
 * @brief 主界面初始化
 * @note  主界面显示和导航
 */
extern void Main_init();

/**
 * @brief 主界面循环处理
 * @note  主界面状态更新
 */
extern void Main_loop();

//==--==|设置模块|==--==

/**
 * @brief WiFi管理器初始化
 * @note  WiFi网络连接和配置界面初始化
 *       包括WiFi扫描、网络选择、密码输入、连接状态显示等功能
 */
extern void setting_wifi_manager_setup();

/**
 * @brief WiFi管理器循环处理
 * @note  WiFi连接状态监控与UI更新
 *       处理网络扫描结果、连接状态变化、自动重连等逻辑
 */
extern void setting_wifi_manager_loop();

/**
 * @brief WiFi连接界面初始化
 * @note  WiFi网络扫描和连接界面初始化
 *       包括WiFi网络列表扫描、密码输入、连接操作等功能
 */
extern void setting_wifi_manager_connect_setup();

/**
 * @brief WiFi连接界面循环处理
 * @note  WiFi网络扫描和连接处理
 *       处理网络扫描请求、连接状态监控、错误处理等逻辑
 */
extern void setting_wifi_manager_connect_loop();

/**
 * @brief WiFi AP模式配置界面初始化
 * @note  WiFi接入点模式配置界面初始化
 *       包括AP名称(SSID)设置、密码配置、最大连接数设置等功能
 */
extern void setting_wifi_manager_ap_setup();

/**
 * @brief WiFi AP模式配置界面循环处理
 * @note  AP配置保存和应用处理
 *       处理AP参数保存、配置验证、AP模式启动/停止控制等逻辑
 */
extern void setting_wifi_manager_ap_loop();

/**
 * @brief 切换屏幕并带有动画效果
 * @param target 目标屏幕的双重指针（用于懒加载）
 * @param anim_type 动画类型
 * @param time 动画持续时间（ms），对应 lv_scr_load_anim 的 time 参数
 * @param delay 动画延迟时间（ms），对应 lv_scr_load_anim 的 delay 参数
 * @param target_init 屏幕初始化回调函数（当屏幕为NULL时调用）
 * @param auto_del 是否自动删除旧屏幕，默认false
 */
extern void switch_screen_with_anim(lv_obj_t **target,
                                    lv_scr_load_anim_t anim_type,
                                    uint32_t time,
                                    uint32_t delay,
                                    void (*target_init)(void),
                                    bool auto_del);

//==--==|串口工具模块|==--==

/**
 * @brief 串口调试工具初始化
 * @note  串口通信工具
 */
extern void com_tools_uart_init();

/**
 * @brief 串口工具循环处理
 * @note  串口数据收发处理
 */
extern void com_tools_uart_loop();

/**
 * @brief ESP-NOW 通信工具初始化
 * @note  ESP-NOW 通信工具
 */
extern void com_tools_espnow_init();
/**
 * @brief ESP-NOW 工具循环处理
 * @note  ESP-NOW 数据收发处理
 */
extern void com_tools_espnow_loop();

//==--==|动画测试模块|==--==

/**
 * @brief 动画测试界面初始化
 * @note  动画效果测试
 */
extern void animation_test_init();

/**
 * @brief 动画测试循环处理
 * @note  动画状态更新
 */
extern void animation_test_loop();

//==--==|相册模块|==--==

/**
 * @brief 相册界面初始化
 * @note  图片浏览和管理
 */
extern void album_init();

/**
 * @brief 相册循环处理
 * @note  相册状态更新
 */
extern void album_loop();

//==--==|控制器模块|==--==

/**
 * @brief 控制器界面初始化
 * @note  设备控制面板
 */
extern void control_panel_init();

/**
 * @brief 控制器循环处理
 * @note  控制命令处理
 */
extern void control_panel_loop();

/**
 * @brief 发送UDP指令到CJ设备
 * @note  网络控制通信
 */
extern void udp_sent_uart_cj(String msg);

//==--==|键鼠连点器模块|==--==

extern BleMouse bleMouse; // 可自定义设备名、制造商、电池电量

/**
 * @brief 键鼠连点器初始化
 * @note  自动化键鼠控制
 */
extern void dev_ctrl_mouse_keyboard_init();

/**
 * @brief 键鼠连点器循环处理
 * @note  键鼠控制逻辑处理
 */
extern void dev_ctrl_mouse_keyboard_loop();

//==--==|鼠标旋转模块|==--==

/**
 * @brief 鼠标旋转器初始化
 * @note  游戏鼠标自动化
 */
extern void dev_ctrl_mouse_spin_init();

/**
 * @brief 鼠标旋转器循环处理
 * @note  鼠标控制逻辑处理
 */
extern void dev_ctrl_mouse_spin_loop();

//==--==|OneNet物联网模块|==--==

/**
 * @brief OneNet设置界面初始化
 * @note  物联网平台配置
 */
extern void settings_onenet_init();

/**
 * @brief OneNet设置循环处理
 * @note  物联网连接维护
 */
extern void settings_onenet_loop();

//==--==|宿舍管理模块|==--==

/**
 * @brief 宿舍管理系统初始化
 * @note  宿舍设备监控
 */
extern void dorm_monitor_setup();
/**
 * @brief 宿舍管理系统更新
 * @note  宿舍数据刷新
 */
extern void dorm_monitor_loop();

/**
 * @brief 宿舍监控设备列表界面初始化
 * @note  宿舍设备监控与管理
 *       包含设备列表显示、设备开关控制、设备状态监控等功能
 */
extern void dorm_monitor_devices_init();
/**
 * @brief 宿舍监控设备列表循环处理
 * @note  设备数据更新与UI刷新
 *       更新设备状态、处理用户交互、同步设备配置等
 */
extern void dorm_monitor_devices_loop();

/**
 * @brief 宿舍监控更多设置界面初始化
 * @note  更多功能
 */
extern void dorm_monitor_more_init();
/**
 * @brief 宿舍监控更多设置循环处理
 * @note  更多功能
 */
extern void dorm_monitor_more_loop();

//==--==|系统监控模块|==--==

/**
 * @brief 系统监控界面初始化
 * @note  系统资源监控
 */
extern void system_monitor_init();

/**
 * @brief 系统监控循环处理
 * @note  监控数据更新
 */
extern void system_monitor_loop();

#endif // LVGLBACKENDMANAGER_H