#include "network_scheduler.h" // 网络模块调度接口
#include "network.h"           // 网络模块聚合头文件
#include "network_api.h"       // 网络模块内部 API 头文件

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

// 日志标签
#define LOG_TAG "Network"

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

//====================|WiFi网络设置|====================//

// const char *ssid1 = "ABCD";
// const char *password1 = "123456789";

const char *ssid1 = "ESP32_Test_AP";
const char *password1 = "Esp32#P@ssw0rd";

uint16_t localPort = 54321; // 定义端口
// WiFiMulti wifiMulti;        // WiFiMulti对象，用于管理多个WiFi连接

bool device_discovery_enabled = false; // 是否开启设备自动发现和注册

/*
所有模块ALL_DEVICES
未知模块UNKNOWN
主机Im_host_box
无线串口模块serial_port_device
单路灯光控制模块light_box
四路开关模块quad_power_box
四路开关主机Im_quad_power_box_host
*/
// 数据传输回调函数，用于发送心跳包和数据包
// 当库自动发送心跳包时，type为DEVICE_ALL_DEVICES，此时需要实现广播发送，不需要广播时可以删除并且忽略
// 当用户调用sendToDeviceType发送数据时，type为设备类型字符串，此时可能被多次调用（同一类型多个设备）
SF_HeartLink_Error onTransmit(SF_HeartLink_DeviceType_t deviceType, const char *data, const char *mac, IPAddress ip, int16_t userParam)
{
    // LOG_INFO("心跳包传输回调函数被调用: 数据:%s, 设备数量:%d, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), number, type.c_str(), ip.toString().c_str(), mac.c_str());
    // 设备类型为ALL_DEVICES时，表示库定时自动调用的广播心跳包，需要自己实现广播功能，默认广播地址可在cpp文件中查看和修改
    // 默认广播地址定义
    // BROADCAST_IP(255, 255, 255, 255);
    // BROADCAST_MAC = "FF:FF:FF:FF:FF:FF";
    if (deviceType == DEVICE_TYPE_ALL_DEVICES)
    {
        // // 如果number等于100，表示强制广播搜索所有设备
        // if (number == 100)
        // {
        //   // **检查AP模式是否启用，如果没有启用则无法发送UDP广播**
        //   if (!sf_wifi_config.ap_enable)
        //   {
        //     LOG_WARN("AP模式未启用，无法发送UDP广播");
        //     return SF_HEARTLINK_ERROR_SEND_FAIL; // 返回发送失败
        //   }

        //   sf_udp.sendData(localPort, data.c_str(), TCPIP_ADAPTER_IF_AP);
        //   LOG_INFO("[WiFi异步UDP通讯服务]按键按下，广播设备心跳请求到AP局域网:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
        //   vTaskDelay(1000); // 1秒内只能发送一次广播包，避免网络拥堵

        // UDP心跳功能暂时移除，转移到AP列表负责
        return SF_HEARTLINK_ERROR_SEND_SUCCESS;
    }

    // 其他情况直接向指定IP和MAC地址发送数据包,对于向多个同类型设备发送信息，回调函数会无延时调用多次，请自行处理发送间隔
    // 检查IP地址是否为0.0.0.0
    if (ip != IPAddress(0, 0, 0, 0))
    {
        // IP不为0.0.0.0，通过UDP发送数据
        sf_udp.sendData(localPort, data, TCPIP_ADAPTER_IF_STA, ip.toString());
        LOG_INFO("UDP发送->数据:%s, 设备类型:%d, 目标IP:%s, 目标MAC:%s\r\n", data, deviceType, ip.toString().c_str(), mac);

        vTaskDelay(pdMS_TO_TICKS(50)); // 避免发送过快导致数据包丢失
        return SF_HEARTLINK_ERROR_SEND_SUCCESS;
    }
    else
    {
        // IO地址为零时使用ESPNOW发送

        //   // IP为0.0.0.0，检查MAC地址是否为"0"
        //   if (mac != "0")
        //   {
        //     // MAC不为"0"，通过ESP-NOW发送数据
        //     // 首先将MAC字符串转换为uint8_t数组
        //     uint8_t macBytes[6];
        //     if (parseMacString(mac, macBytes))
        //     {
        //       // 调用ESP-NOW发送函数
        //       esp_err_t result = esp_now_send(macBytes, (uint8_t *)data.c_str(), data.length());

        //       if (result == ESP_OK)
        //       {
        //         LOG_INFO("ESP-NOW发送成功->数据:%s, 设备类型:%s, 目标MAC:%s\r\n",
        //                       data.c_str(), type.c_str(), mac.c_str());

        //         vTaskDelay(pdMS_TO_TICKS(50)); // 避免发送过快导致数据包丢失
        //         return SF_HEARTLINK_ERROR_SEND_SUCCESS;
        //       }
        //       else
        //       {
        //         LOG_INFO("ESP-NOW发送失败->数据:%s, 设备类型:%s, 目标MAC:%s, 错误码:%d\r\n",
        //                       data.c_str(), type.c_str(), mac.c_str(), result);
        //         return SF_HEARTLINK_ERROR_SEND_FAIL;
        //       }
        //     }
        //     else
        //     {
        //       // MAC地址解析失败
        //       LOG_INFO("MAC地址解析失败->数据:%s, 设备类型:%s, 目标MAC:%s\r\n",
        //                     data.c_str(), type.c_str(), mac.c_str());
        //       return SF_HEARTLINK_ERROR_SEND_FAIL;
        //     }
        //   }
        //   else
        //   {
        //     // IP为0.0.0.0且MAC为"0"，什么都不做
        //     LOG_INFO("跳过发送->数据:%s, 设备类型:%s, IP为0.0.0.0且MAC为0\r\n",
        //                   data.c_str(), type.c_str());
        //     // 返回一个特殊的成功状态，表示已处理但未实际发送
        return SF_HEARTLINK_ERROR_SEND_SUCCESS;
    }
    // 回调函数被调用时，请确保在任何情况下都有返回值，否则会导致程序崩溃。
    return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者发送失败SF_HEARTLINK_ERROR_SEND_FAIL
}

