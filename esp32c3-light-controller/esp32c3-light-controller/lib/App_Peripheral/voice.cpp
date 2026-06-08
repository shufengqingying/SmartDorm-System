#include "peripheral.h"
#include "peripheral_api.h"

/**
 * @brief 语音助手相关设置数据结构
 */
typedef struct
{
    bool enable_power_on_announcement; // 是否启用上电播报
    uint8_t volume_level;              // 音量等级
} voice_assistant_data_t;
voice_assistant_data_t g_voice_assistant_data = {
    .enable_power_on_announcement = true, // 默认启用上电播报
    .volume_level = 5                     // 默认音量为5
};

// extern voice_assistant_data_t g_voice_assistant_data;

/**
 * @brief 定时器数据结构体定义
 *
 * @note 用于存储定时器的配置和运行状态信息，包括基础时间、额外时间和激活状态。
 */
struct TimerData
{
    uint16_t base_minutes;     // 基础设置时间
    uint16_t extra_minutes;    // 额外增加时间
    uint8_t timer_active;      // 定时器是否激活
    uint32_t timer_start_time; // 定时器启动时间（毫秒）
};
TimerData timer_data = {
    .base_minutes = 0,
    .extra_minutes = 0,
    .timer_active = 0,
    .timer_start_time = 0 //
};

// 语音助手可操作的指令
#if 1
// 打开、关闭舵机            "R":{"21":"1"}
// 返回温度                  "R":{"21":"2"}
// 返回湿度                  "R":{"21":"3"}
// 返回光照度                "R":{"21":"4"}
// 返回时间                  "R":{"21":"5"}
// 返回IP地址                "R":{"21":"6"}
// 触发上电播报              "R":{"21":"7"}
// 定时时间提醒               "R":{"21":"8"}
// 定时时间查询               "R":{"21":"9"}
// 翻转舵机开关状态的角度映射  "R":{"21":"10"}
// 重启ESP32                 "R":{"21":"11"}
// 增大音量                  "R":{"21":"12"}
// 减小音量                  "R":{"21":"13"}

// 定时时间设置分             "R":{"22":"10"}
// 定时时间增加分             "R":{"23":"10"}
// 打开关闭上电播报           "R":{"24":"0"}
// 设置音量                  "R":{"25":"5"}//1-7
// 设置点灯科技开关           "R":{"26":"0"}//0 1
#endif

/**
 * 处理温度查询指令
 * 读取SHT40温度传感器数据并发送到语音模块
 */
void handleGetTemperature(uint8_t subCmd)
{
    (void)subCmd; // 消除未使用参数警告

    // 实时读取温度数据
    float temperature;
    sensor_status_t status = sht40_get_temperature(&temperature);
    if (status == SENSOR_OK)
    {
        Serial.printf("温度: %.1f°C\n", temperature);
    }

    // 发送到语音模块
    Serial1.print("A");

    // 将浮点数转换为整数发送（例如：25.6°C 发送 25）
    uint8_t temp_int = (uint8_t)temperature;
    Serial1.write(temp_int);
}

/**
 * 处理湿度查询指令
 * 读取SHT40湿度传感器数据并发送到语音模块
 * @param subCmd 子指令枚举值 (VOICE_SUB_GET_HUMIDITY)
 */
void handleGetHumidity(uint8_t subCmd)
{
    (void)subCmd; // 消除未使用参数警告

    // 实时读取湿度数据
    float humidity;
    sensor_status_t status = sht40_get_humidity(&humidity);
    if (status == SENSOR_OK)
    {
        Serial.printf("湿度: %.1f%%\n", humidity);
    }

    // 发送到语音模块
    Serial1.print("B");

    // 将浮点数转换为整数发送
    uint8_t humidity_int = (uint8_t)humidity;
    Serial1.write(humidity_int);

    // 可选：如果需要发送小数部分
    // uint8_t humidity_decimal = (uint8_t)((humidity - humidity_int) * 10);
    // Serial1.write(humidity_decimal);
}

/**
 * 处理光照度查询指令
 * 读取BH1750光照传感器数据并发送到语音模块
 * @param subCmd 子指令枚举值 (VOICE_SUB_GET_LIGHT)
 */
