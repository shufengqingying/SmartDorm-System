#include "outdoor_sensor.h" // 户外传感器主控头文件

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

// 传感器控制任务 - 负责传感器数据采集和外设控制
#define TASK_NAME_SENSOR_CONTROL "Sensor_Control_Task"
#define SENSOR_CONTROL_STACK_SIZE TASK_STACK_SIZE_MEDIUM
#define SENSOR_CONTROL_TASK_PRIORITY TASK_PRIORITY_MEDIUM
#define SENSOR_CONTROL_TASK_CORE TASK_NO_AFFINITY // 运行在空闲核心
TaskHandle_t task_sensor_control = NULL;

// 传感器控制任务处理函数
void outdoor_sensor_handler(void *parameter)
{
    peripheral_setup(); // 初始化外设
    while (1)
    {
        peripheral_update();           // 更新外设状态（传感器读取、控制逻辑等）
        vTaskDelay(pdMS_TO_TICKS(10)); // 10ms更新周期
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

// 初始化户外传感器任务系统
void outdoor_sensor_setup()
{
    BaseType_t ret;

    // 创建网络通信任务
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

    // 创建传感器控制任务
    ret = xTaskCreatePinnedToCore(
        outdoor_sensor_handler,
        TASK_NAME_SENSOR_CONTROL,
        SENSOR_CONTROL_STACK_SIZE,
        NULL,
        SENSOR_CONTROL_TASK_PRIORITY,
        &task_sensor_control,
        SENSOR_CONTROL_TASK_CORE);
    if (ret != pdPASS)
    {
        Serial.println("ERROR: Failed to create sensor control task!");
    }

    Serial.println("Outdoor sensor tasks created successfully");
    Serial.println("- Network_Comm_Task: WiFi, UDP, heartbeat management");
    Serial.println("- Sensor_Control_Task: Sensor data acquisition, peripheral control");
}

// 户外传感器主循环
void outdoor_sensor_update()
{
    // 可以在这里添加周期性的栈信息打印或系统状态监控
    // static uint32_t last_stack_info_time = 0;
    // if ((uint32_t)(millis() - last_stack_info_time) >= 30000) // 每30秒打印一次任务状态
    // {
    //     last_stack_info_time = millis();
    //
    //     // 打印各任务栈信息
    //     printTaskStackInfo(TASK_NAME_NETWORK, task_network, NETWORK_STACK_SIZE);
    //     printTaskStackInfo(TASK_NAME_SENSOR_CONTROL, task_sensor_control, SENSOR_CONTROL_STACK_SIZE);
    //
    //     Serial.printf("[System] Uptime: %lu seconds\n", millis() / 1000);
    // }

    // 短暂延时，避免占用过多CPU
    vTaskDelay(pdMS_TO_TICKS(100));
}