/**
 * @brief 处理设备注册消息
 * @param data 接收到的数据内容（设备标识符字符串）
 * @param remoteIp 发送方IP地址字符串
 * @return 1-设备注册消息已处理，0-非注册消息
 */
uint8_t handle_device_register(const String &data, const String &remoteIp)
{
    // 检查是否是已知的设备类型
    SF_HeartLink_DeviceType_t deviceType;
    if (heartLink.stringToDeviceType(&deviceType, data.c_str()) != SF_HEARTLINK_ERROR_NONE)
    {
        return 0; // 非设备注册消息
    }

    // 只处理主机类型
    if (deviceType != DEVICE_TYPE_HOST_BOX)
    {
        return 0;
    }

    // 获取主机MAC和IP
    char host_mac[18];
    strcpy(host_mac, WiFi.BSSIDstr().c_str());

    char host_ip[16];
    strcpy(host_ip, WiFi.gatewayIP().toString().c_str());

    // 检查IP是否与网关一致
    if (remoteIp != host_ip)
    {
        LOG_WARN("主机注册请求IP %s 与网关IP %s 不匹配", remoteIp.c_str(), host_ip);
        return 0;
    }

    // 使用心跳库检查设备状态
    SF_HeartLink_Error status = heartLink.isMACActive(host_mac);

    // 变量定义
    uint8_t zeroMac[6] = {0};
    bool slotFound = false;

    // 转换MAC字符串为字节数组（用于Flash储存）
    uint8_t host_mac_bytes[6] = {0};
    sscanf(host_mac, "%02hhX:%02hhX:%02hhX:%02hhX:%02hhX:%02hhX",
           &host_mac_bytes[0], &host_mac_bytes[1], &host_mac_bytes[2],
           &host_mac_bytes[3], &host_mac_bytes[4], &host_mac_bytes[5]);

    switch (status)
    {
    case SF_HEARTLINK_ERROR_DEVICE_ACTIVE:
        // 设备已存在且活跃，更新IP、设备类型、心跳
        heartLink.updateDeviceIP(remoteIp.c_str(), host_mac);
        heartLink.updateDeviceType(host_mac, deviceType);
        heartLink.inspectDevice(host_mac, remoteIp.c_str());
        LOG_INFO("主机已活跃，已更新IP和心跳: MAC=%s, IP=%s", host_mac, remoteIp.c_str());
        break;

    case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
        // 设备已存在但不活跃，先更新IP和类型，再激活
        heartLink.updateDeviceIP(remoteIp.c_str(), host_mac);
        heartLink.updateDeviceType(host_mac, deviceType);
        heartLink.inspectDevice(host_mac, remoteIp.c_str());
        LOG_INFO("主机已唤醒，已更新IP、类型和心跳: MAC=%s, IP=%s", host_mac, remoteIp.c_str());
        break;

    case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
        // 未找到设备，进入注册流程

        // 检查发现模式是否开启
        // if (!device_discovery_enabled)
        // {
        //     LOG_WARN("发现模式未开启，主机注册被拒绝: MAC=%s", host_mac);
        //     return 0;
        // }

        // 优先使用索引0位置
        // if (memcmp(deviceConfigs[0].macAddress, zeroMac, 6) == 0)
        // {
        //     memcpy(deviceConfigs[0].macAddress, host_mac_bytes, 6);
        //     slotFound = true;
        //     LOG_INFO("主机MAC已存入设备数组索引0");
        // }
        // else
        // {
        //     // 如果索引0已被占用，查找其他空闲位置
        //     for (uint8_t j = 0; j < MAX_DEVICE_CONFIG; j++)
        //     {
        //         if (memcmp(deviceConfigs[j].macAddress, zeroMac, 6) == 0)
        //         {
        //             memcpy(deviceConfigs[j].macAddress, host_mac_bytes, 6);
        //             slotFound = true;
        //             LOG_INFO("主机MAC已存入设备数组索引%d", j);
        //             break;
        //         }
        //     }
        // }

        // if (!slotFound)
        // {
        //     LOG_ERROR("设备数组已满，无法储存主机MAC");
        //     return 0;
        // }

        // // 保存到Flash
        // saveDeviceConfigs();

        // 添加设备到heart库（仅注册，不激活）
        heartLink.addDevice(host_mac);

        // 更新IP和类型
        heartLink.updateDeviceIP(remoteIp.c_str(), host_mac);
        heartLink.updateDeviceType(host_mac, deviceType);

        // 激活设备
        heartLink.inspectDevice(host_mac, remoteIp.c_str());

        LOG_INFO("新主机已注册并激活: MAC=%s, IP=%s", host_mac, remoteIp.c_str());
        break;

    default:
        LOG_ERROR("未知的设备状态: %d", status);
        return 0;
    }

    // 无论哪种情况，都向主机发送本设备注册信息（双向注册）
    sf_udp.sendData(localPort, DEVICE_LIGHT_BOX, TCPIP_ADAPTER_IF_STA, remoteIp);
    LOG_INFO("已向主机发送本设备注册信息: %s", DEVICE_LIGHT_BOX);

    return 1;
}

