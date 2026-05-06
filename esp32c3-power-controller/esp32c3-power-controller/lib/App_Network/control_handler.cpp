#include "network.h"     // 网络模块聚合头文件
#include "network_api.h" // 网络模块内部 API 头文件

#include "peripheral_api.h" // 需要使用控制指令函数以及定义


/**
 * @brief 解析并执行控制指令
 * @param jsonData 已解析的JSON对象
 * @return true-指令已处理，false-指令处理失败
 */
bool parse_control_message(JSONVar jsonData)
{
    // 检查是否存在power对象
    if (!jsonData.hasOwnProperty("power"))
    {
        Serial.println("JSON中未找到power对象，忽略此消息");
        return false;
    }

    JSONVar powerObj = jsonData["power"];

    // 存储各通道的PWM值
    uint16_t ch0PWM = 0, ch1PWM = 0, ch2PWM = 0, ch3PWM = 0;

    // 解析四个通道的PWM值并控制GPIO
    if (powerObj.hasOwnProperty("ch0"))
    {
        ch0PWM = (uint16_t)atoi((const char *)powerObj["ch0"]);
        setChannelPWM(1, ch0PWM);
        Serial.printf("通道1: PWM值=%d\n", ch0PWM);
    }

    if (powerObj.hasOwnProperty("ch1"))
    {
        ch1PWM = (uint16_t)atoi((const char *)powerObj["ch1"]);
        setChannelPWM(2, ch1PWM);
        Serial.printf("通道2: PWM值=%d\n", ch1PWM);
    }

    if (powerObj.hasOwnProperty("ch2"))
    {
        ch2PWM = (uint16_t)atoi((const char *)powerObj["ch2"]);
        setChannelPWM(3, ch2PWM);
        Serial.printf("通道3: PWM值=%d\n", ch2PWM);
    }

    if (powerObj.hasOwnProperty("ch3"))
    {
        ch3PWM = (uint16_t)atoi((const char *)powerObj["ch3"]);
        setChannelPWM(4, ch3PWM);
        Serial.printf("通道4: PWM值=%d\n", ch3PWM);
    }

    Serial.println("控制指令执行完成");

    // 构建回复消息
    String response = "success ";
    // response += "ch0:" + String(ch0PWM) + " ";
    // response += "ch1:" + String(ch1PWM) + " ";
    // response += "ch2:" + String(ch2PWM) + " ";
    // response += "ch3:" + String(ch3PWM);

    Serial.println("已发送状态回复: " + response);
    return true;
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
