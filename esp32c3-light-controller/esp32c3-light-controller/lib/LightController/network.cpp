#include "light_controller.h"
#include "peripheral_manager.h" // 外设控制头文件

//==--==|系统库|==--==//
#include <WiFi.h>
#include <WiFiMulti.h>  // 列表WiFi连接库
#include <ArduinoOTA.h> // OTA远程升级库
#include <Arduino_json.h>
#include "esp_wifi.h"
#include <esp_now.h>

//==--==|个人工具库|==--==//
#include "SF_HeartLink.h"  //网络心跳管理库
#include "SF_UDP_ESP32.h"  //UDP通讯库
#include "SF_FlashTable.h" //Flash储存库

#define DEFAULT_PIN_STATE LOW // 开机默认引脚电平
#define PWM_MAX_VALUE 1023    // PWM最大值限制

//====================|WiFi网络设置|====================//

const char *ssid1 = "ABCD";
const char *password1 = "123456789";

const char *ssid2 = "SFQY2";
const char *password2 = "123456789";

const char *ssid3 = "CMCC-ttzT";
const char *password3 = "usue9745";

const char *ssid_Host_AP = "SmartDorm_Control";
const char *password_Host_AP = "123456789";

uint16_t localPort = 54321;                                     // 定义端口
WiFiMulti smart_dorm_wifi_multi;                                // 智能宿舍WiFi连接管理器 WiFiMulti对象，用于管理多个WiFi连接
uint8_t broadcastAddr[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}; // 广播地址

// 错误枚举 - 与WiFi库常量对齐
enum ScanError
{
    SCAN_SUCCESS = 0,  // 扫描成功，获取到结果
    SCAN_RUNNING = -1, // 对应 WIFI_SCAN_RUNNING
    SCAN_FAILED = -2,  // 对应 WIFI_SCAN_FAILED

    // 自定义错误码（正数）
    SCAN_NO_NETWORKS = 1,   // 未发现任何网络
    SCAN_NULL_POINTER = 2,  // 空指针错误
    SCAN_WIFI_NOT_INIT = 3, // WiFi未初始化
    SCAN_API_ERROR = 4,     // 底层API错误
    SCAN_MAC_NOT_FOUND = 5  // MAC地址未找到（新增）
};

// WiFi信息结构体
typedef struct
{
    char ssid[33];    // SSID最大32字符 + 终止符
    int8_t rssi;      // 信号强度 (dBm)
    uint8_t channel;  // 信道
    uint8_t bssid[6]; // MAC地址 (6字节)
    bool is_hidden;   // 是否隐藏网络
} WiFiInfo;

// WiFi扫描配置结构体
typedef struct
{
    bool async_mode = false;           // 异步模式
    bool show_hidden = false;          // 显示隐藏网络
    bool passive_scan = false;         // 被动扫描模式
    uint32_t max_ms_per_channel = 300; // 每个信道最大扫描时间(ms)
    uint8_t channel = 0;               // 指定信道扫描
    const char *target_ssid = nullptr; // 目标SSID
} WiFiScanConfig;
WiFiInfo host_ap_info; // 储存主机网络信息

// 全局主机对等设备信息（用于维护独立于广播的主机设备）
static esp_now_peer_info_t hostPeerInfo = {};

//====================|网络心跳管理|====================//

/**
 * @brief 构建并发送传感器数据回复
 */
void sendSensorDataResponse()
{
    // 实时读取光照数据
    float light_level;
    sensor_status_t status = bh1750_get_light_level(&light_level);
    if (status != SENSOR_OK)
    {
        Serial.println("光照传感器数据获取失败，结束发送");
        return;
    }
    Serial.printf("光照强度: %.0f lux\n", light_level);

    // 实时读取温度数据
    float temperature;
    status = sht40_get_temperature(&temperature);
    if (status != SENSOR_OK)
    {
        Serial.println("温度传感器数据获取失败，结束发送");
        return;
    }
    Serial.printf("温度: %.1f°C\n", temperature);

    // 实时读取湿度数据
    float humidity;
    status = sht40_get_humidity(&humidity);
    if (status != SENSOR_OK)
    {
        Serial.println("湿度传感器数据获取失败，结束发送");
        return;
    }
    Serial.printf("湿度: %.1f%%\n", humidity);

    // 构建JSON回复消息
    String response = "{";
    response += "\"light_control_data\":{";
    response += "\"sensors\":{";

    // 温度数据
    response += "\"temp\":" + String(temperature, 1) + ",";

    // 湿度数据
    response += "\"humi\":" + String(humidity, 1) + ",";

    // 光照数据
    response += "\"lux\":" + String(light_level, 0);

    response += "}";
    response += "}";
    response += "}";

    // 发送回复消息
    Serial.println("[回复] 发送传感器数据");
    Serial.println("[回复] JSON数据: " + response);

    // 使用heartLink发送回复到所有Im_host_box设备
    heartLink.sendToDeviceType("Im_host_box", response.c_str());
}

/**
 * @brief 解析和处理JSON控制指令
 * @param jsonString 要解析的JSON字符串
 * @return bool 解析和处理是否成功
 */
bool parseAndHandleControlCommand(String jsonString)
{
    // 尝试解析JSON控制指令
    JSONVar jsonData = JSON.parse(jsonString);

    // 检查JSON解析是否成功
    if (JSON.typeof(jsonData) == "undefined")
    {
        Serial.println("JSON解析失败,忽略此消息");
        return false;
    }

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
                servo_control_light(LIGHT_CMD_TURN_ON);
                Serial.println("[舵机控制] 开灯操作完成");
                hasControl = true;
            }
            else if (state == "off")
            {
                Serial.println("[舵机控制] 接收到关灯指令");
                servo_control_light(LIGHT_CMD_TURN_OFF);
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
    else
    {
        Serial.println("JSON中未找到light_control_command对象，忽略此消息");
        return false;
    }
}

