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

// 字库
//  extern const lv_font_t ui_font_ui_font_16_chinese_all;

/*/==-==|主页|==--==/*/
void screen_main_init();
void screen_main_loop();

extern String uart_buffer_screen;
void uart_screen_init();
void uart_screen_loop();
void lv_event_clear_arc_text(lv_event_t *e);
void lv_event_sent_arc_text(lv_event_t *e);
void lv_event_clear_lable_text(lv_event_t *e);
void lv_event_UDP_switch(lv_event_t *e);
void lv_event_UDP_switch_gb(lv_event_t *e);
void lv_event_switch_message_add_n(lv_event_t *e);

/*/==-==|动画测试页面|==--==/*/
void screen_animation_test_init();
void screen_animation_test_loop();

/*/==-==|原神图标页面|==--==/*/
void screen_yuan_shen_init();
void screen_yuan_shen_loop();

/*/==-==|悟空图标页面|==--==/*/
void screen_wu_kong_init();
void screen_wu_kong_loop();
void udp_sent_uart_cj(String msg);
void lv_event_cb_touch_chakeable(lv_event_t *e);
void lv_event_cb_wk_up(lv_event_t *e);
void lv_event_cb_wk_down(lv_event_t *e);
void lv_event_cb_wk_left(lv_event_t *e);
void lv_event_cb_wk_right(lv_event_t *e);
void lv_event_cb_wk_function_1(lv_event_t *e);
void lv_event_cb_wk_function_2(lv_event_t *e);
void lv_event_cb_wk_function_3(lv_event_t *e);
void lv_event_cb_wk_function_4(lv_event_t *e);
void lv_event_cb_wk_function_5(lv_event_t *e);

/*/==-==|键鼠连点器页面|==--==/*/
void screen_script_mouse_keyboard_init();
void screen_script_mouse_keyboard_loop();

/*/==-==|鼠标旋转页面|==--==/*/
void screen_script_mouse_spin_init();
void screen_script_mouse_spin_loop();
void lv_event_cb_screen_script_mouse_spin_btn_1(lv_event_t *e);
void lv_event_cb_screen_script_mouse_spin_btn_2(lv_event_t *e);
void lv_event_cb_screen_script_mouse_spin_btn_3_on(lv_event_t *e);
void lv_event_cb_screen_script_mouse_spin_btn_4_off(lv_event_t *e);
void lv_event_cb_screen_script_mouse_spin_slider_1(lv_event_t *e);

/*/==-==|MQTT测试页面|==--==/*/
// void screen_screen_mqtt_device_init();

// void screen_screen_mqtt_device_loop();

//=/=-==|智能宿舍管理系统页面|==--==/*/
void dorm_manager_dashboard_setup();
void dorm_manager_dashboard_update();

/*/==-==|系统监控页面|==--==/*/
void system_monitor_setup();
void system_monitor_update();
#endif // LVGLBACKENDMANAGER_H