//====================|UDP通讯设置|====================//
// UDP接收到数据后的回调函数
void udpDataCallback(String data, String remoteIp, String localIp)
{
    // Serial.print("Recive UDP message Success: ");
    // Serial.print("From IP: ");
    // Serial.print(remoteIp);
    // Serial.print(" To IP: ");
    // Serial.print(localIp);
    // Serial.print(" Data: ");
    // Serial.println(data);

    // 将remoteIp转换为IPAddress对象
    IPAddress senderIpAddress;
    if (!senderIpAddress.fromString(remoteIp))
    {
        LOG_ERROR("IP地址格式错误: %s\n", remoteIp.c_str());
        return;
    }

    // 处理设备注册消息（仅当数据长度不超过设备类型预分配大小时才可能是注册消息）
    if (data.length() <= DEVICE_TYPE_RESERVE_SIZE)
    {
        if (handle_device_register(data, remoteIp) == 1)
        {
            return; // 设备注册消息已处理，不再解析JSON
        }
    }

    // 调用总的UDP消息解析函数
    process_udp_message(data, remoteIp);
}

/**
 * @brief 检查WiFi连接并更新主机心跳
 * @note 检查当前连接的AP MAC是否与设备数组中存储的主机MAC匹配
 *       不匹配则重启系统，匹配则更新心跳（无论活跃状态）
 */
void check_and_update_host_heartbeat()
{
    // 检查WiFi是否已连接
    if (WiFi.status() != WL_CONNECTED)
    {
        return;
    }

    // 获取当前连接的AP MAC地址
    String connectedMac = WiFi.BSSIDstr();

    if (connectedMac.length() == 0)
    {
        return;
    }

    // 将连接MAC转为字节数组
    uint8_t connectedMacBytes[6] = {0};
    sscanf(connectedMac.c_str(), "%02hhX:%02hhX:%02hhX:%02hhX:%02hhX:%02hhX",
           &connectedMacBytes[0], &connectedMacBytes[1], &connectedMacBytes[2],
           &connectedMacBytes[3], &connectedMacBytes[4], &connectedMacBytes[5]);

    // 遍历设备数组，查找匹配的MAC
    bool macMatched = false;
    uint8_t zeroMac[6] = {0};

    // for (uint8_t i = 0; i < MAX_DEVICE_CONFIG; i++)
    // {
    //     // 跳过空槽位
    //     if (memcmp(deviceConfigs[i].macAddress, zeroMac, 6) == 0)
    //         continue;

    //     // 比较MAC是否匹配
    //     if (memcmp(deviceConfigs[i].macAddress, connectedMacBytes, 6) == 0)
    //     {
    //         macMatched = true;
    //         break;
    //     }
    // }

    macMatched = true; // 临时测试，允许任何MAC连接，实际使用时请注释掉这行

    if (macMatched)
    {
        // MAC匹配，更新主机心跳、IP和设备类型
        char host_ip[16];
        strcpy(host_ip, WiFi.gatewayIP().toString().c_str());

        // 更新IP
        heartLink.updateDeviceIP(host_ip, connectedMac.c_str());

        // 更新设备类型
        heartLink.updateDeviceType(connectedMac.c_str(), DEVICE_TYPE_HOST_BOX);

        // 更新心跳（激活设备）
        heartLink.inspectDevice(connectedMac.c_str());

        // LOG_INFO("主机心跳已更新: MAC=%s, IP=%s", connectedMac.c_str(), host_ip);
    }
    else
    {
        // MAC不匹配，重启系统
        LOG_WARN("当前连接的MAC不在设备数组中: %s，系统将重启", connectedMac.c_str());
        delay(1000);
        ESP.restart();
    }
}

