#ifndef SF_UDP_ESP32_H
#define SF_UDP_ESP32_H

#include <Arduino.h>
#include "AsyncUDP.h"

/**
 * @brief UDP通信功能类，用于ESP32的UDP数据收发
 */
class SfUdpFunction
{
private:
    void (*m_callback)(String data, String remoteIp, String localIp);  // 回调函数指针

public:
    /**
     * @brief 初始化UDP服务
     * @param localPort 本地端口号
     * @param callback 数据接收回调函数
     */
    void begin(uint16_t localPort, void(callback)(String data, String remoteIp, String localIp));

   /**
     * @brief 发送UDP数据
     * @param targetPort 目标端口号
     * @param data 要发送的数据
     * @param networkInterface 网络接口类型
     * @param targetIp 目标IP地址（可选，默认为广播地址）
     * @return 发送成功返回1，失败返回0
     */
    uint8_t sendData(uint16_t targetPort, const char *data, 
                    tcpip_adapter_if_t networkInterface = TCPIP_ADAPTER_IF_STA, 
                    String targetIp = "255.255.255.255");
};

// 声明全局实例
extern SfUdpFunction sf_udp;


/*
    ------
    疏风轻影 : 2024-10-17
    2025.4.16 去掉了环形缓冲区功能
    2025.4.17 增加了sent函数的重载,回调函数中传入IP地址
    2025.5.10 统一类名称风格,即sf_udp
    2025.11.20 重构代码结构合并sent函数 回调函数增加本地IP地址参数 发送函数增加网络接口参数

    B站主页链接：【疏风轻影的个人空间-哔哩哔哩】 https://b23.tv/c9Fy7Dj 按住Ctrl+单击打开
    QQ群：疏风的嵌入式交流群【378338535】 答案：疏风
*/

#endif