void handleGetLightLevel(uint8_t subCmd)
{
    (void)subCmd; // 消除未使用参数警告

    // 实时读取光照数据
    float light_level;
    sensor_status_t status = bh1750_get_light_level(&light_level);
    if (status == SENSOR_OK)
    {
        Serial.printf("光照强度: %.0f lux\n", light_level);
    }

    // 发送到语音模块
    Serial1.print("C");

    // 光照度限制在0-255范围内
    uint8_t light_value;
    if (light_level > 255.0)
    {
        light_value = 255;
    }
    else if (light_level < 0.0)
    {
        light_value = 0;
    }
    else
    {
        light_value = (uint8_t)light_level;
    }

    Serial1.write(light_value);
}

/**
 * 处理时间查询指令
 * 获取当前时间并发送到语音模块（月、日、时、分、星期）
 * @param subCmd 子指令枚举值 (VOICE_SUB_GET_TIME)
 */
void handleGetTime(uint8_t subCmd)
{
    (void)subCmd; // 消除未使用参数警告

    // TODO: 替换为实际的NTP时间获取代码
    ntptime.month = 12;
    ntptime.day = 23;
    ntptime.hour = 23;
    ntptime.minute = 33;
    ntptime.weekday = 7;

    Serial.print("返回时间: ");
    Serial.print(ntptime.month);
    Serial.print("月");
    Serial.print(ntptime.day);
    Serial.print("日 ");
    Serial.print(ntptime.hour);
    Serial.print(":");
    Serial.print(ntptime.minute);
    Serial.print("星期 ");
    Serial.println(ntptime.weekday);

    Serial1.print("D"); // 月 日 时 分 星期
    Serial1.write((uint8_t)ntptime.month);
    Serial1.write((uint8_t)ntptime.day);
    Serial1.write((uint8_t)ntptime.hour);
    Serial1.write((uint8_t)ntptime.minute);
    Serial1.write((uint8_t)ntptime.weekday);
}

/**
 * 处理IP地址查询指令
 * 获取ESP32的IP地址并发送到语音模块
 * @param subCmd 子指令枚举值 (VOICE_SUB_GET_IP)
 */
void handleGetIpAddress(uint8_t subCmd)
{
    (void)subCmd; // 消除未使用参数警告

    // TODO: 取消注释以启用IP地址上报功能
    // Serial.print("返回IP地址: ");
    // Serial.println(WiFi.localIP());
    //
    // Serial1.print("E");
    // Serial1.write(WiFi.localIP()[0]);
    // Serial1.write(WiFi.localIP()[1]);
    // Serial1.write(WiFi.localIP()[2]);
    // Serial1.write(WiFi.localIP()[3]);
}

/**
 * 处理定时时间查询指令
 * 获取当前定时器的剩余时间并发送到语音模块
 * @param subCmd 子指令枚举值 (VOICE_SUB_QUERY_TIMER)
 */
void handleQueryTimer(uint8_t subCmd)
{
    (void)subCmd; // 消除未使用参数警告

    Serial.println("查询定时时间");
    uint16_t total_minutes = timer_data.base_minutes + timer_data.extra_minutes;
    uint8_t hour = total_minutes / 60;   // 小时部分
    uint8_t minute = total_minutes % 60; // 分钟部分

    Serial.print("总时间(分钟): ");
    Serial.println(total_minutes);
    Serial.print("小时: ");
    Serial.print(hour);
    Serial.print(" 分钟: ");
    Serial.println(minute);

    Serial1.print('H');
    Serial1.write(minute); // 先发送分钟
    Serial1.write(hour);   // 再发送小时
}

/**
 * 处理舵机方向翻转指令
 * 翻转舵机控制的开关角度映射关系并保存到Flash
 * @param subCmd 子指令枚举值 (VOICE_SUB_INVERT_SERVO)
 */
void handleInvertServoDirection(uint8_t subCmd)
{
    (void)subCmd; // 消除未使用参数警告

    // 直接翻转舵机控制方向
    g_servo_status.invert_direction = !g_servo_status.invert_direction;

    // 修改Flash储存的设置
    // sf_table.write(STORAGE_SERVO_INVERT_DIRECTION, g_servo_status.invert_direction);
    // xEventGroupSetBits(system_event_group, EVENT_SAVE_IMMEDIATE);// 发送立即保存事件（短延时）

    Serial.print("舵机方向已翻转: ");
    Serial.println(g_servo_status.invert_direction ? "反转" : "正常");
}