/**
 * 将MAC地址字符串转换为字节数组
 * @param macStr MAC地址字符串，格式如 "A1:B2:C3:D4:E5:F6"
 * @param macBytes 输出：字节数组（6字节）
 * @return 转换成功返回true，失败返回false
 */
bool parseMacString(const String &macStr, uint8_t *macBytes)
{
    if (macStr.length() != 17)
        return false; // "XX:XX:XX:XX:XX:XX" 格式

    const char *str = macStr.c_str();
    int values[6];

    if (sscanf(str, "%x:%x:%x:%x:%x:%x",
               &values[0], &values[1], &values[2],
               &values[3], &values[4], &values[5]) == 6)
    {
        for (int i = 0; i < 6; i++)
        {
            if (values[i] > 0xFF)
                return false;
            macBytes[i] = (uint8_t)values[i];
        }
        return true;
    }

    return false;
}

/**
 * 将MAC地址数组格式化为字符串
 */
void formatMACString(const uint8_t *bssid, char *buffer, size_t buffer_size)
{
    if (bssid == nullptr || buffer == nullptr || buffer_size < 18)
        return;
    snprintf(buffer, buffer_size, "%02X:%02X:%02X:%02X:%02X:%02X",
             bssid[0], bssid[1], bssid[2],
             bssid[3], bssid[4], bssid[5]);
}

/*
所有模块ALL_DEVICES
未知模块UNKNOWN
主机Im_host_box
无线串口模块serial_port_device
单路灯光控制模块light_box
四路开关模块light_box
四路开关主机Im_light_box_host
*/
// 数据传输回调函数，用于发送心跳包和数据包
// 当库自动发送心跳包时，type为"ALL_DEVICES"，此时需要实现广播发送，不需要广播时可以删除并且忽略
// 当用户调用sendToDeviceType发送数据时，type为设备类型字符串，此时可能被多次调用（同一类型多个设备）
SF_HeartLink_Error onTransmit(String data, int16_t number, String type, IPAddress ip, String mac)
{
    // 设备类型为ALL_DEVICES时，表示库定时自动调用的广播心跳包，需要自己实现广播功能，默认广播地址可在cpp文件中查看和修改
    // 默认广播地址定义
    // BROADCAST_IP(255, 255, 255, 255);
    // BROADCAST_MAC = "FF:FF:FF:FF:FF:FF";
    if (type == "ALL_DEVICES")
    {
        // 在此实现广播数据包发送逻辑，例如使用UDP向广播地址发送数据
        // Serial.printf("广播数据包:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
        return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者发送失败SF_HEARTLINK_ERROR_SEND_FAIL
    }

    // 其他情况直接向指定IP和MAC地址发送数据包,对于向多个同类型设备发送信息，回调函数会无延时调用多次，请自行处理发送间隔
    else
    {
        // 情况1: IP地址有效（非0.0.0.0），使用UDP发送
        if (ip != IPAddress(0, 0, 0, 0))
        {
            // 检查网络服务是否已初始化完成
            if (system_events != NULL)
            {
                // 检查网络初始化是否完成
                EventBits_t network_bits = xEventGroupGetBits(system_events);
                if (!(network_bits & EVENT_NETWORK_CONNECTED))
                {
                    // 网络未初始化完成
                    Serial.printf("UDP发送失败->网络服务未初始化，数据:%s\n", data.c_str());
                    return SF_HEARTLINK_ERROR_SEND_FAIL;
                }

                // 检查WiFi是否已启用（通过事件组）
                EventBits_t wifi_bits = xEventGroupGetBits(system_events);
                if (!(wifi_bits & EVENT_WIFI_ENABLED))
                {
                    // WiFi未启用，不发送UDP
                    Serial.printf("UDP发送失败->WiFi未启用，数据:%s\n", data.c_str());
                    return SF_HEARTLINK_ERROR_SEND_FAIL;
                }
            }
            else
            {
                // 事件组未创建，无法检查状态
                Serial.printf("UDP警告->事件组未创建，跳过状态检查，数据:%s\n", data.c_str());
            }

            // 通过UDP发送数据
            sf_udp.sendData(localPort, data.c_str(), TCPIP_ADAPTER_IF_AP, ip.toString());
            Serial.printf("UDP发送->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\n",
                          data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());

            vTaskDelay(pdMS_TO_TICKS(50)); // UDP发送间隔
            return SF_HEARTLINK_ERROR_SEND_SUCCESS;
        }
        // 情况2: IP为0.0.0.0，但MAC地址有效（非"0"），使用ESPNOW发送
        else if (mac != "0")
        {
            // 将MAC字符串转换为字节数组
            uint8_t macBytes[6];
            if (parseMacString(mac, macBytes))
            {
                // 调用ESP-NOW发送函数
                esp_err_t result = esp_now_send(macBytes, (uint8_t *)data.c_str(), data.length());

                if (result == ESP_OK)
                {
                    Serial.printf("ESP-NOW发送成功->数据:%s, 设备类型:%s, 目标MAC:%s\n",
                                  data.c_str(), type.c_str(), mac.c_str());

                    vTaskDelay(pdMS_TO_TICKS(20)); // ESPNOW发送间隔（比UDP短）
                    return SF_HEARTLINK_ERROR_SEND_SUCCESS;
                }
                else
                {
                    Serial.printf("ESP-NOW发送失败->数据:%s, 设备类型:%s, 目标MAC:%s, 错误码:%d\n",
                                  data.c_str(), type.c_str(), mac.c_str(), result);
                    return SF_HEARTLINK_ERROR_SEND_FAIL;
                }
            }
            else
            {
                // MAC地址解析失败
                Serial.printf("MAC地址解析失败->数据:%s, 设备类型:%s, 目标MAC:%s\n",
                              data.c_str(), type.c_str(), mac.c_str());
                return SF_HEARTLINK_ERROR_SEND_FAIL;
            }
        }
        // 情况3: IP为0.0.0.0且MAC为"0"，无效目标
        else
        {
            // IP为0.0.0.0且MAC为"0"，无法发送
            Serial.printf("发送失败->无效的目标地址，IP为0.0.0.0且MAC为0，数据:%s\n",
                          data.c_str());
            // 返回一个特殊的成功状态，表示已处理但未实际发送
            return SF_HEARTLINK_ERROR_NONE;
        }
    }

    // 回调函数被调用时，请确保在任何情况下都有返回值，否则会导致程序崩溃。
    return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者发送失败SF_HEARTLINK_ERROR_SEND_FAIL
}

