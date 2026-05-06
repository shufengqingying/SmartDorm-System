#include "network.h"     // 网络模块聚合头文件
#include "network_api.h" // 网络模块内部 API 头文件

#include "peripheral_api.h" // 需要使用控制指令函数以及定义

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