/**
 * 处理音量增大指令
 * 增加语音助手音量等级（最大7级）并同步到语音模块
 * @param subCmd 子指令枚举值 (VOICE_SUB_VOLUME_UP)
 */
void handleVolumeUp(uint8_t subCmd)
{
    (void)subCmd; // 消除未使用参数警告

    if (g_voice_assistant_data.volume_level < 7)
    {
        g_voice_assistant_data.volume_level++;
        Serial.printf("音量增大: 当前音量等级 %d/7\n", g_voice_assistant_data.volume_level);

        // 修改Flash储存的设置
        // sf_table.write(STORAGE_VOICE_VOLUME_LEVEL, g_voice_assistant_data.volume_level);
        // xEventGroupSetBits(system_event_group, EVENT_SAVE_IMMEDIATE);// 发送立即保存事件（短延时）

        // 等待语音助手播报"正在设置"
        vTaskDelay(pdMS_TO_TICKS(500));
        // 发送音量设置指令给语音模块: 'I' + 音量值(1-7)
        Serial1.write('I');                                 // 控制指令 'I' (ASCII 73)
        Serial1.write(g_voice_assistant_data.volume_level); // 音量值
    }
    else
    {
        // 等待语音助手播报"正在设置"
        vTaskDelay(pdMS_TO_TICKS(500));
        // 暂时没有添加最大最小音量的单独播报语音，暂时用重复设置来替代
        Serial1.write('I');                                 // 控制指令 'I' (ASCII 73)
        Serial1.write(g_voice_assistant_data.volume_level); // 音量值

        Serial.println("音量已最大 (7/7)");
    }
}

/**
 * 处理音量减小指令
 * 减小语音助手音量等级（最小1级）并同步到语音模块
 * @param subCmd 子指令枚举值 (VOICE_SUB_VOLUME_DOWN)
 */
void handleVolumeDown(uint8_t subCmd)
{
    (void)subCmd; // 消除未使用参数警告

    if (g_voice_assistant_data.volume_level > 1)
    {
        g_voice_assistant_data.volume_level--;
        Serial.printf("音量减小: 当前音量等级 %d/7\n", g_voice_assistant_data.volume_level);

        // 修改Flash储存的设置
        // sf_table.write(STORAGE_VOICE_VOLUME_LEVEL, g_voice_assistant_data.volume_level);
        // xEventGroupSetBits(system_event_group, EVENT_SAVE_IMMEDIATE);// 发送立即保存事件（短延时）

        // 等待语音助手播报"正在设置"
        vTaskDelay(pdMS_TO_TICKS(500));
        // 发送音量设置指令给语音模块: 'I' + 音量值(1-7)
        Serial1.write('I');                                 // 控制指令 'I' (ASCII 73)
        Serial1.write(g_voice_assistant_data.volume_level); // 音量值
    }
    else
    {
        // 等待语音助手播报"正在设置"
        vTaskDelay(pdMS_TO_TICKS(500));
        // 暂时没有添加最大最小音量的单独播报语音，暂时用重复设置来替代
        Serial1.write('I');                                 // 控制指令 'I' (ASCII 73)
        Serial1.write(g_voice_assistant_data.volume_level); // 音量值

        Serial.println("音量已最小 (1/7)");
    }
}

/**
 * 处理定时时间设置指令
 * 设置定时器的基础时间（分钟），值为0时清除定时器
 * @param subCmd 子指令值（分钟数，0-255）
 */
void handleSetTimerBase(uint8_t subCmd)
{
    uint8_t value = subCmd;

    if (value > 0 && value < 256)
    {
        timer_data.base_minutes = value;
        timer_data.extra_minutes = 0; // 重置额外时间
        timer_data.timer_active = 1;
        timer_data.timer_start_time = millis(); // 记录启动时间

        Serial.print("设置基础定时时间: ");
        Serial.print(value);
        Serial.println(" 分钟");
    }
    else if (value == 0)
    {
        // 清除定时
        timer_data.base_minutes = 0;
        timer_data.extra_minutes = 0;
        timer_data.timer_active = 0;
        Serial.println("清除定时时间");
    }
}

/**
 * 处理定时时间增加指令
 * 在现有定时器基础上增加额外分钟数（仅在定时器激活时允许）
 * @param subCmd 子指令值（增加的分钟数，1-255）
 */