//====================|UDP通讯|====================//
// UDP接收到数据后的回调函数
void udpDataCallback(String data, String remoteIp, String localIp)
{
    Serial.print("Recive UDP message Success: ");
    Serial.print("From IP: " + remoteIp + " To Local IP: " + localIp + " Data: ");
    Serial.println(data);

    IPAddress ip_;
    ip_.fromString(remoteIp);
    String mac = "0"; // UDP信息不包含MAC地址，置0

    // 如果收到主机设备的广播地址255.255.255.255心跳请求
    // 检查当前列表是否有活跃的Im_host_box设备
    // 如果有活跃设备，忽略此次请求
    // 如果没有活跃设备，随机延时后响应请求，进行双向注册
    IPAddress broadcastIp(255, 255, 255, 255);
    if (data == "Im_host_box" && localIp == broadcastIp.toString())
    {
        bool isActive = false;
        SF_HeartLink_Error status = heartLink.isDeviceTypeActive("Im_host_box");
        switch (status)
        {
        case SF_HEARTLINK_ERROR_DEVICE_ACTIVE:
            isActive = true;
            Serial.println("设备状态: 类型'Im_host_box'的设备中有活跃设备");
            break;
        case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
            Serial.println("设备状态: 找到类型'Im_host_box'的设备但都不活跃");
            break;
        case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
            Serial.println("设备状态: 未找到类型'Im_host_box'的任何设备");
            break;
        default:
            Serial.printf("查询状态: 未知错误码 %d\r\n", status);
            break;
        }

        if (isActive)
        {
            Serial.println("已有主机设备活跃，忽略此次广播请求");
            return; // 已有主机设备活跃，忽略此次广播请求
        }

        // 随机延时100-3000ms，防止多个设备同时回复时UDP数据包冲突
        delay(random(100, 3000));
        // 双向注册
        heartLink.inspectDevice(data, ip_, mac);                // 添加或者更新设备列表
        heartLink.sendToDeviceType("Im_host_box", "light_box"); // 向列表中的所有Im_host_box设备发送我是light_box设备的消息
        Serial.println("已响应Im_host_box的注册广播心跳请求");
        return;
    }

    // 如果收到设备的指定心跳请求
    else if (data == "Im_host_box" && localIp == WiFi.localIP().toString())
    {
        // 更新双方设备列表
        heartLink.inspectDevice(data, ip_, mac);                // 添加或者更新设备列表
        heartLink.sendToDeviceType("Im_host_box", "light_box"); // 向列表中的所有Im_host_box设备发送我是light_box设备的消息
        Serial.println("已响应Im_host_box的单向心跳请求");
        return;
    }
    else
    {
        // 调用独立的JSON解析函数
        parseAndHandleControlCommand(data);
    }
}

//====================|主机发现与管理|====================//

/**
 * 搜索WiFi网络并处理结果
 * @param info 指向WiFiInfo结构体的指针（存储一个WiFi信息）
 * @param config 扫描配置（可选）
 * @param target_mac 目标MAC地址（可选，nullptr表示返回第一个WiFi）
 * @return ScanError 扫描错误枚举
 */
