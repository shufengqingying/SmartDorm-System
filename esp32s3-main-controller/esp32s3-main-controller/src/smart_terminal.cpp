/*
四个任务 显示 外设 网络 存储
其中显示任务独立运行
而外设和网络服务需要等待存储服务初始化完成后才能运行


*/

#include "app_interface.h"      // 应用核心对外接口（app_init / app_loop）
#include "app_global_types.h"   // 系统全局类型定义
#include "app_rtos_resources.h" // 系统 RTOS 全局资源

#include "peripheral_scheduler.h" // 外设模块调度接口
#include "storage_scheduler.h"    // 存储模块调度接口
#include "display_scheduler.h"    // 显示模块调度接口
#include "network_scheduler.h"    // 网络模块调度接口

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

// 日志标签
#define LOG_TAG "AppScheduler"

#if ENABLE_LOG_INFO
#define LOG_INFO(fmt, ...) SF_Log_Info(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(fmt, ...) \
    do                     \
    {                      \
    } while (0)
#endif

#if ENABLE_LOG_WARN
#define LOG_WARN(fmt, ...) SF_Log_Warn(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(fmt, ...) \
    do                     \
    {                      \
    } while (0)
#endif

#if ENABLE_LOG_ERROR
#define LOG_ERROR(fmt, ...) SF_Log_Error(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_ERROR(fmt, ...) \
    do                      \
    {                       \
    } while (0)
#endif

#if ENABLE_LOG_DEBUG
#define LOG_DEBUG(fmt, ...) SF_Log_Debug(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(fmt, ...) \
    do                      \
    {                       \
    } while (0)
#endif

// 常用任务空间大小
#define TASK_STACK_SIZE_TINY (512)        // 0.5KB
#define TASK_STACK_SIZE_SMALL (3 * 1024)  // 3KB
#define TASK_STACK_SIZE_MEDIUM (5 * 1024) // 5KB
#define TASK_STACK_SIZE_LARGE (8 * 1024)  // 8KB

// 常用任务优先级
#define TASK_PRIORITY_IDLE 0     // 空闲/后台
#define TASK_PRIORITY_LOW 1      // 低优先级任务
#define TASK_PRIORITY_NORMAL 2   // 普通业务
#define TASK_PRIORITY_HIGH 3     // 高优先级
#define TASK_PRIORITY_REALTIME 4 // 实时关键任务

// 任务运行核心
#define TASK_CORE_0 0
#define TASK_CORE_1 1
#define TASK_NO_AFFINITY tskNO_AFFINITY

// ==--==|事件组|==--==

// 初始化事件组
EventGroupHandle_t system_events = NULL;
// LVGL UI 向核心服务发送事件的事件组
EventGroupHandle_t uiEventGroup = NULL;

// ==--==|信号量|==--==

// 用于指示设备发现模式是否激活的信号量
SemaphoreHandle_t discoveryModeActiveSem = NULL;

// ==--==|队列|==--==

// 用于向智能宿舍管理系统页面传递传感器数据
QueueHandle_t sensorDataQueue = NULL;
// 户外传感器数据队列
QueueHandle_t outdoorSensorDataQueue = NULL;
// 用于向espnow监视工具传递接收到的数据
QueueHandle_t espNowRxQueue = NULL;
// 用于向 ESP-NOW 发送数据的队列
QueueHandle_t espNowTxQueue = NULL;

// 网络任务
#define TASK_NAME_NETWORK "Network_Task"
#define NETWORK_STACK_SIZE TASK_STACK_SIZE_LARGE
#define NETWORK_TASK_PRIORITY TASK_PRIORITY_HIGH
#define NETWORK_TASK_CORE TASK_CORE_1 // 网络任务运行在核心1
TaskHandle_t task_network = NULL;

