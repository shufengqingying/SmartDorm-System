#include "network.h"     // 网络模块聚合头文件
#include "network_api.h" // 网络模块内部 API 头文件

#include <PubSubClient.h> // MQTT协议库
#include <Arduino_JSON.h> // JSON数据处理库

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

// 日志标签
#define LOG_TAG "OneNet"

// 定时发送间隔（毫秒）
#define ONENET_PUBLISH_INTERVAL_MS 30000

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

// MQTT相关定义
#define MQTT_SERVER "mqtts.heclouds.com"
#define MQTT_PORT 1883
#define MQTT_USERNAME "m65ORYazLr"
#define MQTT_PASSWORD "version=2018-10-31&res=products%2Fm65ORYazLr&et=1792495282&method=md5&sign=1dTqLuVahHwpldchkIStXA%3D%3D"
#define CLIENT_ID "ESP32S3_Box"

// 主题定义
// OneNet 物联网平台 MQTT 主题定义
// 产品ID: m65ORYazLr
// 设备名: ESP32S3_Box

// 订阅主题：接收云端返回的属性上报响应
// 当设备向 PUBLISH_TOPIC 上报数据后，云端会通过此主题返回处理结果（成功/失败）
#define SUBSCRIBE_TOPIC "$sys/m65ORYazLr/ESP32S3_Box/thing/property/post/reply"

// 订阅主题：接收云端下发的灯光控制指令
// APP或云端通过此主题发送开关灯指令，设备收到后执行相应操作
#define CONTROL_LIGHT_TOPIC "$sys/m65ORYazLr/ESP32S3_Box/thing/service/control_light/invoke"

// 订阅主题：接收云端下发的电源盒控制指令
// APP或云端通过此主题发送电源盒开关、通道控制等指令，设备收到后执行相应操作
#define CONTROL_POWER_BOX_TOPIC "$sys/m65ORYazLr/ESP32S3_Box/thing/service/control_power_box/invoke"

// 发布主题：设备向云端上报属性数据
// 设备通过此主题将传感器数据（温度、湿度、光照、电量等）发送到OneNet平台
#define PUBLISH_TOPIC "$sys/m65ORYazLr/ESP32S3_Box/thing/property/post"

// 订阅主题：通配符匹配所有 thing 下的子主题
// 用于调试或接收所有云端下发的消息
#define THING_WILDCARD_TOPIC "$sys/m65ORYazLr/ESP32S3_Box/thing/#"

// 全局变量
WiFiClient espClient;
PubSubClient client(espClient);

// 全局传感器数据实例
// 全局传感器数据实例
SensorData_t deviceState = {
    .indoor_light = 300.3,
    .indoor_temp = 25.5,
    .indoor_humi = 58.2,
    .outdoor_light = 40.1,
    .outdoor_temp = 22.0,
    .outdoor_humi = 55.5,
    .outdoor_battery = 3800.0,
    .outdoor_power_path = 1,
    .host_battery = 4100.0,
    .light = false //
};

// 状态标志
bool mqttInitialized = false;
bool mqttConnected = false;
uint32_t startupTime = 0;

// 全局变量：当前发送的传感器索引
static uint8_t currentSensorIndex = 0;

/**
 * @brief 上报设备状态到 OneNet 云端
 *
 * 每次只发送一个传感器数据，轮流发送所有字段（10秒一个）
 * 顺序：indoor_temp → indoor_humi → indoor_light → outdoor_temp → outdoor_humi →
 *       outdoor_light → outdoor_battery → outdoor_power_path → host_battery → light → 循环
 */
