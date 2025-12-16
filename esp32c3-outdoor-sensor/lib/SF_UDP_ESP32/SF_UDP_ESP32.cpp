#include "SF_UDP_ESP32.h"

// 全局UDP实例和功能类实例
AsyncUDP udpInstance;
SfUdpFunction sf_udp;

void SfUdpFunction::begin(uint16_t localPort, void(callback)(String data, String remoteIp, String localIp))
{
    m_callback = callback; // 绑定回调函数

    if (udpInstance.listen(localPort))
    {
        udpInstance.onPacket([](AsyncUDPPacket packet)
                             {
            // 检查数据包是否包含数据
            uint32_t packetSize = packet.length();
            bool hasData = (packetSize > 0);
            
            if (hasData)
            {
                // 提取接收到的数据
                uint8_t *receivedData = packet.data();
                String receivedString;
                
                // 将字节数据转换为字符串
                for (uint32_t i = 0; i < packetSize; i++)
                {
                    receivedString += (char)(receivedData[i]);
                }
                
                // 获取远程和本地IP地址
                String remoteIp = packet.remoteIP().toString();
                String localIp = packet.localIP().toString();
                
                // 调用回调函数传递数据
                sf_udp.m_callback(receivedString, remoteIp, localIp);
            } });
    }
}

uint8_t SfUdpFunction::sendData(uint16_t targetPort, const char *data,
                                tcpip_adapter_if_t networkInterface,
                                String targetIp)
{
    IPAddress targetAddress;

    // 如果提供了目标IP，则使用该IP；否则使用广播地址
    if (targetIp != "255.255.255.255")
    {
        targetAddress.fromString(targetIp);
    }
    else
    {
        targetAddress = IPAddress(255, 255, 255, 255);
    }

    size_t dataLength = strlen(data);
    const uint8_t *dataBuffer = reinterpret_cast<const uint8_t *>(data);

    // 发送数据到指定IP地址和网络接口
    size_t bytesSent = udpInstance.writeTo(dataBuffer, dataLength,
                                           targetAddress, targetPort, networkInterface);

    return (bytesSent > 0) ? 1 : 0;
}

// Serial.print("UDP Packet Type: ");
// Serial.print(packet.isBroadcast()?"Broadcast":packet.isMulticast()?"Multicast":"Unicast");
// Serial.print(", From: ");
// Serial.print(packet.remoteIP());
// Serial.print(":");
// Serial.print(packet.remotePort());
// Serial.print(", To: ");
// Serial.print(packet.localIP());
// Serial.print(":");
// Serial.print(packet.localPort());
// Serial.print(", Length: ");
// Serial.print(packet.length());
// Serial.print(", Data: ");