ScanError scanWiFiNetworks(WiFiInfo *info, const WiFiScanConfig *config = nullptr, const uint8_t *target_mac = nullptr)
{
    // 1. 参数检查
    if (info == nullptr)
    {
        return SCAN_NULL_POINTER;
    }

    // 2. 检查WiFi模式
    if (WiFi.getMode() == WIFI_MODE_NULL)
    {
        return SCAN_WIFI_NOT_INIT;
    }

    // 3. 执行扫描
    int networkCount;
    if (config != nullptr)
    {
        networkCount = WiFi.scanNetworks(
            config->async_mode,
            config->show_hidden,
            config->passive_scan,
            config->max_ms_per_channel,
            config->channel,
            config->target_ssid,
            nullptr // bssid参数，保持为nullptr
        );
    }
    else
    {
        networkCount = WiFi.scanNetworks();
    }

    // 4. 处理扫描结果
    switch (networkCount)
    {
    case WIFI_SCAN_RUNNING: // -1
        return SCAN_RUNNING;

    case WIFI_SCAN_FAILED: // -2
        WiFi.scanDelete();
        return SCAN_FAILED;

    case 0:
        WiFi.scanDelete();
        return SCAN_NO_NETWORKS;

    default:
        // 打印所有WiFi网络
        if (networkCount > 0)
        {
            Serial.println("\n=== 所有找到的WiFi网络 ===");
            Serial.println("序号 | SSID                             | RSSI  | 信道 | MAC地址           | 加密方式");

            int target_index = -1; // 记录目标MAC的索引

            for (int i = 0; i < networkCount; ++i)
            {
                char macStr[18];
                uint8_t bssid[6];
                if (WiFi.BSSID(i, bssid) != nullptr)
                {
                    snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X",
                             bssid[0], bssid[1], bssid[2], bssid[3], bssid[4], bssid[5]);

                    // 检查是否是目标MAC地址
                    if (target_mac != nullptr)
                    {
                        bool match = true;
                        for (int j = 0; j < 6; j++)
                        {
                            if (bssid[j] != target_mac[j])
                            {
                                match = false;
                                break;
                            }
                        }
                        if (match)
                        {
                            target_index = i;     // 找到目标MAC
                            Serial.print(">>> "); // 标记目标
                        }
                    }
                }
                else
                {
                    strcpy(macStr, "未知");
                }

                String ssid = WiFi.SSID(i);
                if (ssid.length() == 0)
                    ssid = "(隐藏网络)";

                Serial.printf("%3d | %-32s | %5d | %4d | %s | ",
                              i + 1,
                              ssid.c_str(),
                              WiFi.RSSI(i),
                              WiFi.channel(i),
                              macStr);

                // 打印加密方式
                wifi_auth_mode_t encType = WiFi.encryptionType(i);
                switch (encType)
                {
                case WIFI_AUTH_OPEN:
                    Serial.print("开放");
                    break;
                case WIFI_AUTH_WEP:
                    Serial.print("WEP");
                    break;
                case WIFI_AUTH_WPA_PSK:
                    Serial.print("WPA");
                    break;
                case WIFI_AUTH_WPA2_PSK:
                    Serial.print("WPA2");
                    break;
                case WIFI_AUTH_WPA_WPA2_PSK:
                    Serial.print("WPA/WPA2");
                    break;
                case WIFI_AUTH_WPA2_ENTERPRISE:
                    Serial.print("WPA2企业");
                    break;
                case WIFI_AUTH_WPA3_PSK:
                    Serial.print("WPA3");
                    break;
                case WIFI_AUTH_WPA2_WPA3_PSK:
                    Serial.print("WPA2/WPA3");
                    break;
                default:
                    Serial.print("未知");
                }
                Serial.println();
            }
            Serial.println("=====================================\n");

            // 6. 确定要返回哪个网络的信息
            int info_index = 0; // 默认返回第一个

            if (target_mac != nullptr)
            {
                if (target_index >= 0)
                {
                    info_index = target_index; // 使用找到的目标索引
                }
                else
                {
                    // 目标MAC未找到
                    WiFi.scanDelete();
                    return SCAN_MAC_NOT_FOUND;
                }
            }

            // 7. 获取网络信息
            String ssidStr = WiFi.SSID(info_index);
            if (ssidStr.length() >= sizeof(info->ssid))
            {
                // SSID过长，截断处理
                strncpy(info->ssid, ssidStr.c_str(), sizeof(info->ssid) - 1);
            }
            else
            {
                strcpy(info->ssid, ssidStr.c_str());
            }
            info->ssid[sizeof(info->ssid) - 1] = '\0';

            info->rssi = WiFi.RSSI(info_index);
            info->channel = WiFi.channel(info_index);

            // 获取MAC地址
            uint8_t bssid[6];
            if (WiFi.BSSID(info_index, bssid) != nullptr)
            {
                memcpy(info->bssid, bssid, 6);
            }
            else
            {
                memset(info->bssid, 0, 6);
            }

            // 判断是否为隐藏网络
            info->is_hidden = (ssidStr.length() == 0);

            WiFi.scanDelete();
            return SCAN_SUCCESS;
        }

        // 其他未知错误
        WiFi.scanDelete();
        return SCAN_API_ERROR;
    }
}

/**
 * @brief 与主机建立ESP-NOW通讯
 * @note 如果主机不在线，则主动发送注册消息30秒，失败后重启
 */