void publishDeviceState()
{
    if (!client.connected())
    {
        LOG_WARN("MQTT未连接，无法发布");
        return;
    }

    char jsonStr[256];

    // 根据当前索引选择要发送的传感器
    switch (currentSensorIndex)
    {
    case 0: // 室内温度
        snprintf(jsonStr, sizeof(jsonStr),
                 "{\"id\":\"1233\",\"version\":\"1.0\",\"params\":{\"indoor_temp\":{\"value\":%.1f}}}",
                 deviceState.indoor_temp);
        LOG_INFO("发送室内温度: %.1f°C", deviceState.indoor_temp);
        break;

    case 1: // 室内湿度
        snprintf(jsonStr, sizeof(jsonStr),
                 "{\"id\":\"1233\",\"version\":\"1.0\",\"params\":{\"indoor_humi\":{\"value\":%.1f}}}",
                 deviceState.indoor_humi);
        LOG_INFO("发送室内湿度: %.1f%%", deviceState.indoor_humi);
        break;

    case 2: // 室内光照
        snprintf(jsonStr, sizeof(jsonStr),
                 "{\"id\":\"1233\",\"version\":\"1.0\",\"params\":{\"indoor_light\":{\"value\":%.1f}}}",
                 deviceState.indoor_light);
        LOG_INFO("发送室内光照: %.1f lux", deviceState.indoor_light);
        break;

    case 3: // 室外温度
        snprintf(jsonStr, sizeof(jsonStr),
                 "{\"id\":\"1233\",\"version\":\"1.0\",\"params\":{\"outdoor_temp\":{\"value\":%.1f}}}",
                 deviceState.outdoor_temp);
        LOG_INFO("发送室外温度: %.1f°C", deviceState.outdoor_temp);
        break;

    case 4: // 室外湿度
        snprintf(jsonStr, sizeof(jsonStr),
                 "{\"id\":\"1233\",\"version\":\"1.0\",\"params\":{\"outdoor_humi\":{\"value\":%.1f}}}",
                 deviceState.outdoor_humi);
        LOG_INFO("发送室外湿度: %.1f%%", deviceState.outdoor_humi);
        break;

    case 5: // 室外光照
        snprintf(jsonStr, sizeof(jsonStr),
                 "{\"id\":\"1233\",\"version\":\"1.0\",\"params\":{\"outdoor_light\":{\"value\":%.1f}}}",
                 deviceState.outdoor_light);
        LOG_INFO("发送室外光照: %.1f lux", deviceState.outdoor_light);
        break;

    case 6: // 户外电池电量
        snprintf(jsonStr, sizeof(jsonStr),
                 "{\"id\":\"1233\",\"version\":\"1.0\",\"params\":{\"outdoor_battery\":{\"value\":%.1f}}}",
                 deviceState.outdoor_battery);
        LOG_INFO("发送户外电池电量: %.1f mV", deviceState.outdoor_battery);
        break;

    case 7: // 户外供电路径
        snprintf(jsonStr, sizeof(jsonStr),
                 "{\"id\":\"1233\",\"version\":\"1.0\",\"params\":{\"outdoor_power_path\":{\"value\":%d}}}",
                 deviceState.outdoor_power_path);
        LOG_INFO("发送户外供电路径: %d (0=电池,1=太阳能,2=USB)", deviceState.outdoor_power_path);
        break;

    case 8: // 主机电池电量
        snprintf(jsonStr, sizeof(jsonStr),
                 "{\"id\":\"1233\",\"version\":\"1.0\",\"params\":{\"host_battery\":{\"value\":%.1f}}}",
                 deviceState.host_battery);
        LOG_INFO("发送主机电池电量: %.1f mV", deviceState.host_battery);
        break;

    case 9: // 灯光状态
        snprintf(jsonStr, sizeof(jsonStr),
                 "{\"id\":\"1233\",\"version\":\"1.0\",\"params\":{\"light\":{\"value\":%s}}}",
                 deviceState.light ? "true" : "false");
        LOG_INFO("发送灯光状态: %s", deviceState.light ? "开" : "关");
        break;

    default:
        currentSensorIndex = 0;
        return;
    }

    // 发布消息
    LOG_DEBUG("发布内容: %s", jsonStr);
    client.publish(PUBLISH_TOPIC, jsonStr);

    // 移动到下一个传感器（10秒后发送下一个）
    currentSensorIndex = (currentSensorIndex + 1) % 10;
}

/**
 * @brief 处理灯光控制指令
 * @param doc 解析后的JSON对象
 */
