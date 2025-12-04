#include "light_controller.h"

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

// 网络通信任务 - 负责WiFi连接、UDP通信和心跳管理
#define TASK_NAME_NETWORK "Network_Comm_Task"
#define NETWORK_STACK_SIZE TASK_STACK_SIZE_MEDIUM
#define NETWORK_TASK_PRIORITY TASK_PRIORITY_HIGH
#define NETWORK_TASK_CORE TASK_NO_AFFINITY // 运行在空闲核心
TaskHandle_t task_network = NULL;

// 灯光控制任务 - 负责舵机控制和传感器数据采集
#define TASK_NAME_LIGHT_CONTROL "Light_Control_Task"
#define LIGHT_CONTROL_STACK_SIZE TASK_STACK_SIZE_MEDIUM
#define LIGHT_CONTROL_TASK_PRIORITY TASK_PRIORITY_MEDIUM
#define LIGHT_CONTROL_TASK_CORE TASK_NO_AFFINITY // 运行在空闲核心
TaskHandle_t task_light_control = NULL;

// 在现有任务配置后面添加存储任务配置
// 存储服务任务
#define TASK_NAME_STORAGE "Storage_Task"
#define STORAGE_STACK_SIZE TASK_STACK_SIZE_SMALL
#define STORAGE_TASK_PRIORITY TASK_PRIORITY_LOW
#define STORAGE_TASK_CORE TASK_CORE_0 // 存储任务运行在核心0
TaskHandle_t task_storage = NULL;

// 在现有任务配置后面添加Blinker任务配置
// Blinker云平台任务
#define TASK_NAME_BLINKER "Blinker_Task"
#define BLINKER_STACK_SIZE TASK_STACK_SIZE_MEDIUM
#define BLINKER_TASK_PRIORITY TASK_PRIORITY_MEDIUM
#define BLINKER_TASK_CORE TASK_NO_AFFINITY // 运行在空闲核心
TaskHandle_t task_blinker = NULL;

// 系统初始化状态事件组
EventGroupHandle_t system_events = NULL;
// 控制点灯科技运行的信号量
SemaphoreHandle_t blinker_enable_semaphore = NULL;

// Blinker任务处理函数
void blinker_handler(void *parameter)
{
    Serial.println("[Blinker] 任务启动，等待使能信号...");

    // 等待使能信号量（永久阻塞，直到信号量被给出）
    if (xSemaphoreTake(blinker_enable_semaphore, portMAX_DELAY) == pdTRUE)
    {
        Serial.println("[Blinker] 获得使能信号，开始初始化...");

        // 初始化Blinker云平台
        blinker_setup();

        Serial.println("[Blinker] 进入主循环...");

        while (1)
        {
            blinker_update();              // 更新Blinker云平台
            vTaskDelay(pdMS_TO_TICKS(10)); // 10ms更新周期
        }
    }
    else
    {
        Serial.println("[Blinker] 错误: 无法获取使能信号量");
    }

    // 如果信号量获取失败，任务会永久挂起在这里
    vTaskSuspend(NULL); // 挂起当前任务
}

// 存储任务处理函数
void storage_handler(void *parameter)
{
    storage_setup();
    while (1)
    {
        storage_update();
        vTaskDelay(pdMS_TO_TICKS(100)); // 100ms更新周期
    }
}

// 灯光控制任务处理函数
void light_control_handler(void *parameter)
{
    peripheral_setup(); // 初始化外设
    while (1)
    {
        peripheral_update();          // 更新外设状态（舵机控制、传感器读取等）
        vTaskDelay(pdMS_TO_TICKS(1)); // 1ms更新周期
    }
}

// 网络任务处理函数
void network_handler(void *parameter)
{
    network_setup(); // 初始化网络
    while (1)
    {
        network_update();             // 更新网络状态（UDP通信、心跳管理等）
        vTaskDelay(pdMS_TO_TICKS(5)); // 5ms更新周期
    }
}

// 打印任务栈最高水位信息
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

// 初始化灯光控制器任务系统
void light_controller_steup()
{
    // 创建事件组
    system_events = xEventGroupCreate();
    if (system_events == NULL)
    {
        Serial.println("ERROR: Failed to create system event group!");
    }

    // 创建信号量
    blinker_enable_semaphore = xSemaphoreCreateBinary();

    if (blinker_enable_semaphore == NULL)
    {
        Serial.println("ERROR: Failed to create Blinker enable semaphore!");
    }
    else
    {
        Serial.println("[Blinker] 使能信号量创建成功，初始为阻塞状态");
    }

    BaseType_t ret;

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
        Serial.println("ERROR: Failed to create network communication task!");
    }

    ret = xTaskCreatePinnedToCore(
        light_control_handler,
        TASK_NAME_LIGHT_CONTROL,
        LIGHT_CONTROL_STACK_SIZE,
        NULL,
        LIGHT_CONTROL_TASK_PRIORITY,
        &task_light_control,
        LIGHT_CONTROL_TASK_CORE);
    if (ret != pdPASS)
    {
        Serial.println("ERROR: Failed to create light control task!");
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

    // 创建Blinker云平台任务
    ret = xTaskCreatePinnedToCore(
        blinker_handler,
        TASK_NAME_BLINKER,
        BLINKER_STACK_SIZE,
        NULL,
        BLINKER_TASK_PRIORITY,
        &task_blinker,
        BLINKER_TASK_CORE);

    if (ret != pdPASS)
    {
        Serial.println("ERROR: Failed to create Blinker cloud platform task!");
    }

    Serial.println("Light controller tasks created successfully");
    Serial.println("- Network_Comm_Task: WiFi, UDP, heartbeat management");
    Serial.println("- Light_Control_Task: Servo control, sensor data acquisition");
}

// 灯光控制器主循环
void light_controller_update()
{
    // 可以在这里添加周期性的栈信息打印或系统状态监控
    static uint32_t last_stack_info_time = 0;
    if ((uint32_t)(millis() - last_stack_info_time) >= 1000) // 每30秒打印一次任务状态
    {
        last_stack_info_time = millis();

        // 打印各任务栈信息
        printTaskStackInfo(TASK_NAME_NETWORK, task_network, NETWORK_STACK_SIZE);
        printTaskStackInfo(TASK_NAME_LIGHT_CONTROL, task_light_control, LIGHT_CONTROL_STACK_SIZE);
        printTaskStackInfo(TASK_NAME_STORAGE, task_storage, STORAGE_STACK_SIZE);
        printTaskStackInfo(TASK_NAME_BLINKER, task_blinker, BLINKER_STACK_SIZE);

        Serial.printf("[System] Uptime: %lu seconds\n", millis() / 1000);
    }

    // 短暂延时，避免占用过多CPU
    vTaskDelay(pdMS_TO_TICKS(100));
}