void establishHostCommunication()
{
    // 检查heartLink中的主机状态
    SF_HeartLink_Error status = heartLink.isDeviceTypeActive("Im_host_box");

    // 根据主机状态决定是否主动发送
    bool needActiveSend = false;
    switch (status)
    {
    case SF_HEARTLINK_ERROR_DEVICE_ACTIVE:
        // Serial.println("[主机通讯] 主机在线，通讯正常");
        return; // 主机在线，不需要主动发送

    case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
        Serial.println("[主机通讯] 主机不活跃，开始主动连接");
        needActiveSend = true;
        break;

    case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
        Serial.println("[主机通讯] 未找到主机，开始主动发现");
        needActiveSend = true;
        break;

    default:
        Serial.printf("[主机通讯] 查询状态异常: %d\n", status);
        needActiveSend = true; // 异常时也尝试主动发送
        break;
    }

    if (!needActiveSend)
        return;

    // 主机不在线，开始主动发送注册消息
    Serial.println("[主机通讯] 开始主动发送注册消息...");

    const int MAX_ATTEMPTS = 24;       // 次
    const int ATTEMPT_INTERVAL = 5000; // 5秒一次

    for (int attempt = 1; attempt <= MAX_ATTEMPTS; attempt++)
    {
        Serial.printf("[主机通讯] 第%d次尝试发送...\n", attempt);

        // 重新检查主机状态，可能在发送过程中收到了回复
        status = heartLink.isDeviceTypeActive("Im_host_box");
        if (status == SF_HEARTLINK_ERROR_DEVICE_ACTIVE)
        {
            Serial.println("[主机通讯] 主机已上线，停止主动发送");
            return;
        }

        // 发送注册消息
        String registerMsg = "light_box";
        // esp_err_t result = esp_now_send(broadcastAddr, (uint8_t *)registerMsg.c_str(), registerMsg.length());
        esp_err_t result = esp_now_send(host_ap_info.bssid, (uint8_t *)registerMsg.c_str(), registerMsg.length());
        if (result == ESP_OK)
        {
            Serial.println("[主机通讯] 注册消息发送成功");

            // 短暂等待可能的回复
            for (int wait = 0; wait < 10; wait++)
            {
                delay(100);
                status = heartLink.isDeviceTypeActive("Im_host_box");
                if (status == SF_HEARTLINK_ERROR_DEVICE_ACTIVE)
                {
                    Serial.println("[主机通讯] 收到主机回复，连接成功");
                    return;
                }
            }
        }
        else
        {
            Serial.printf("[主机通讯] 发送失败，错误码: 0x%x\n", result);
        }

        // 如果不是最后一次尝试，等待间隔
        if (attempt < MAX_ATTEMPTS)
        {
            Serial.printf("[主机通讯] 等待%d秒后重试...\n", ATTEMPT_INTERVAL / 1000);
            delay(ATTEMPT_INTERVAL);
        }
    }

    // 30秒后仍未成功，重启设备
    Serial.println("[主机通讯] 30秒后仍未连接到主机，准备重启...");
    delay(200);
    ESP.restart();
}

/**
 * 初始化WiFiInfo结构体
 */
void initWiFiInfo(WiFiInfo *info)
{
    if (info == nullptr)
        return;
    memset(info->ssid, 0, sizeof(info->ssid));
    memset(info->bssid, 0, sizeof(info->bssid));
    info->rssi = 0;
    info->channel = 0;
    info->is_hidden = false;
}

/**
 * @brief ESPNOW信道同步与维护
 * @note 独立维护主机对等设备，每次调用都无条件搜索并添加主机
 */
void syncESPNOWChannel()
{
    Serial.println("[ESPNOW] 开始搜索主机设备...");

    // 扫描配置 - 专门搜索主机AP
    WiFiScanConfig scanConfig = {
        .async_mode = false,
        .show_hidden = false,
        .passive_scan = false,
        .max_ms_per_channel = 3000,
        .channel = 0,
        .target_ssid = "SmartDorm_Control" // 指定搜索主机AP
    };

    ScanError result = scanWiFiNetworks(&host_ap_info, &scanConfig);

    if (result == SCAN_SUCCESS)
    {
        char macStr[18];
        formatMACString(host_ap_info.bssid, macStr, sizeof(macStr));

        Serial.println("[ESPNOW] 扫描到主机设备:");
        Serial.printf("  MAC地址: %s\n", macStr);
        Serial.printf("  信道: %d\n", host_ap_info.channel);
        Serial.printf("  信号强度: %d dBm\n", host_ap_info.rssi);

        // 1. 设置WiFi信道（ESP-NOW依赖WiFi信道）
        esp_err_t wifiRet = esp_wifi_set_channel(host_ap_info.channel, WIFI_SECOND_CHAN_NONE);
        if (wifiRet != ESP_OK)
        {
            Serial.printf("[ESPNOW] WiFi信道设置失败: 0x%x\n", wifiRet);
        }
        else
        {
            Serial.printf("[ESPNOW] WiFi信道已更新为: %d\n", host_ap_info.channel);
        }

        // 2. 确保ESP-NOW已初始化
        esp_err_t ret = esp_now_init();
        if (ret == ESP_OK)
        {
            Serial.println("[ESPNOW] ESP-NOW初始化成功");
        }
        else if (ret == ESP_ERR_ESPNOW_EXIST)
        {
            Serial.println("[ESPNOW] ESP-NOW已存在");
        }
        else
        {
            Serial.printf("[ESPNOW] ESP-NOW初始化失败: 0x%x\n", ret);
            return;
        }

        // 3. 删除已存在的主机对等设备（如果存在）
        if (esp_now_is_peer_exist(host_ap_info.bssid))
        {
            esp_now_del_peer(host_ap_info.bssid);
            // Serial.println("[ESPNOW] 删除已存在的主机对等设备");
        }

        // 4. 添加主机对等设备
        memset(&hostPeerInfo, 0, sizeof(hostPeerInfo));
        memcpy(hostPeerInfo.peer_addr, host_ap_info.bssid, 6);
        hostPeerInfo.channel = host_ap_info.channel;
        hostPeerInfo.encrypt = false;

        esp_err_t espnowRet = esp_now_add_peer(&hostPeerInfo);
        if (espnowRet == ESP_OK)
        {
            Serial.println("[ESPNOW] 主机对等设备添加成功");

            // 5. 更新广播设备信道（使用与主机相同的信道）
            if (esp_now_is_peer_exist(broadcastAddr))
            {
                esp_now_del_peer(broadcastAddr);
            }

            esp_now_peer_info_t broadcastPeer = {};
            memcpy(broadcastPeer.peer_addr, broadcastAddr, 6);
            broadcastPeer.channel = host_ap_info.channel;
            broadcastPeer.encrypt = false;

            if (esp_now_add_peer(&broadcastPeer) == ESP_OK)
            {
                Serial.println("[ESPNOW] 广播设备信道同步完成");
            }

            // 6. 向主机发送注册消息
            String registerMsg = "Im_light_box_host";
            esp_err_t sendRet = esp_now_send(host_ap_info.bssid, (uint8_t *)registerMsg.c_str(), registerMsg.length());
            if (sendRet == ESP_OK)
            {
                Serial.println("[ESPNOW] 已向主机发送注册消息");
            }
            else
            {
                Serial.printf("[ESPNOW] 发送注册消息失败: 0x%x\n", sendRet);
            }
        }
        else
        {
            Serial.printf("[ESPNOW] 主机对等设备添加失败，错误码: 0x%x\n", espnowRet);
        }
    }
    else if (result == SCAN_MAC_NOT_FOUND)
    {
        Serial.println("[ESPNOW] 未找到指定SSID的主机设备");
    }
    else
    {
        Serial.printf("[ESPNOW] 扫描失败，错误码: %d\n", result);
    }
}