void handleLightControl(JSONVar doc)
{
    if (JSON.typeof(doc["params"]) == "object" && JSON.typeof(doc["params"]["light"]) == "boolean")
    {
        bool newLightState = (bool)doc["params"]["light"];

        if (newLightState)
        {
            LOG_INFO("云端指令: 开灯");
            control_light_box(true);
        }
        else
        {
            LOG_INFO("云端指令: 关灯");
            control_light_box(false);
        }

        // 立即发送更新后的状态到云端
        publishDeviceState();
    }
}

/**
 * @brief 处理电源盒控制指令
 * @param doc 解析后的JSON对象
 */
void handlePowerBoxControl(JSONVar doc)
{
    // 检查 params 对象是否存在
    if (JSON.typeof(doc["params"]) != "object")
    {
        LOG_WARN("电源盒控制指令缺少 params 字段");
        return;
    }

    JSONVar params = doc["params"];

    // 检查是否有 power 字段（开关控制）
    if (JSON.typeof(params["power"]) == "boolean")
    {
        bool powerState = (bool)params["power"];

        if (powerState)
        {
            LOG_INFO("云端指令: 打开电源盒");
            // 调用电源盒打开函数
            control_quad_power(true);
        }
        else
        {
            LOG_INFO("云端指令: 关闭电源盒");
            // 调用电源盒关闭函数
            control_quad_power(false);
        }

        // 可选：发送电源盒状态上报
        // publishPowerBoxState();
    }

    // 检查是否有 channel 字段（指定哪个通道）
    if (JSON.typeof(params["channel"]) == "number")
    {
        int channel = (int)params["channel"];
        LOG_INFO("云端指令: 控制通道 %d", channel);
        // 调用控制指定通道的函数
        // control_quad_power_channel(channel, ...);
    }

    // 检查是否有 all_channels 字段（控制所有通道）
    if (JSON.typeof(params["all_channels"]) == "boolean")
    {
        bool allOn = (bool)params["all_channels"];
        LOG_INFO("云端指令: %s 所有通道", allOn ? "打开" : "关闭");
        // control_quad_power_all_channels(allOn);
    }
}

/**
 * @brief 处理所有云端下发的控制指令
 * @param payload 接收到的MQTT消息载荷（JSON格式）
 * @param length 载荷长度
 * @param topic 接收消息的主题
 */
void handleControlCommand(byte *payload, unsigned int length, const char *topic)
{
    // 将payload转换为字符串
    String message;
    for (unsigned int i = 0; i < length; i++)
    {
        message += (char)payload[i];
    }
    LOG_INFO("收到控制指令: %s", message.c_str());
    LOG_INFO("主题: %s", topic);

    // 解析JSON
    JSONVar doc = JSON.parse(message);

    // 检查解析是否成功
    if (JSON.typeof(doc) == "undefined")
    {
        LOG_ERROR("JSON解析失败!");
        return;
    }

    // 根据主题分发到不同的处理函数
    if (strcmp(topic, CONTROL_LIGHT_TOPIC) == 0)
    {
        handleLightControl(doc);
    }
    else if (strcmp(topic, CONTROL_POWER_BOX_TOPIC) == 0)
    {
        handlePowerBoxControl(doc);
    }
    else
    {
        LOG_WARN("未知的控制主题: %s", topic);
    }
}

void mqttCallback(char *topic, byte *payload, unsigned int length)
{
    // 转换为字符串
    String message;
    for (unsigned int i = 0; i < length; i++)
    {
        message += (char)payload[i];
    }

    // ========== 通用打印：打印所有收到的消息（不解析）==========
    LOG_INFO("收到MQTT消息 [主题: %s]", topic);
    LOG_INFO("消息内容: %s", message.c_str());
    LOG_INFO("消息长度: %d 字节", length);
    // ========================================================

    // 根据主题处理不同消息
    String topicStr = String(topic);

    if (topicStr == CONTROL_LIGHT_TOPIC || topicStr == CONTROL_POWER_BOX_TOPIC)
    {
        // 处理控制指令
        handleControlCommand(payload, length, topic);
    }
    else if (topicStr == SUBSCRIBE_TOPIC)
    {
        // 处理属性上报回复
        // handlePropertyReply(payload, length);
    }
}

