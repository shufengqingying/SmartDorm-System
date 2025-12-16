#ifndef LVGLBACKENDMANAGER_H
#define LVGLBACKENDMANAGER_H

#include <Arduino.h>
//=-=|LVGL|=-=//
#include <lvgl.h>
#include <ui.h>
#include "screens.h"

#include <TFT_eSPI.h>
#include <bb_captouch.h> // GT911触摸芯片库

// #include <BleCombo.h>          //蓝牙键鼠
#include <PubSubClient.h>      // MQTT协议库
#include "Adafruit_MAX1704X.h" // 电量检测芯片库
#include <Arduino_JSON.h>

//=-=|疏风的工具链|=-=//
#include "SF_Parsing.h"   //数据解析库
#include "SF_UDP_ESP32.h" //UDP通讯库
#include "SF_HeartLink.h" //网络心跳管理库
// #include "ESP32_FS.h"     //文件系统操作
// #include "SF_FlashTable.h" //Flash表格操作

#define SAVE_DATA_TIME 10000 // 保存数据到Flash的间隔时间(毫秒)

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

// 字库
//  extern const lv_font_t ui_font_ui_font_16_chinese_all;

//==--==|主界面模块|==--==
/**
 * @brief 主界面初始化
 * @note LVGL后端任务 子功能模块层: 主界面显示和导航
 */
extern void Main_init();

/**
 * @brief 主界面循环处理
 * @note LVGL后端任务 子功能模块层: 主界面状态更新
 */
extern void Main_loop();

//==--==|串口工具模块|==--==
/**
 * @brief 串口调试工具初始化
 * @note LVGL后端任务 子功能模块层: 串口通信工具
 */
extern void com_tools_uart_init();

/**
 * @brief 串口工具循环处理
 * @note LVGL后端任务 子功能模块层: 串口数据收发处理
 */
extern void com_tools_uart_loop();

//==--==|动画测试模块|==--==
/**
 * @brief 动画测试界面初始化
 * @note LVGL后端任务 子功能模块层: 动画效果测试
 */
extern void animation_test_init();

/**
 * @brief 动画测试循环处理
 * @note LVGL后端任务 子功能模块层: 动画状态更新
 */
extern void animation_test_loop();

//==--==|相册模块|==--==
/**
 * @brief 相册界面初始化
 * @note LVGL后端任务 子功能模块层: 图片浏览和管理
 */
extern void album_init();

/**
 * @brief 相册循环处理
 * @note LVGL后端任务 子功能模块层: 相册状态更新
 */
extern void album_loop();

//==--==|控制器模块|==--==
/**
 * @brief 控制器界面初始化
 * @note LVGL后端任务 子功能模块层: 设备控制面板
 */
extern void control_panel_init();

/**
 * @brief 控制器循环处理
 * @note LVGL后端任务 子功能模块层: 控制命令处理
 */
extern void control_panel_loop();

/**
 * @brief 发送UDP指令到CJ设备
 * @note LVGL后端任务 子功能模块层: 网络控制通信
 */
extern void udp_sent_uart_cj(String msg);

//==--==|键鼠连点器模块|==--==
/**
 * @brief 键鼠连点器初始化
 * @note LVGL后端任务 子功能模块层: 自动化键鼠控制
 */
extern void dev_ctrl_mouse_keyboard_init();

/**
 * @brief 键鼠连点器循环处理
 * @note LVGL后端任务 子功能模块层: 键鼠控制逻辑处理
 */
extern void dev_ctrl_mouse_keyboard_loop();

//==--==|鼠标旋转模块|==--==
/**
 * @brief 鼠标旋转器初始化
 * @note LVGL后端任务 子功能模块层: 游戏鼠标自动化
 */
extern void dev_ctrl_mouse_spin_init();

/**
 * @brief 鼠标旋转器循环处理
 * @note LVGL后端任务 子功能模块层: 鼠标控制逻辑处理
 */
extern void dev_ctrl_mouse_spin_loop();

//==--==|OneNet物联网模块|==--==
/**
 * @brief OneNet设置界面初始化
 * @note LVGL后端任务 子功能模块层: 物联网平台配置
 */
extern void settings_onenet_init();

/**
 * @brief OneNet设置循环处理
 * @note LVGL后端任务 子功能模块层: 物联网连接维护
 */
extern void settings_onenet_loop();

//==--==|宿舍管理模块|==--==
/**
 * @brief 宿舍管理系统初始化
 * @note LVGL后端任务 子功能模块层: 宿舍设备监控
 */
extern void dorm_manager_dashboard_setup();
/**
 * @brief 宿舍管理系统更新
 * @note LVGL后端任务 子功能模块层: 宿舍数据刷新
 */
extern void dorm_manager_dashboard_update();

//==--==|系统监控模块|==--==
/**
 * @brief 系统监控界面初始化
 * @note LVGL后端任务 子功能模块层: 系统资源监控
 */
extern void system_monitor_init();

/**
 * @brief 系统监控循环处理
 * @note LVGL后端任务 子功能模块层: 监控数据更新
 */
extern void system_monitor_loop();

#endif // LVGLBACKENDMANAGER_H