#ifndef SMART_TERMINAL_RTOS_H
#define SMART_TERMINAL_RTOS_H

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
extern EventGroupHandle_t system_events;

// LVGL UI 触发的核心服务事件定义
typedef enum
{
    EVENT_UI_DISCOVER_DEVICES_REQUEST = (1 << 0),   // 请求进入设备发现模式
    EVENT_UI_EXIT_DISCOVER_MODE_REQUEST = (1 << 1), // 请求退出设备发现模式

} UIEvent_t;
extern EventGroupHandle_t uiEventGroup = NULL;

// 用于指示设备发现模式是否激活的信号量
extern SemaphoreHandle_t discoveryModeActiveSem = NULL;

// 用于向智能宿舍管理系统页面传递传感器数据
extern QueueHandle_t sensorDataQueue;

// 用于向智能宿舍管理系统页面传递传感器数据
extern QueueHandle_t sensorDataQueue;
// 户外传感器数据队列
extern QueueHandle_t outdoorSensorDataQueue;

#endif // SMART_TERMINAL_RTOS_H