void mqttReconnect()
{
    int retryCount = 0;
    while (!client.connected() && retryCount < 3)
    {
        LOG_INFO("尝试MQTT连接... (尝试 %d/3)", retryCount + 1);
        if (client.connect(CLIENT_ID, MQTT_USERNAME, MQTT_PASSWORD))
        {
            LOG_INFO("MQTT连接成功");
            mqttConnected = true;
            // 订阅多个主题
            client.subscribe(SUBSCRIBE_TOPIC);
            client.subscribe(CONTROL_LIGHT_TOPIC);
            client.subscribe(CONTROL_POWER_BOX_TOPIC);
            client.subscribe(THING_WILDCARD_TOPIC);

            LOG_INFO("已订阅主题:");
            LOG_INFO(" - %s", SUBSCRIBE_TOPIC);
            LOG_INFO(" - %s", CONTROL_LIGHT_TOPIC);
            LOG_INFO(" - %s", CONTROL_POWER_BOX_TOPIC);

            // 连接成功后立即发送一次状态
            publishDeviceState();
            return;
        }
        else
        {
            LOG_WARN("连接失败, rc=%d", client.state());
            retryCount++;
            if (retryCount < 3)
            {
                delay(5000);
            }
        }
    }
    if (!client.connected())
    {
        LOG_ERROR("MQTT连接失败，已达最大重试次数");
    }
}

/**
 * @brief 设置灯光状态（供外部调用）
 * @param state 灯光状态 true=开灯, false=关灯
 */
void onenet_set_light_state(bool state)
{
    publishDeviceState();
}

/**
 * @brief 获取当前灯光状态
 * @return true=开灯, false=关灯
 */
bool onenet_get_light_state(void)
{
    return false; // Placeholder implementation
}

// 初始化函数
void onenet_init()
{
    LOG_INFO("OneNet MQTT设备初始化中...");

    // 记录启动时间
    startupTime = millis();

    // 初始化MQTT客户端
    client.setServer(MQTT_SERVER, MQTT_PORT);
    client.setCallback(mqttCallback);

    mqttInitialized = true;
    LOG_INFO("OneNet MQTT设备初始化完成");
}

// 放在LOOP的无延时非阻塞循环函数中
void onenet_loop()
{
    // 检查是否已初始化
    if (!mqttInitialized)
    {
        return;
    }

    // 检查WiFi连接状态
    if (WiFi.status() != WL_CONNECTED)
    {
        if (mqttConnected)
        {
            LOG_WARN("WiFi已断开，MQTT连接丢失");
            mqttConnected = false;
        }
        return;
    }

    // 软件定时器1：等待10秒后再开始MQTT连接
    static uint32_t init_timer = 0;
    static bool startup_delay_passed = false;

    if (!startup_delay_passed)
    {
        if ((uint32_t)(millis() - startupTime) > 10000)
        {
            startup_delay_passed = true;
            LOG_INFO("启动延迟结束，开始MQTT连接...");
        }
        else
        {
            return; // 10秒等待期内不进行MQTT操作
        }
    }

    // MQTT连接管理
    if (!client.connected())
    {
        if (mqttConnected)
        {
            LOG_WARN("MQTT连接丢失，尝试重连...");
            mqttConnected = false;
        }
        mqttReconnect();
    }
    else
    {
        client.loop();
    }

    // 软件定时器2：每隔指定时间发送设备状态
    static uint32_t publish_timer = 0;
    unsigned long currentTime = millis();

    if ((uint32_t)(currentTime - publish_timer) >= ONENET_PUBLISH_INTERVAL_MS)
    {
        publish_timer = currentTime;
        if (client.connected())
        {
            publishDeviceState();
            LOG_DEBUG("定时上报设备状态，间隔=%dms", ONENET_PUBLISH_INTERVAL_MS);
        }
    }
}