/**
 * @brief 尝试连接WiFi网络
 * @param ssid WiFi名称
 * @param password WiFi密码
 * @param bssid 目标MAC地址（可选，传入NULL表示不指定MAC）
 * @return true-连接成功，false-连接失败（超时）
 */
bool connectToWiFi(const char *ssid, const char *password, const uint8_t *bssid = nullptr)
{
    LOG_INFO("正在连接WiFi: %s", ssid);
    if (bssid != nullptr)
    {
        char macStr[18];
        sprintf(macStr, "%02X:%02X:%02X:%02X:%02X:%02X",
                bssid[0], bssid[1], bssid[2],
                bssid[3], bssid[4], bssid[5]);
        LOG_INFO("指定MAC地址: %s", macStr);
        WiFi.begin(ssid, password, 0, bssid);
    }
    else
    {
        WiFi.begin(ssid, password);
    }

    // 等待10秒连接
    unsigned long startTime = millis();
    while (millis() - startTime < 10000)
    {
        if (WiFi.status() == WL_CONNECTED)
        {
            LOG_INFO("WiFi连接成功! IP: %s", WiFi.localIP().toString().c_str());
            return true;
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }

    LOG_WARN("WiFi连接超时，后台继续尝试连接");
    return false;
}

void network_init()
{
    // ==--==|恢复设备信息数组|==--==//
    // loadDeviceConfigs();

    // ==--==|选择连接方式|==--==//
    WiFi.mode(WIFI_STA);

    // 遍历数组，查找第一个非空MAC
    bool hasDeviceConfig = false;
    uint8_t firstMac[6] = {0};
    uint8_t zeroMac[6] = {0};

    // for (uint8_t i = 0; i < MAX_DEVICE_CONFIG; i++)
    // {
    //     if (memcmp(deviceConfigs[i].macAddress, zeroMac, 6) != 0)
    //     {
    //         memcpy(firstMac, deviceConfigs[i].macAddress, 6);
    //         hasDeviceConfig = true;
    //         LOG_INFO("找到已储存的设备配置: 索引=%d", i);
    //         break;
    //     }
    // }

    if (hasDeviceConfig)
    {
        // 数组不为空，连接数组中第一个MAC对应的路由器（使用指定MAC）
        connectToWiFi(ssid1, password1, firstMac);
    }
    else
    {
        // 数组为空，直接连接默认WiFi（不指定MAC）
        connectToWiFi(ssid1, password1);
        device_discovery_enabled = true; // 开启发现模式
        LOG_INFO("设备数组为空，已开启发现模式");
    }

    // ==--==|初始化工具库|==--==//
    heartLink.begin(onTransmit);
    sf_udp.begin(localPort, udpDataCallback);

    Serial.println("Ready");
    Serial.printf("   UDP服务在 %d 端口开启\n", localPort);
}

void network_loop()
{
    // 周期性检查连接并更新主机心跳（每1000ms）
    static uint32_t last_heartbeat_check_time = 0;
    if ((uint32_t)(millis() - last_heartbeat_check_time) >= 1000)
    {
        last_heartbeat_check_time = millis();
        check_and_update_host_heartbeat();
    }

    // 周期性输出WiFi连接信息（每5000ms）
    // static uint32_t last_wifi_info_time = 0;
    // if ((uint32_t)(millis() - last_wifi_info_time) >= 5000)
    // {
    //     last_wifi_info_time = millis();

    //     if (WiFi.status() == WL_CONNECTED)
    //     {
    //         LOG_INFO("WiFi信息 - SSID: %s, IP: %s, MAC: %s, 网关: %s",
    //                  WiFi.SSID().c_str(),
    //                  WiFi.localIP().toString().c_str(),
    //                  WiFi.BSSIDstr().c_str(),
    //                  WiFi.gatewayIP().toString().c_str());
    //     }
    //     else
    //     {
    //         LOG_WARN("WiFi未连接，状态码: %d", WiFi.status());
    //     }
    // }
}

// 补丁：定义缺失的 IPv6 钩子函数
extern "C"
{
    void lwip_hook_ip6_input(void) {}
}