// LVGL后端任务
#define TASK_NAME_LVGL_BACKEND "LVGL_Backend_Task"
#define LVGL_BACKEND_STACK_SIZE TASK_STACK_SIZE_LARGE
#define LVGL_BACKEND_TASK_PRIORITY TASK_PRIORITY_LOW
#define LVGL_BACKEND_TASK_CORE TASK_CORE_1 // LVGL任务运行在核心1
TaskHandle_t task_lvgl_backend = NULL;

// 外设任务
#define TASK_NAME_PERIPHERAL "Peripheral_Task"
#define PERIPHERAL_STACK_SIZE TASK_STACK_SIZE_MEDIUM
#define PERIPHERAL_TASK_PRIORITY TASK_PRIORITY_NORMAL
#define PERIPHERAL_TASK_CORE TASK_CORE_0 // 外设任务运行在核心0
TaskHandle_t task_peripheral = NULL;

// 在现有任务配置后面添加存储任务配置
// 存储服务任务
#define TASK_NAME_STORAGE "Storage_Task"
#define STORAGE_STACK_SIZE TASK_STACK_SIZE_MEDIUM
#define STORAGE_TASK_PRIORITY TASK_PRIORITY_LOW
#define STORAGE_TASK_CORE TASK_CORE_0 // 存储任务运行在核心0
TaskHandle_t task_storage = NULL;

#if (FEATURE_STORAGE_ENABLE == FEATURE_ON) // 判断存储模块功能是否开启
/**
 * @brief 存储任务
 * @note 调用间隔: 100ms
 */
