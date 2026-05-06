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
    EVENT_STORAGE_INIT_DONE = (1 << 0), // 存储初始化完成
    EVENT_NETWORK_CONNECTED = (1 << 1), // WiFi网络初始化完成
    // EVENT_MQTT_READY = (1 << 2),        // MQTT服务就绪
    // EVENT_SENSOR_DATA_READY = (1 << 3), // 传感器数据就绪
    EVENT_UI_INIT_DONE = (1 << 4),     // 用户界面初始化完成
    EVENT_SAVE_TIMER_START = (1 << 5), // 开始保存倒计时
    EVENT_SAVE_IMMEDIATE = (1 << 6),   // 立即触发保存，并且清除倒计时
    // 可以继续添加，最多32个事件
    EVENT_MAX = (1 << 31) // 最大事件位（可选）
} SystemEvent_t;
extern EventGroupHandle_t system_events;

// LVGL UI 触发的核心服务事件定义
typedef enum
{
    EVENT_UI_DISCOVER_DEVICES_REQUEST = (1 << 0),   // 请求进入设备发现模式
    EVENT_UI_EXIT_DISCOVER_MODE_REQUEST = (1 << 1), // 请求退出设备发现模式

} UIEvent_t;
extern EventGroupHandle_t uiEventGroup;

// 用于指示设备发现模式是否激活的信号量
extern SemaphoreHandle_t discoveryModeActiveSem;

// 用于向智能宿舍管理系统页面传递传感器数据
extern QueueHandle_t sensorDataQueue;

// 用于向智能宿舍管理系统页面传递传感器数据
extern QueueHandle_t sensorDataQueue;
// 户外传感器数据队列
extern QueueHandle_t outdoorSensorDataQueue;

#define ESPNOW_BUFFER_SIZE 512 // 同时作为队列消息大小 & 显示缓冲区参考
typedef struct
{
    char data[ESPNOW_BUFFER_SIZE + 1]; // +1 用于存储 '\0' 终止符
} EspNowMsg_t;

// 用于向espnow监视工具传递接收到的数据
extern QueueHandle_t espNowRxQueue;

#define ESPNOW_TX_BUFFER_SIZE 1024
typedef struct
{
    char data[ESPNOW_TX_BUFFER_SIZE + 1]; // +1 用于 '\0' 终止符
} EspNowTxMsg_t;

// 用于向 ESP-NOW 发送数据的队列
extern QueueHandle_t espNowTxQueue;

#endif // APP_RTOS_RESOURCES_H