void handleAddTimerExtra(uint8_t subCmd)
{
    uint8_t value = subCmd;

    // 只在定时器激活时允许调整
    if (timer_data.timer_active)
    {
        if (value > 0 && value < 256)
        {
            timer_data.extra_minutes += value;

            Serial.print("增加定时时间: ");
            Serial.print(value);
            Serial.print(" 分钟, 当前总时间: ");
            Serial.println(timer_data.base_minutes + timer_data.extra_minutes);
        }
    }
    else
    {
        Serial.println("定时器未激活，无法增加时间");
    }
}

/**
 * 处理直接设置音量指令
 * 将语音助手音量设置为指定值（1-7范围）并同步到语音模块
 * @param subCmd 子指令值（音量等级，1-7）
 */
void handleSetVolumeDirect(uint8_t subCmd)
{
    uint8_t value = subCmd;

    if (value >= 1 && value <= 7)
    {
        // 设置音量
        g_voice_assistant_data.volume_level = value;

        // 等待语音助手播报"正在设置"
        vTaskDelay(pdMS_TO_TICKS(500));

        // 修改Flash储存的设置
        // sf_table.write(STORAGE_VOICE_VOLUME_LEVEL, g_voice_assistant_data.volume_level);
        // xEventGroupSetBits(system_event_group, EVENT_SAVE_IMMEDIATE);// 发送立即保存事件（短延时）

        // 发送音量设置指令给语音模块: 'I' + 音量值(1-7)
        Serial1.write('I');   // 控制指令 'I' (ASCII 73)
        Serial1.write(value); // 音量值

        Serial.printf("设置音量: %d/7\n", value);
    }
    else
    {
        Serial.printf("音量值超出范围 (1-7): %d\n", value);
    }
}
void handleVoiceCommand(VoiceAssistantCmd commandId, String commandSign)
{
    if (commandSign == "R")
    {
        // 将字符串值转换为整数
        uint8_t value = sf_parse.ReadInt(commandId);

        // 语音助手 21开始,R代表语音指令
        if (commandId == VOICE_CMD_MAIN)
        {
            // 使用子指令枚举的哨兵值验证
            if (value >= VOICE_SUB_MIN && value <= VOICE_SUB_MAX)
            {
                // 打开舵机"R":{"21":"1"}
                if (value == VOICE_SUB_SERVO_ON)
                {
                    Serial.println("[舵机控制] 接收到开灯指令");
                    servo_control_light(LIGHT_CMD_TURN_ON);
                    Serial.println("[舵机控制] 开灯操作完成");
                }
                // 关闭舵机"R":{"21":"0"}
                else if (value == VOICE_SUB_SERVO_OFF)
                {
                    Serial.println("[舵机控制] 接收到关灯指令");
                    servo_control_light(LIGHT_CMD_TURN_OFF);
                    Serial.println("[舵机控制] 关灯操作完成");
                }
                // 返回温度 "R":{"21":"2"}
                else if (value == VOICE_SUB_GET_TEMP)
                {
                    handleGetTemperature(value);
                }
                // 返回湿度 "R":{"21":"3"}
                else if (value == VOICE_SUB_GET_HUMIDITY)
                {
                    handleGetHumidity(value);
                }
                // 返回光照度 "R":{"21":"4"}
                else if (value == VOICE_SUB_GET_LIGHT)
                {
                    // 实时读取光照数据
                    handleGetLightLevel(value);
                }
                // 返回时间 "R":{"21":"5"}
                else if (value == VOICE_SUB_GET_TIME)
                {
                    handleGetTime(value);
                }
                // 返回IP地址 "R":{"21":"6"}
                else if (value == VOICE_SUB_GET_IP)
                {
                    handleGetIpAddress(value);
                }
                // 触发上电播报 "R":{"21":"7"}
                else if (value == VOICE_SUB_BOOT_ANNOUNCE)
                {
                    Serial.println("上电播报");
                    // Serial1.print("FF");
                }
                // 定时时间提醒 "R":{"21":"8"}
                else if (value == VOICE_SUB_TIMER_ALERT)
                {
                    Serial.println("定时时间提醒");
                    Serial1.print("GG");
                }
                // 定时时间查询 "R":{"21":"9"}
                else if (value == VOICE_SUB_QUERY_TIMER)
                {
                    handleQueryTimer(value);
                }
                // 翻转舵机控制的开关角度映射关系 "R":{"21":"10"}
                else if (value == VOICE_SUB_INVERT_SERVO)
                {
                    handleInvertServoDirection(value);
                }
                // 重启ESP32 "R":{"21":"11"}
                else if (value == VOICE_SUB_REBOOT)
                {
                    Serial.println("收到重启指令,正在重启ESP32...");
                    // 重启ESP32
                    ESP.restart();
                }
                // 增大音量 "R":{"21":"12"}
                else if (value == VOICE_SUB_VOLUME_UP)
                {
                    handleVolumeUp(value);
                }
                // 减小音量 "R":{"21":"13"}
                else if (value == VOICE_SUB_VOLUME_DOWN)
                {
                    handleVolumeDown(value);
                }
            }
            else
            {
                Serial.printf("[Error] Voice sub-command value %d out of range [%d, %d].\n", value, VOICE_SUB_MIN, VOICE_SUB_MAX);
            }
        }
        // 设置定时任务提醒 "R":{"22":"10"}//10时间单位分钟
        else if (commandId == VOICE_SET_TIMER_BASE)
        {
            handleSetTimerBase(value);
        }
        // 增加定时时间 "R":{"23":"10"}
        else if (commandId == VOICE_ADD_TIMER_EXTRA)
        {
            handleAddTimerExtra(value);
        }
        // 打开关闭上电播报 "R":{"24":"0"}
        else if (commandId == VOICE_SET_BOOT_ANNOUNCE)
        {
            if (value == 1 || value == 0)
            {
                g_voice_assistant_data.enable_power_on_announcement = value;
                // 修改Flash储存的设置
                // sf_table.write(STORAGE_VOICE_POWER_ON_ANNOUNCEMENT, g_voice_assistant_data.enable_power_on_announcement);

                // xEventGroupSetBits(system_event_group, EVENT_SAVE_IMMEDIATE);// 发送立即保存事件（短延时）

                Serial.print("设置上电播报: ");
                Serial.println(value == 1 ? "打开" : "关闭");
            }
        }
        // 设置音量 "R":{"25":"1-7"}
        else if (commandId == VOICE_SET_VOLUME_DIRECT)
        {
            handleSetVolumeDirect(value);
        }
        // 设置点灯科技开关 "R":{"26":"0"}// 0 1
        else if (commandId == VOICE_SET_BLINKER_ENABLE)
        {
            if (value == 0 || value == 1)
            {
                // 设置点灯科技开关状态
                bool enable = (value == 1);

                // 修改Flash储存的设置
                // sf_table.write(STORAGE_BLINKER_ENABLE, enable);
                // xEventGroupSetBits(system_event_group, EVENT_SAVE_IMMEDIATE);// 发送立即保存事件（短延时）
                Serial.printf("设置点灯科技开关: %s 正在重启\n", enable ? "开启" : "关闭");

                delay(100);
                // 重启
                ESP.restart();
            }
            else
            {
                Serial.printf("点灯科技开关值无效 (只能是0或1): %d\n", value);
            }
        }
    }
}