//====================|ESPNOW通讯|====================//
// 发送回调函数
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status)
{
    Serial.print("ESP-NOW发送状态: ");
    Serial.print(status == ESP_NOW_SEND_SUCCESS ? "成功" : "失败");
    Serial.print("，目标MAC: ");
    for (int i = 0; i < 6; i++)
    {
        Serial.printf("%02X", mac_addr[i]);
        if (i < 5)
            Serial.print(":");
    }
    Serial.println();
}

// 接收回调函数
void OnDataRecv(const esp_now_recv_info_t *recv_info, const uint8_t *data, int data_len)
{
    // 发送方MAC地址
    const uint8_t *src_mac = recv_info->src_addr;
    // 目标MAC地址
    const uint8_t *des_mac = recv_info->des_addr;

    // 判断是否是广播消息
    bool is_broadcast = memcmp(des_mac, broadcastAddr, 6) == 0;

    Serial.print("ESP-NOW收到数据,来自MAC: ");
    for (int i = 0; i < 6; i++)
    {
        Serial.printf("%02X", src_mac[i]);
        if (i < 5)
            Serial.print(":");
    }

    Serial.print(",目标MAC: ");
    for (int i = 0; i < 6; i++)
    {
        Serial.printf("%02X", des_mac[i]);
        if (i < 5)
            Serial.print(":");
    }

    Serial.print(is_broadcast ? " (广播)" : " (单播)");

    Serial.print("，数据长度: ");
    Serial.print(data_len);
    Serial.print("，内容: ");
    Serial.write(data, data_len);
    Serial.print('\n');

    // 如果收到主机注册确认，更新设备列表
    String receivedData((const char *)data, data_len);
    if (receivedData == "Im_host_box")
    {
        // 更新heartLink设备列表
        IPAddress zeroIP(0, 0, 0, 0);
        String macStr;
        char temp[18];
        formatMACString(recv_info->src_addr, temp, sizeof(temp));
        macStr = temp;

        heartLink.inspectDevice("Im_host_box", zeroIP, macStr);
        Serial.println("[ESPNOW] 主机注册确认，设备列表已更新");
        return;
    }

    // 调用JSON解析函数
    parseAndHandleControlCommand(receivedData);
}

/**
 * @brief 初始化ESP-NOW通讯模块
 * @note 包含基本参数设置、回调注册、广播设备初始化
 */
void EspNow_Init()
{
    // 初始化主机信息结构体
    initWiFiInfo(&host_ap_info);

    // 初始化ESP-NOW
    esp_err_t ret = esp_now_init();
    if (ret != ESP_OK)
    {
        switch (ret)
        {
        case ESP_ERR_ESPNOW_NOT_INIT:
            Serial.println("ESP-NOW初始化失败: WiFi未初始化");
            break;
        case ESP_ERR_ESPNOW_INTERNAL:
            Serial.println("ESP-NOW初始化失败: 内部错误");
            break;
        case ESP_ERR_ESPNOW_NO_MEM:
            Serial.println("ESP-NOW初始化失败: 内存不足");
            break;
        case ESP_ERR_ESPNOW_IF:
            Serial.println("ESP-NOW初始化失败: 接口错误");
            break;
        default:
            Serial.printf("ESP-NOW初始化失败，未知错误: 0x%x\n", ret);
            break;
        }
        return; // 或者根据实际情况处理错误
    }

    // 搜索并且添加主机设备
    syncESPNOWChannel();

    // 添加对等设备（广播地址）
    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, broadcastAddr, 6);
    peerInfo.channel = 1;
    peerInfo.encrypt = false;
    esp_now_add_peer(&peerInfo);
    Serial.println("ESP-NOW广播设备配置完成");

    // 配置回调函数
    void espnow_config_callbacks();
}

/**
 * @brief 配置ESP-NOW回调函数
 * @note 注册发送和接收回调
 */
void espnow_config_callbacks()
{
    // 注册发送回调函数
    esp_err_t ret = esp_now_register_send_cb(OnDataSent);
    if (ret != ESP_OK)
    {
        Serial.printf("发送回调函数注册失败，错误代码: 0x%x\n", ret);
    }

    // 注册接收回调函数
    ret = esp_now_register_recv_cb(OnDataRecv);
    if (ret != ESP_OK)
    {
        Serial.printf("接收回调函数注册失败，错误代码: 0x%x\n", ret);
    }
    Serial.println("ESP-NOW回调函数注册完成");
}

