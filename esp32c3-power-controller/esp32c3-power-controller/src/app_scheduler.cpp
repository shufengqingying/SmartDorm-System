/*
四个任务 显示 外设 网络 存储
其中显示任务独立运行
而外设和网络服务需要等待存储服务初始化完成后才能运行


*/

#include "app_interface.h"      // 应用核心对外接口（app_init / app_loop）
#include "app_global_types.h"   // 全局数据类型定义
#include "app_rtos_resources.h" // RTOS 资源定义

#include "peripheral_scheduler.h" // 外设模块调度接口
#include "storage_scheduler.h"    // 存储模块调度接口
#include "display_scheduler.h"    // 显示模块调度接口
#include "network_scheduler.h"    // 网络模块调度接口

#include "SF_Log.h" // 全局日志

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
#define TASK_NO_AFFINITY tskNO_AFFINITY // 任务可在任一核心运行

#if (FEATURE_DISPLAY_ENABLE == FEATURE_ON) // 判断显示模块功能是否开启
// 显示任务
#define TASK_NAME_DISPLAY "Display_Task"
#define DISPLAY_STACK_SIZE TASK_STACK_SIZE_LARGE
#define DISPLAY_TASK_PRIORITY TASK_PRIORITY_LOW
#define DISPLAY_TASK_CORE TASK_CORE_1
TaskHandle_t task_display = NULL;
#endif

// 网络任务
#define TASK_NAME_NETWORK "Network_Task"
#define NETWORK_STACK_SIZE TASK_STACK_SIZE_MEDIUM
#define NETWORK_TASK_PRIORITY TASK_PRIORITY_HIGH
#define NETWORK_TASK_CORE TASK_CORE_1
TaskHandle_t task_network = NULL;

// 外设任务
#define TASK_NAME_PERIPHERAL "Peripheral_Task"
#define PERIPHERAL_STACK_SIZE TASK_STACK_SIZE_MEDIUM
#define PERIPHERAL_TASK_PRIORITY TASK_PRIORITY_NORMAL
#define PERIPHERAL_TASK_CORE TASK_CORE_0
TaskHandle_t task_peripheral = NULL;

#if (FEATURE_STORAGE_ENABLE == FEATURE_ON) // 判断存储模块功能是否开启
// 存储任务
#define TASK_NAME_STORAGE "Storage_Task"
#define STORAGE_STACK_SIZE TASK_STACK_SIZE_MEDIUM
#define STORAGE_TASK_PRIORITY TASK_PRIORITY_LOW
#define STORAGE_TASK_CORE TASK_CORE_0
TaskHandle_t task_storage = NULL;
#endif // (FEATURE_STORAGE_ENABLE == FEATURE_ON)

// ==--==|事件组定义|==--==

EventGroupHandle_t system_event_group = NULL;

// ==--==|信号量定义|==--==

// 示例：SemaphoreHandle_t xxx_mutex = NULL;

// ==--==|队列定义|==--==

// 示例：QueueHandle_t xxx_queue = NULL;

#if (FEATURE_DISPLAY_ENABLE == FEATURE_ON) // 判断显示模块功能是否开启
/**
 * @brief 显示任务
 * @note 调用间隔: 5ms
 */