void timer_handler()
{
    // static uint16_t time_miniture = 0;

    if (timer_data.timer_active)
    {
        // // 输出定时器开启时间
        // time_miniture += 1;
        // Serial.print("倒计时定时器已经计时: ");
        // Serial.print(time_miniture);
        // Serial.print(" 秒 ");

        // Serial.print(" 倒计时剩余: ");
        // Serial.print(timer_data.base_minutes + timer_data.extra_minutes);
        // Serial.println(" 分钟");

        // 每分钟检查一次
        if ((uint32_t)(millis() - timer_data.timer_start_time) >= 60000)
        {
            timer_data.timer_start_time = millis();
            // 如果额外时间大于0
            if (timer_data.extra_minutes > 0)
            {
                timer_data.extra_minutes--; // 减少额外时间
            }

            // 如果额外时间归零则减少基础时间
            if (timer_data.extra_minutes == 0)
            {
                if (timer_data.base_minutes > 0)
                {
                    timer_data.base_minutes--; // 减少基础时间
                }
            }

            // 如果基础时间也归零
            if (timer_data.extra_minutes == 0)
            {
                timer_data.timer_active = 0;
                Serial1.print("GG"); // 发送提醒
                Serial.println("定时时间到");
            }
        }
    }
    // else
    // {
    //   // 重置计时
    //   time_miniture = 0;
    // }
}

