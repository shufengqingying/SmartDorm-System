#ifndef APP_RTOS_RESOURCES_H
#define APP_RTOS_RESOURCES_H


#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>

/*
 * RTOS 全局资源定义
 * 声明任务句柄、队列、信号量等操作系统内核对象
 */

// 事件组系统事件
typedef enum
{
    EVENT_STORAGE_INIT_DONE = (1 << 0), // 存储服务初始化完成
    EVENT_SAVE_TIMER_START = (1 << 1),  // 开始保存倒计时
    EVENT_SAVE_IMMEDIATE = (1 << 2),    // 立即触发保存，并且清除倒计时

    // EVENT_NETWORK_CONNECTED = (1 << 1), // WiFi网络初始化完成
    // // EVENT_MQTT_READY = (1 << 2),        // MQTT服务就绪
    // // EVENT_SENSOR_DATA_READY = (1 << 3), // 传感器数据就绪
    // EVENT_UI_INIT_DONE = (1 << 4),     // 用户界面初始化完成
    // EVENT_SAVE_TIMER_START = (1 << 5), // 开始保存倒计时
    // EVENT_SAVE_IMMEDIATE = (1 << 6),   // 立即触发保存，并且清除倒计时
    // 最多32个事件
} SystemEventFlag_t;
extern EventGroupHandle_t system_event_group;

#endif // APP_RTOS_RESOURCES_H