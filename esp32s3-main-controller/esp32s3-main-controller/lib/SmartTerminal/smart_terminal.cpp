#include "smart_terminal.h"
#include "FreeRTOS.h"

// 常用任务空间大小
#define TASK_STACK_SIZE_SMALL (3 * 1024)  // 3KB
#define TASK_STACK_SIZE_MEDIUM (5 * 1024) // 5KB
#define TASK_STACK_SIZE_LARGE (8 * 1024)  // 8KB

// 常用任务优先级
#define TASK_PRIORITY_LOW 1
#define TASK_PRIORITY_MEDIUM 2
#define TASK_PRIORITY_HIGH 3

// 任务运行核心
#define TASK_CORE_0 0
#define TASK_CORE_1 1
#define TASK_NO_AFFINITY tskNO_AFFINITY

// 初始化事件组
EventGroupHandle_t system_events = NULL;

// 网络任务
#define TASK_NAME_NETWORK "Network_Task"
#define NETWORK_STACK_SIZE TASK_STACK_SIZE_MEDIUM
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
#define PERIPHERAL_TASK_PRIORITY TASK_PRIORITY_MEDIUM
#define PERIPHERAL_TASK_CORE TASK_CORE_0 // 外设任务运行在核心0
TaskHandle_t task_peripheral = NULL;

// 在现有任务配置后面添加存储任务配置
// 存储服务任务
#define TASK_NAME_STORAGE "Storage_Task"
#define STORAGE_STACK_SIZE TASK_STACK_SIZE_SMALL
#define STORAGE_TASK_PRIORITY TASK_PRIORITY_LOW
#define STORAGE_TASK_CORE TASK_CORE_0 // 存储任务运行在核心0
TaskHandle_t task_storage = NULL;

void storage_handler(void *parameter)
{
    storage_init();
    while (1)
    {
        storage_loop();
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void peripheral_handler(void *parameter)
{
    peripheral_init();
    while (1)
    {
        peripheral_loop();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void network_handler(void *param)
{
    network_init();
    while (1)
    {
        // 网络状态监控
        network_loop();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void lvgl_backend_handler(void *parameter)
{
    lvgl_backend_init();
    while (1)
    {
        lvgl_backend_loop();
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

void smart_terminal_init()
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

void smart_terminal_loop()
{
    // 可以在这里添加周期性的栈信息打印
    // static uint32_t last_stack_info_time = 0;
    // if ((uint32_t)(millis() - last_stack_info_time) >= 15000) // 每15秒打印一次
    // {
    //     last_stack_info_time = millis();

    //     // 打印各任务栈信息（可选）
    //     printTaskStackInfo(TASK_NAME_LVGL_BACKEND, task_lvgl_backend, LVGL_BACKEND_STACK_SIZE);
    //     printTaskStackInfo(TASK_NAME_NETWORK, task_network, NETWORK_STACK_SIZE);
    //     printTaskStackInfo(TASK_NAME_PERIPHERAL, task_peripheral, PERIPHERAL_STACK_SIZE);
    //     printTaskStackInfo(TASK_NAME_STORAGE, task_storage, STORAGE_STACK_SIZE);
    // }
}