void storage_handler(void *parameter)
{
    storage_init();

    // 通知存储服务初始化完成
    xEventGroupSetBits(system_events, EVENT_STORAGE_INIT_DONE);

    while (1)
    {
        storage_loop();
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
#endif // (FEATURE_STORAGE_ENABLE == FEATURE_ON)

void peripheral_handler(void *parameter)
{
    // 永久等待存储服务初始化完成标志位，不清除
    xEventGroupWaitBits(
        system_events,           // 事件组句柄
        EVENT_STORAGE_INIT_DONE, // 等待的标志位
        pdFALSE,                 // 退出时不自动清除
        pdTRUE,                  // 等待所有指定标志位
        portMAX_DELAY);          // 永久等待

    peripheral_init();
    while (1)
    {
        peripheral_loop();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void network_handler(void *param)
{
    // 永久等待存储服务初始化完成标志位，不清除
    xEventGroupWaitBits(
        system_events,           // 事件组句柄
        EVENT_STORAGE_INIT_DONE, // 等待的标志位
        pdFALSE,                 // 退出时不自动清除
        pdTRUE,                  // 等待所有指定标志位
        portMAX_DELAY);          // 永久等待

    network_init();

    if (system_events != NULL)
    {
        xEventGroupSetBits(system_events, EVENT_NETWORK_CONNECTED);
    }

    while (1)
    {
        // 网络状态监控
        network_loop();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void lvgl_backend_handler(void *parameter)
{
    display_init();

    // 初始化完成，设置事件标志
    if (system_events != NULL)
    {
        xEventGroupSetBits(system_events, EVENT_UI_INIT_DONE);
    }

    while (1)
    {
        display_loop();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void printTaskStackInfo(const char *taskName, TaskHandle_t taskHandle, size_t totalStack)
{
    // 获取高水位标记（以字为单位）
    UBaseType_t highWaterMark = uxTaskGetStackHighWaterMark(taskHandle);

    // 转换为字节
    size_t highWaterBytes = highWaterMark * sizeof(StackType_t);

    // 计算最大使用量
    size_t maxStackUsed = totalStack - highWaterBytes;

    // 输出高水位值
    Serial.printf("[%s] 栈高水位值(剩余空间): %d字节 | 使用峰值: %d字节 | 使用率: %.1f%%\r\n",
                  taskName, highWaterBytes, maxStackUsed, (maxStackUsed * 100.0) / totalStack);
}

void app_init()
{
    // 创建系统事件组
    system_events = xEventGroupCreate();
    if (system_events == NULL)
    {
        Serial.println("ERROR: Failed to create system event group!");
    }

    BaseType_t ret;

    // 创建 LVGL UI 专用事件组 用于 UI 向核心服务发送命令
    uiEventGroup = xEventGroupCreate();
    if (uiEventGroup == NULL)
    {
        Serial.println("ERROR: Failed to create LVGL UI event group!");
        configASSERT(uiEventGroup);
    }

    // 创建 ESP-NOW 接收队列 储存1条消息
    espNowRxQueue = xQueueCreate(1, sizeof(EspNowMsg_t));
    if (espNowRxQueue == NULL)
    {
        Serial.println("ERROR: Failed to create espNowRxQueue!");
        configASSERT(NULL);
    }

    // 新增：创建 ESP-NOW 发送队列 储存2条消息
    espNowTxQueue = xQueueCreate(2, sizeof(EspNowTxMsg_t)); // 可缓存3条待发送消息
    if (espNowTxQueue == NULL)
    {
        Serial.println("ERROR: Failed to create espNowTxQueue!");
        configASSERT(NULL);
    }

    // 创建二进制信号量 初始为 0，表示未开启设备发现模式
    discoveryModeActiveSem = xSemaphoreCreateBinary();
    configASSERT(discoveryModeActiveSem != NULL);

    // 创建LVGL后端任务
    ret = xTaskCreatePinnedToCore(
        lvgl_backend_handler,
        TASK_NAME_LVGL_BACKEND,
        LVGL_BACKEND_STACK_SIZE,
        NULL,
        LVGL_BACKEND_TASK_PRIORITY,
        &task_lvgl_backend,
        LVGL_BACKEND_TASK_CORE); // 使用宏定义的核心
    if (ret != pdPASS)
    {
        Serial.println("ERROR: Failed to create LVGL backend task!");
    }

    // 创建网络任务
    ret = xTaskCreatePinnedToCore(
        network_handler,
        TASK_NAME_NETWORK,
        NETWORK_STACK_SIZE,
        NULL,
        NETWORK_TASK_PRIORITY,
        &task_network,
        NETWORK_TASK_CORE); // 使用宏定义的核心
    if (ret != pdPASS)
    {
        Serial.println("ERROR: Failed to create network task!");
    }

    // 创建外设任务
    ret = xTaskCreatePinnedToCore(
        peripheral_handler,
        TASK_NAME_PERIPHERAL,
        PERIPHERAL_STACK_SIZE,
        NULL,
        PERIPHERAL_TASK_PRIORITY,
        &task_peripheral,
        PERIPHERAL_TASK_CORE); // 使用宏定义的核心
    if (ret != pdPASS)
    {
        Serial.println("ERROR: Failed to create peripheral task!");
    }

    // 创建存储任务
    ret = xTaskCreatePinnedToCore(
        storage_handler,
        TASK_NAME_STORAGE,
        STORAGE_STACK_SIZE,
        NULL,
        STORAGE_TASK_PRIORITY,
        &task_storage,
        STORAGE_TASK_CORE);
    if (ret != pdPASS)
    {
        Serial.println("ERROR: Failed to create storage task!");
    }

    Serial.println("All tasks created successfully");
}

void app_loop()
{
    // 可以在这里添加周期性的栈信息打印
    static uint32_t last_stack_info_time = 0;
    if ((uint32_t)(millis() - last_stack_info_time) >= 15000) // 每15秒打印一次
    {
        last_stack_info_time = millis();

        // 打印各任务栈信息（可选）
        // printTaskStackInfo(TASK_NAME_LVGL_BACKEND, task_lvgl_backend, LVGL_BACKEND_STACK_SIZE);
        // printTaskStackInfo(TASK_NAME_NETWORK, task_network, NETWORK_STACK_SIZE);
        // printTaskStackInfo(TASK_NAME_PERIPHERAL, task_peripheral, PERIPHERAL_STACK_SIZE);
        // printTaskStackInfo(TASK_NAME_STORAGE, task_storage, STORAGE_STACK_SIZE);
    }
}