//====================|OTA功能管理|====================//
void ota_init()
{
    ArduinoOTA.setHostname("Light_box");
    // ArduinoOTA.setPassword("123");

    ArduinoOTA
        .onStart([]()
                 {
      String type;
      if (ArduinoOTA.getCommand() == U_FLASH)
        type = "sketch";
      else  // U_SPIFFS
        type = "filesystem";

      // NOTE: if updating SPIFFS this would be the place to unmount SPIFFS using SPIFFS.end()
      Serial.println("Start updating " + type); })
        .onEnd([]()
               { Serial.println("\nEnd"); })
        .onProgress([](unsigned int progress, unsigned int total)
                    { Serial.printf("Progress: %u%%\r", (progress / (total / 100))); })
        .onError([](ota_error_t error)
                 {
      Serial.printf("Error[%u]: ", error);
      if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
      else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
      else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
      else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
      else if (error == OTA_END_ERROR) Serial.println("End Failed"); });

    ArduinoOTA.begin();
}

/**
 * @brief 使能Blinker任务运行
 * @note 给出信号量，允许Blinker任务初始化并运行
 */
void enable_blinker_task()
{
    if (blinker_enable_semaphore != NULL)
    {
        BaseType_t result = xSemaphoreGive(blinker_enable_semaphore);
        if (result == pdTRUE)
        {
            Serial.println("[Blinker] 使能信号已发出，任务将开始运行");
        }
        else
        {
            Serial.println("[Blinker] 警告: 使能信号发出失败");
        }
    }
    else
    {
        Serial.println("[Blinker] 错误: 使能信号量未创建");
    }
}
// 网络连接模式配置变量
static uint8_t blinker_enabled = false;    // 点灯科技云服务平台连接使能
static uint8_t wifi_enabled = false;       // 本地WiFi网络连接功能使能
static uint8_t connect_to_host_ap = false; // 网络连接目标选择：true=主机专用AP，false=常规路由器
void network_setup()
{
    Serial.println("[WiFi网络服务] 开始初始化...");

    // 等待存储初始化完成事件
    if (system_events != NULL)
    {
        EventBits_t bits = xEventGroupWaitBits(
            system_events,
            EVENT_STORAGE_INIT_DONE,
            pdFALSE,        // 不清除事件位
            pdTRUE,         // 等待所有指定位置位
            portMAX_DELAY); // 无限期等待

        if (bits & EVENT_STORAGE_INIT_DONE)
        {
            Serial.println("[WiFi网络服务] 存储系统已就绪,开始初始化WiFi网络服务...");
        }
    }
    else
    {
        Serial.println("[WiFi网络服务] 事件组未创建，直接初始化...");
        // 原有的传感器初始化代码
    }

    //==--==|统一设置WiFi模式|==--==//
    WiFi.mode(WIFI_STA);
    // WiFi.begin(ssid, password);//警告：由wifi_multi.run()负责连接WiFi和保持连接，所以不使用这句，不能共存

    //==--==|初始化ESPNOW|==--==//
    EspNow_Init();

    Serial.println("ESP-NOW初始化成功");

    //==--==|读取设置并处理WiFi连接|==--==//

    // 获取Flash储存的设置，决定是否启用点灯科技运行任务
    int blinker_enable_setting = sf_table.readInt(STORAGE_BLINKER_ENABLE);
    // 如果储存的值不合法，则替换为默认值
    if (blinker_enable_setting != 0 && blinker_enable_setting != 1)
    {
        blinker_enable_setting = BLINKER_ENABLE_DEFAULT; // 使用默认值
        sf_table.write(STORAGE_BLINKER_ENABLE, blinker_enable_setting);
    }
    if (blinker_enable_setting == 1)
    {
        blinker_enabled = 1;
    }
    else
    {
        // 如果不运行点灯科技，则读取WiFi连接设置，并且手动管理WiFi连接

        //  读取WiFi连接设置
        wifi_enabled = sf_table.readInt(STORAGE_NETWORK_CONNECT_WIFI);
        // 如果储存的值不合法，则替换为默认值
        if (wifi_enabled != 0 && wifi_enabled != 1)
        {
            wifi_enabled = CONNECT_WIFI_DEFAULT; // 使用默认值
            sf_table.write(STORAGE_NETWORK_CONNECT_WIFI, wifi_enabled);
        }
        // 读取是否连接主机AP热点网络设置
        connect_to_host_ap = sf_table.readInt(STORAGE_NETWORK_CONNECT_TO_AP);
        // 如果储存的值不合法，则替换为默认值
        if (connect_to_host_ap != 0 && connect_to_host_ap != 1)
        {
            connect_to_host_ap = CONNECT_TO_AP_DEFAULT; // 使用默认值
            sf_table.write(STORAGE_NETWORK_CONNECT_TO_AP, connect_to_host_ap);
        }
    }

    // 根据设置决定是否启用点灯科技任务运行 以及如何运行WiFi连接
    if (blinker_enabled)
    {
        // 启用点灯科技任务，并且由点灯科技来管理WiFi连接
        enable_blinker_task();
        Serial.println("[WiFi网络服务] 启用Blinker模式");

        // Blinker模式下，连接状态由Blinker管理
        if (system_events != NULL)
        {
            xEventGroupSetBits(system_events, EVENT_WIFI_ENABLED);
        }
    }
    else
    {
        // 未启用点灯科技，使用WiFi列表库手动管理WiFi连接
        if (wifi_enabled)
        {
            // 设置WiFi启用事件
            if (system_events != NULL)
            {
                xEventGroupSetBits(system_events, EVENT_WIFI_ENABLED);
            }

            // 根据connect_to_ap标志选择不同的WiFi连接模式
            if (connect_to_host_ap)
            {
                // 连接主机AP热点网络（单一网络）
                smart_dorm_wifi_multi.addAP(ssid_Host_AP, password_Host_AP);
                Serial.println("Connecting to Host AP...");

                // 设置主机AP事件
                if (system_events != NULL)
                {
                    xEventGroupSetBits(system_events, EVENT_WIFI_HOST_AP);
                }
            }
            else
            {
                // 连接通用WiFi网络（多网络列表）
                smart_dorm_wifi_multi.addAP(ssid1, password1);
                smart_dorm_wifi_multi.addAP(ssid2, password2);
                smart_dorm_wifi_multi.addAP(ssid3, password3);
                Serial.println("Connecting to WiFi (multi-AP list)...");
            }

            // 执行WiFi连接
            Serial.println("Connecting to WiFi...");
            uint8_t status = smart_dorm_wifi_multi.run(10000); // 30秒超时

            if (WiFi.status() == WL_CONNECTED)
            {
                Serial.println("");
                Serial.print("WiFi connected to: ");
                Serial.print(WiFi.SSID());
                Serial.print(" IP address: ");
                Serial.println(WiFi.localIP());

                // 只有连接路由器/手机时才启用OTA
                if (!connect_to_host_ap)
                {
                    ota_init();
                    Serial.println("[OTA] OTA服务已启用");
                }
                Serial.printf("[UDP] UDP服务在 %d 端口开启\n", localPort);
            }
            else
            {
                Serial.println("\n[WiFi] 连接失败！");
            }
        }
        else
        {
            Serial.println("[网络] WiFi连接已禁用");
        }
    }
    //==--==|初始化工具库|==--==//
    heartLink.begin(onTransmit);
    // 异步UDP通讯组件库，启用WiFi后可以使用
    // 满足以下条件之一时开启UDP服务：
    // 1. 启用了Blinker模式
    // 2. 启用了WiFi连接（无论是连接路由器还是主机AP）
    if (blinker_enabled || wifi_enabled)
    {
        sf_udp.begin(localPort, udpDataCallback);
        Serial.println("[UDP] UDP服务已开启");
    }

    // 初始化完成，设置事件标志
    if (system_events != NULL)
    {
        xEventGroupSetBits(system_events, EVENT_NETWORK_CONNECTED);
        Serial.println("[WiFi网络服务] 初始化完成，已通知系统");
    }
    else
    {
        Serial.println("[WiFi网络服务] 初始化完成，但事件组未创建");
    }
}