void display_handler(void *parameter)
{
    display_init();
    while (1)
    {
        display_loop();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}
#endif

/**
 * @brief 网络任务
 * @note 调用间隔: 5ms
 */
void network_handler(void *param)
{
#if (FEATURE_STORAGE_ENABLE == FEATURE_ON) // 判断存储模块功能是否开启
    // 永久等待存储服务初始化完成标志位，不清除
    xEventGroupWaitBits(
        system_event_group,      // 事件组句柄
        EVENT_STORAGE_INIT_DONE, // 等待的标志位
        pdFALSE,                 // 退出时不自动清除
        pdTRUE,                  // 等待所有指定标志位
        portMAX_DELAY);          // 永久等待
#endif                           // (FEATURE_STORAGE_ENABLE == FEATURE_ON)

    network_init();
    while (1)
    {
        network_loop();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

/**
 * @brief 外设任务
 * @note 调用间隔: 5ms
 */
void peripheral_handler(void *parameter)
{
#if (FEATURE_STORAGE_ENABLE == FEATURE_ON) // 判断存储模块功能是否开启
    // 永久等待存储服务初始化完成标志位，不清除
    xEventGroupWaitBits(
        system_event_group,      // 事件组句柄
        EVENT_STORAGE_INIT_DONE, // 等待的标志位
        pdFALSE,                 // 退出时不自动清除
        pdTRUE,                  // 等待所有指定标志位
        portMAX_DELAY);          // 永久等待
#endif                           // (FEATURE_STORAGE_ENABLE == FEATURE_ON)

    peripheral_init();
    while (1)
    {
        peripheral_loop();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

#if (FEATURE_STORAGE_ENABLE == FEATURE_ON) // 判断存储模块功能是否开启
/**
 * @brief 存储任务
 * @note 调用间隔: 100ms
 */
void storage_handler(void *parameter)
{
    storage_init();

    // 通知存储服务初始化完成
    xEventGroupSetBits(system_event_group, EVENT_STORAGE_INIT_DONE);

    while (1)
    {
        storage_loop();
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
#endif // (FEATURE_STORAGE_ENABLE == FEATURE_ON)

void printTaskStackInfo(const char *taskName, TaskHandle_t taskHandle, size_t totalStack)
{
    // 获取高水位标记（以字为单位）
    UBaseType_t highWaterMark = uxTaskGetStackHighWaterMark(taskHandle);
    // 转换为字节
    size_t highWaterBytes = highWaterMark * sizeof(StackType_t);
    // 计算最大使用量
    size_t maxStackUsed = totalStack - highWaterBytes;
    // 输出高水位值
    LOG_INFO("[%s] 栈高水位值(剩余空间): %d字节 | 使用峰值: %d字节 | 使用率: %.1f%%",
             taskName, highWaterBytes, maxStackUsed, (maxStackUsed * 100.0) / totalStack);
}

void app_init()
{
    // 创建系统事件组
    system_event_group = xEventGroupCreate();
    if (system_event_group == NULL)
    {
        LOG_ERROR("Failed to create system event group!");
    }

    BaseType_t ret;

#if (FEATURE_STORAGE_ENABLE == FEATURE_ON) // 判断存储模块功能是否开启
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
        LOG_ERROR("Failed to create storage task!");
    }
#endif // (FEATURE_STORAGE_ENABLE == FEATURE_ON)

#if (FEATURE_DISPLAY_ENABLE == FEATURE_ON) // 判断显示模块功能是否开启
    // 创建显示任务
    ret = xTaskCreatePinnedToCore(
        display_handler,
        TASK_NAME_DISPLAY,
        DISPLAY_STACK_SIZE,
        NULL,
        DISPLAY_TASK_PRIORITY,
        &task_display,
        DISPLAY_TASK_CORE);
    if (ret != pdPASS)
    {
        LOG_ERROR("Failed to create display task!");
    }
#endif

    // 创建网络任务
    ret = xTaskCreatePinnedToCore(
        network_handler,
        TASK_NAME_NETWORK,
        NETWORK_STACK_SIZE,
        NULL,
        NETWORK_TASK_PRIORITY,
        &task_network,
        NETWORK_TASK_CORE);
    if (ret != pdPASS)
    {
        LOG_ERROR("Failed to create network task!");
    }

    // 创建外设任务
    ret = xTaskCreatePinnedToCore(
        peripheral_handler,
        TASK_NAME_PERIPHERAL,
        PERIPHERAL_STACK_SIZE,
        NULL,
        PERIPHERAL_TASK_PRIORITY,
        &task_peripheral,
        PERIPHERAL_TASK_CORE);
    if (ret != pdPASS)
    {
        LOG_ERROR("Failed to create peripheral task!");
    }

    LOG_INFO("All tasks created successfully");
}

void app_loop()
{
    // 可以在这里添加周期性的栈信息打印
    static uint32_t last_stack_info_time = 0;
    if ((uint32_t)(millis() - last_stack_info_time) >= 15000) // 每15秒打印一次
    {
        last_stack_info_time = millis();

// 打印各任务栈信息
#if (FEATURE_DISPLAY_ENABLE == FEATURE_ON) // 判断显示模块功能是否开启
// printTaskStackInfo(TASK_NAME_DISPLAY, task_display, DISPLAY_STACK_SIZE);
#endif

        // printTaskStackInfo(TASK_NAME_NETWORK, task_network, NETWORK_STACK_SIZE);
        // printTaskStackInfo(TASK_NAME_PERIPHERAL, task_peripheral, PERIPHERAL_STACK_SIZE);

#if (FEATURE_STORAGE_ENABLE == FEATURE_ON) // 判断存储模块功能是否开启
// printTaskStackInfo(TASK_NAME_STORAGE, task_storage, STORAGE_STACK_SIZE);
#endif // (FEATURE_STORAGE_ENABLE == FEATURE_ON)
    }
}