/**
 * @brief 恢复语音模块的断电前设置数据
 * @note 从sf_table中读取存储的设置数据，并进行有效性检查
 */
void voice_assistant_restore_settings()
{
    Serial.println("[语音助手] 正在恢复断电前设置数据...");

    // 读取是否执行上电播报设置（位置1）
    int power_on_announcement = sf_table.readInt(1);
    if (power_on_announcement == 1)
    {
        g_voice_assistant_data.enable_power_on_announcement = true;
        Serial.println("[语音助手] 设置: 上电播报已启用");
    }
    else if (power_on_announcement == 0)
    {
        g_voice_assistant_data.enable_power_on_announcement = false;
        Serial.println("[语音助手] 设置: 上电播报已禁用");
    }
    else
    {
        // 无效值，使用默认设置
        g_voice_assistant_data.enable_power_on_announcement = true; // 默认启用

        // 修改Flash储存的设置
        // sf_table.write(STORAGE_VOICE_POWER_ON_ANNOUNCEMENT, g_voice_assistant_data.enable_power_on_announcement);
        // xEventGroupSetBits(system_event_group, EVENT_SAVE_IMMEDIATE);// 发送立即保存事件（短延时）

        Serial.printf("[语音助手] 警告: 无效的上电播报设置值 %d，使用默认值(启用)\n", power_on_announcement);
    }

    // 读取语音助手音量设置（位置2）
    int volume_level = sf_table.readInt(2);
    if (volume_level >= 1 && volume_level <= 7)
    {
        g_voice_assistant_data.volume_level = volume_level;
        Serial.printf("[语音助手] 设置: 音量已设置为 %d/7\n", volume_level);
    }
    else
    {
        // 无效值，使用默认音量5
        g_voice_assistant_data.volume_level = 5; // 默认音量

        // 修改Flash储存的设置
        // sf_table.write(STORAGE_VOICE_VOLUME_LEVEL, g_voice_assistant_data.volume_level);
        // xEventGroupSetBits(system_event_group, EVENT_SAVE_IMMEDIATE);// 发送立即保存事件（短延时）

        Serial.printf("[语音助手] 警告: 无效的音量设置值 %d，使用默认值5\n", volume_level);
    }

    Serial.println("[语音助手] 断电前设置数据恢复完成");
}

// 语音助手初始化
void voice_assistant_init()
{
    Serial.println("[语音助手] 开始初始化...");

    // 通过串口通知开始初始化
    Serial1.print(">>VOICE_INIT_START<<"); // 发送初始化开始标志
    delay(10);                             // 短暂延迟确保发送完成

    // 恢复断电前的设置数据
    voice_assistant_restore_settings();

    // 初始化串口连接语音模块
    Serial1.begin(9600, SERIAL_8N1, 1, 0);
    Serial.println("[语音助手] 串口初始化完成");

    // 延迟确保语音模块就绪
    vTaskDelay(pdMS_TO_TICKS(100));

    // 执行上电播报（使用默认音量5）
    if (g_voice_assistant_data.enable_power_on_announcement)
    {
        // 等待800ms确保模块准备好接收指令
        vTaskDelay(pdMS_TO_TICKS(800));
        Serial.println("[语音助手] 执行上电播报...");
        // Serial1.print("FF"); // 上电播报指令

        // 延迟1500ms等待播报完成
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
    else
    {
        Serial.println("[语音助手] 上电播报已禁用");
    }

    vTaskDelay(pdMS_TO_TICKS(6000));

    // 设置用户配置的音量（只有当音量不是5时才设置）
    if (g_voice_assistant_data.volume_level != 5 && g_voice_assistant_data.volume_level >= 1 && g_voice_assistant_data.volume_level <= 7)
    {
        Serial.printf("[语音助手] 设置音量: %d/7\n", g_voice_assistant_data.volume_level);
        Serial1.write('I');                                 // 音量控制指令 'I'
        Serial1.write(g_voice_assistant_data.volume_level); // 音量值

        // 延迟确保音量设置完成
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    else
    {
        Serial.println("[语音助手] 音量为默认值5，跳过设置");
    }

    Serial.println("[语音助手] 初始化完成");
}