// 5ms
void network_update()
{
    ArduinoOTA.handle();

    // 如果点灯科技运行未启用，并且连接AP网络启用，则维护WiFi连接
    static uint8_t last_wifi_status = WL_DISCONNECTED;
    // WiFi连接维护条件：
    // 1. 未启用Blinker（因为Blinker有自己的WiFi管理）
    // 2. 启用了WiFi连接（connect_wifi为true）
    // 满足这两个条件时才需要手动维护WiFi连接
    if (!blinker_enabled && wifi_enabled)
    {
        // 调用run()进行连接维护
        uint8_t current_status = smart_dorm_wifi_multi.run();

        // 状态变化检测
        if (current_status != last_wifi_status)
        {
            last_wifi_status = current_status;

            switch (current_status)
            {
            case WL_CONNECTED:
                Serial.println("[WiFi] 已连接");
                break;

            case WL_CONNECT_FAILED:
                Serial.println("[WiFi] 连接失败");
                break;

            case WL_DISCONNECTED:
                Serial.println("[WiFi] 已断开");
                break;

            case WL_IDLE_STATUS:
                Serial.println("[WiFi] 空闲状态");
                break;

            default:
                Serial.printf("[WiFi] 状态: %d\n", current_status);
                break;
            }
        }

        // 如果断开连接，run()已经在内部尝试重连
        // 不需要额外delay，因为run()内部有处理
    }

    // 心跳软件定时器，时间太长会导致更新不及时，太短会导致CPU占用过高
    static uint32_t errorPrintTimer;
    // 每隔1秒运行一次心跳管理系统,(uint32_t)(millis() - errorPrintTimer)作用为防止millis()溢出
    if ((uint32_t)(millis() - errorPrintTimer) >= 1000)
    {
        errorPrintTimer = millis();

        // 运行心跳管理系统
        SF_HeartLink_Error heartLinkResult = heartLink.run();

        // 处理心跳管理系统返回的错误码
        if (heartLinkResult == SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET)
        {
            Serial.println("心跳包传输回调函数未设置，无法发送定时心跳包");
        }
        else if (heartLinkResult == SF_HEARTLINK_ERROR_DEVICE_TIMEOUT)
        {
            Serial.println("有设备因心跳超时被移除");
        }
        else if (heartLinkResult == SF_HEARTLINK_ERROR_SEND_FAIL)
        {
            Serial.println("定时心跳包广播发送失败");
        }
    }

    static uint32_t host_comm_timer = 0;
    if ((uint32_t)(millis() - host_comm_timer) >= 5000)
    {
        host_comm_timer = millis();
        // 维护主机通讯
        establishHostCommunication();
    }
}
