#include "network.h"     // 网络模块聚合头文件
#include "network_api.h" // 网络模块内部 API 头文件

#include "peripheral_api.h" // 需要使用控制指令函数以及定义
#include "display_api.h"    // 需要使用更新界面标签的函数


/**
 * @brief 构建并发送传感器数据回复
 */
void sendSensorDataResponse()
{
}

/**
 * @brief 解析并执行控制指令
 * @param jsonData 已解析的JSON对象
 * @return true-指令已处理，false-指令处理失败
 */
bool parse_control_message(JSONVar jsonData)
{
    // 检查是否存在light_control_command对象
    if (jsonData.hasOwnProperty("light_control_command"))
    {
        JSONVar commandObj = jsonData["light_control_command"];
        bool hasControl = false;
        bool hasQuery = false;

        // 检查是否存在light控制指令
        if (commandObj.hasOwnProperty("light"))
        {
            String state = (const char *)commandObj["light"];

            if (state == "on")
            {
                Serial.println("[舵机控制] 接收到开灯指令");
                Serial.println("[舵机控制] 开灯操作完成");
                hasControl = true;
            }
            else if (state == "off")
            {
                Serial.println("[舵机控制] 接收到关灯指令");
                Serial.println("[舵机控制] 关灯操作完成");
                hasControl = true;
            }
            else
            {
                Serial.printf("[舵机控制] 错误: state值 '%s' 无效，应为 'on' 或 'off'\n", state.c_str());
            }
        }

        // 检查是否存在query查询指令
        if (commandObj.hasOwnProperty("query"))
        {
            String queryType = (const char *)commandObj["query"];

            if (queryType == "sensors")
            {
                Serial.println("[查询] 接收到传感器数据查询指令");
                sendSensorDataResponse();
                hasQuery = true;
            }
            else
            {
                Serial.printf("[查询] 错误: 未知的查询类型 '%s'\n", queryType.c_str());
            }
        }

        // 如果没有任何有效指令
        if (!hasControl && !hasQuery)
        {
            Serial.println("[控制] 消息中未找到有效的控制或查询指令");
            return false;
        }

        return true;
    }
    return false;
}

/**
 * @brief 处理UDP接收到的消息
 * @param data 接收到的数据内容
 * @param remoteIp 发送方IP地址
 */
void process_udp_message(const String &data, const String &remoteIp)
{
    // 尝试解析JSON控制指令
    JSONVar jsonData = JSON.parse(data);

    // 检查JSON解析是否成功
    if (JSON.typeof(jsonData) == "undefined")
    {
        Serial.println("JSON解析失败,忽略此消息");
        return;
    }

    // 调用控制消息解析函数
    parse_control_message(jsonData);
}

#define SENSOR_DATA_LENGTH 7 // 传感器数据长度（7字节：温度2+湿度2+光照3）

bool parse_sensor_data(const uint8_t *src_mac, const uint8_t *data, int data_len)
{
    // 长度不匹配，非传感器数据
    if (data_len != SENSOR_DATA_LENGTH)
    {
        return false;
    }

    /* 传感器数据格式 (7字节):
     *   字节0: 温度高八位
     *   字节1: 温度低八位  (实际值÷10=°C)
     *   字节2: 湿度高八位
     *   字节3: 湿度低八位  (实际值÷10=%)
     *   字节4: 光照高八位
     *   字节5: 光照中八位
     *   字节6: 光照低八位  (实际值÷10=lux)
     */
    uint16_t temp_raw = ((uint16_t)data[0] << 8) | data[1];
    uint16_t humi_raw = ((uint16_t)data[2] << 8) | data[3];
    uint32_t lux_raw = ((uint32_t)data[4] << 16) | ((uint32_t)data[5] << 8) | data[6];

    float temperature = temp_raw / 10.0f;
    float humidity = humi_raw / 10.0f;
    float light_level = lux_raw / 10.0f;

    // ========== 存入全局传感器数据结构体 ==========
    deviceState.indoor_temp = temperature;
    deviceState.indoor_humi = humidity;
    deviceState.indoor_light = light_level;

    Serial.printf("[传感器] 温度: %.1f°C, 湿度: %.1f%%, 光照: %.1f lux\n",
                  temperature, humidity, light_level);
    Serial.printf("[存储] 已更新 deviceState: indoor_temp=%.1f, indoor_humi=%.1f, indoor_light=%.1f\n",
                  deviceState.indoor_temp, deviceState.indoor_humi, deviceState.indoor_light);

    // 更新界面标签
    char temp_buf[32], humi_buf[32], lux_buf[32];
    snprintf(temp_buf, sizeof(temp_buf), "%.1f°C", temperature);
    snprintf(humi_buf, sizeof(humi_buf), "%.1f%%", humidity);
    snprintf(lux_buf, sizeof(lux_buf), "%.1f lux", light_level);
    update_sensor_labels(temp_buf, humi_buf, lux_buf);

    // 更新最新通讯设备标签
    update_last_device_label(src_mac);

    return true;
}
