#include "outdoor_sensor.h"     //户外传感器主控头文件
#include "peripheral_manager.h" // 外设控制头文件

//==--==|系统库|==--==//
#include <WiFi.h>
#include <WiFiMulti.h>  // 列表WiFi连接库
#include <ArduinoOTA.h> // OTA远程升级库
#include <Arduino_json.h>

#include "esp_wifi.h"
#include <esp_now.h>

//==--==|个人工具库|==--==//
#include "SF_HeartLink.h" //网络心跳管理库
#include "SF_UDP_ESP32.h" //UDP通讯库

//====================|睡眠设置|====================//
#define SLEEP_DURATION_MS 180000 // 工作循环睡眠时间（毫秒）- 180秒
#define WAKEUP_SEND_DELAY_MS 1   // 唤醒后发送前的延时（毫秒）
#define SEND_COMPLETE_DELAY_MS 9 // 发送完成后的延时（毫秒）

//====================|扫描设置|====================//
#define SCAN_RETRY_INTERVAL_MS 180000 // 扫描重试间隔ms
#define SCAN_MAX_RETRY_COUNT 100      // 扫描最大重试次数
#define SCAN_DEEP_SLEEP_SECONDS 600   // 扫描失败后深度睡眠时间 s秒
#define SCAN_PER_CHANNEL_MS 200       // 每信道扫描时间200ms

//====================|WiFi网络设置|====================//

const char *ssid1 = "ABCD-";
const char *password1 = "123456789-";

const char *ssid2 = "SmartDorm_Control";
const char *password2 = "123456789";

const char *ssid3 = "CMCC-ttzT——";
const char *password3 = "usue9745——";

uint16_t localPort = 54321; // 定义端口
WiFiMulti wifiMulti;        // WiFiMulti对象，用于管理多个WiFi连接

uint8_t broadcastAddr[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}; // 广播地址

// 全局变量记录主机信息
uint8_t hostMacAddr[6] = {0}; // 主机MAC地址
int hostChannel = 0;          // 主机信道
bool hostFound = false;       // 是否找到主机
String hostSSID = "";         // 主机SSID

//====================|网络心跳管理设置|====================//
/**
 * @brief 构建并发送传感器数据回复
 */
// void sendSensorDataResponse()
// {
//     // 获取传感器数据（直接从结构体读取）
//     float temperature = sht40_get_temperature();
//     float humidity = sht40_get_humidity();
//     float light_level = bh1750_get_light_level();

//     // 构建JSON回复消息
//     String response = "{";
//     response += "\"sensor_data\":{";
//     response += "\"sensors\":{";

//     // 温度数据
//     response += "\"temp\":" + String(temperature, 1) + ",";

//     // 湿度数据
//     response += "\"humi\":" + String(humidity, 1) + ",";

//     // 光照数据
//     response += "\"lux\":" + String(light_level, 0);

//     response += "}";
//     response += "}";
//     response += "}";

//     // 发送回复消息
//     Serial.println("[回复] 发送传感器数据");
//     Serial.println("[回复] JSON数据: " + response);

//     // 使用heartLink发送回复到所有Im_host_box设备
//     heartLink.sendToDeviceType("Im_host_box", response.c_str());
// }
/**
 * @brief 解析和处理JSON控制指令
 * @param jsonString 要解析的JSON字符串
 * @return bool 解析和处理是否成功
 */
// bool parseAndHandleControlCommand(String jsonString)
// {
//     // 尝试解析JSON控制指令
//     JSONVar jsonData = JSON.parse(jsonString);

//     // 检查JSON解析是否成功
//     if (JSON.typeof(jsonData) == "undefined")
//     {
//         Serial.println("JSON解析失败,忽略此消息");
//         return false;
//     }

//     // 检查是否存在sensor_control_command对象
//     if (jsonData.hasOwnProperty("sensor_control_command"))
//     {
//         JSONVar commandObj = jsonData["sensor_control_command"];
//         bool hasQuery = false;

//         // 检查是否存在query查询指令
//         if (commandObj.hasOwnProperty("query"))
//         {
//             String queryType = (const char *)commandObj["query"];

//             if (queryType == "sensors")
//             {
//                 Serial.println("[查询] 接收到传感器数据查询指令");
//                 sendSensorDataResponse();
//                 hasQuery = true;
//             }
//             else
//             {
//                 Serial.printf("[查询] 错误: 未知的查询类型 '%s'\n", queryType.c_str());
//             }
//         }

//         // 如果没有任何有效指令
//         if (!hasQuery)
//         {
//             Serial.println("[控制] 消息中未找到有效的查询指令");
//             return false;
//         }

//         return true;
//     }
//     else
//     {
//         Serial.println("JSON中未找到sensor_control_command对象，忽略此消息");
//         return false;
//     }
// }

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
// SF_HeartLink_Error onTransmit(String data, int16_t number, String type, IPAddress ip, String mac)
// {
//     // 设备类型为ALL_DEVICES时，表示库定时自动调用的广播心跳包，需要自己实现广播功能，默认广播地址可在cpp文件中查看和修改
//     // 默认广播地址定义
//     // BROADCAST_IP(255, 255, 255, 255);
//     // BROADCAST_MAC = "FF:FF:FF:FF:FF:FF";
//     if (type == "ALL_DEVICES")
//     {
//         // 在此实现广播数据包发送逻辑，例如使用UDP向广播地址发送数据
//         // Serial.printf("广播数据包:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
//         return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者发送失败SF_HEARTLINK_ERROR_SEND_FAIL
//     }

//     // 其他情况直接向指定IP和MAC地址发送数据包,对于向多个同类型设备发送信息，回调函数会无延时调用多次，请自行处理发送间隔
//     else
//     {
//         // 向STA主机发送数据包
//         sf_udp.sendData(localPort, data.c_str(), TCPIP_ADAPTER_IF_STA, ip.toString());

//         Serial.printf("发送数据包->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
//         return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者SF_HEARTLINK_ERROR_SEND_FAIL
//     }

//     // 回调函数被调用时，请确保在任何情况下都有返回值，否则会导致程序崩溃。
//     return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者发送失败SF_HEARTLINK_ERROR_SEND_FAIL
// }

// //====================|UDP通讯设置|====================//
// // UDP接收到数据后的回调函数
// void udpDataCallback(String data, String remoteIp, String localIp)
// {
//     Serial.print("Recive UDP message Success: ");
//     Serial.print("From IP: " + remoteIp + " To Local IP: " + localIp + " Data: ");
//     Serial.println(data);

//     IPAddress ip_;
//     ip_.fromString(remoteIp);
//     String mac = "0"; // UDP信息不包含MAC地址，置0

//     // 如果收到主机设备的广播地址255.255.255.255心跳请求
//     // 检查当前列表是否有活跃的Im_host_box设备
//     // 如果有活跃设备，忽略此次请求
//     // 如果没有活跃设备，随机延时后响应请求，进行双向注册
//     IPAddress broadcastIp(255, 255, 255, 255);
//     if (data == "Im_host_box" && localIp == broadcastIp.toString())
//     {
//         bool isActive = false;
//         SF_HeartLink_Error status = heartLink.isDeviceTypeActive("Im_host_box");
//         switch (status)
//         {
//         case SF_HEARTLINK_ERROR_DEVICE_ACTIVE:
//             isActive = true;
//             Serial.println("设备状态: 类型'Im_host_box'的设备中有活跃设备");
//             break;
//         case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
//             Serial.println("设备状态: 找到类型'Im_host_box'的设备但都不活跃");
//             break;
//         case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
//             Serial.println("设备状态: 未找到类型'Im_host_box'的任何设备");
//             break;
//         default:
//             Serial.printf("查询状态: 未知错误码 %d\r\n", status);
//             break;
//         }

//         if (isActive)
//         {
//             Serial.println("已有主机设备活跃，忽略此次广播请求");
//             return; // 已有主机设备活跃，忽略此次广播请求
//         }

//         // 随机延时100-3000ms，防止多个设备同时回复时UDP数据包冲突
//         delay(random(100, 3000));
//         // 双向注册
//         heartLink.inspectDevice(data, ip_, mac);                         // 添加或者更新设备列表
//         heartLink.sendToDeviceType("Im_host_box", "outdoor_sensor_box"); // 向列表中的所有Im_host_box设备发送我是light_box设备的消息
//         Serial.println("已响应Im_host_box的注册广播心跳请求");
//         return;
//     }

//     // 如果收到设备的指定心跳请求
//     else if (data == "Im_host_box" && localIp == WiFi.localIP().toString())
//     {
//         // 更新双方设备列表
//         heartLink.inspectDevice(data, ip_, mac);                         // 添加或者更新设备列表
//         heartLink.sendToDeviceType("Im_host_box", "outdoor_sensor_box"); // 向列表中的所有Im_host_box设备发送我是light_box设备的消息
//         Serial.println("已响应Im_host_box的单向心跳请求");
//         return;
//     }
//     else
//     {
//         // 调用独立的JSON解析函数
//         parseAndHandleControlCommand(data);
//     }
// }

//====================|ESPNWO通讯设置|====================//
// 在全局变量区域添加
static bool last_send_success = true;
static int send_fail_count = 0;
static const int MAX_FAIL_COUNT = 3; // 最大失败次数

// 修改OnDataSent回调函数
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status)
{
    last_send_success = (status == ESP_NOW_SEND_SUCCESS);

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

    if (!last_send_success)
    {
        send_fail_count++;
        Serial.printf("[错误] 发送失败计数: %d/%d\n", send_fail_count, MAX_FAIL_COUNT);
    }
    else
    {
        send_fail_count = 0; // 成功时重置失败计数
    }
}

// 接收回调函数
void OnDataRecv(const esp_now_recv_info_t *recv_info, const uint8_t *data, int data_len)
{
    // 只获取发送方MAC（兼容旧版本逻辑）
    const uint8_t *mac_addr = recv_info->src_addr;

    Serial.print("ESP-NOW收到数据，来自MAC: ");
    for (int i = 0; i < 6; i++)
    {
        Serial.printf("%02X", mac_addr[i]);
        if (i < 5)
            Serial.print(":");
    }
    Serial.print("，数据长度: ");
    Serial.print(data_len);
    Serial.print("，内容: ");
    Serial.write(data, data_len);
    Serial.println();

    // 原有的数据处理逻辑保持不变
}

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
 * @brief 添加对等设备到ESP-NOW
 * @return bool 是否成功添加
 */
bool addPeersToEspNow()
{
    if (!hostFound)
    {
        Serial.println("[添加] 错误：未找到主机信息");
        return false;
    }

    // 添加主机设备
    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, hostMacAddr, 6);
    peerInfo.channel = hostChannel;
    peerInfo.encrypt = false;

    esp_err_t result = esp_now_add_peer(&peerInfo);
    if (result == ESP_OK)
    {
        Serial.println("[添加] 主机设备添加成功");

        // 同时添加广播地址作为备用
        esp_now_peer_info_t broadcastPeer = {};
        memcpy(broadcastPeer.peer_addr, broadcastAddr, 6);
        broadcastPeer.channel = hostChannel;
        broadcastPeer.encrypt = false;
        esp_now_add_peer(&broadcastPeer);
        Serial.println("[添加] 广播地址添加成功");

        return true;
    }
    else
    {
        Serial.printf("[添加] 主机设备添加失败，错误码: %d\n", result);
        return false;
    }
}
/**
 * @brief 扫描并记录SmartDorm_Control主机信息
 * @return bool 是否成功找到主机
 *
 * 扫描优化说明：
 * - 扫描时间从3000ms/信道减少到300ms/信道
 * - 室外环境干扰少，300ms足够捕获2-3个信标帧（标准间隔100ms）
 * - 扫描13个信道总时间从39秒减少到3.9秒
 * - 功耗降低约90%
 */
bool scanAndRecordHost()
{
    static int total_scan_count = 0; // ✅ 正确：扫描计数应该在这里
    total_scan_count++;

    Serial.println("\n[扫描] 开始快速扫描SmartDorm_Control主机...");

    // 定义扫描配置结构体（只在函数内部使用）
    struct ScanConfig
    {
        bool async_mode = false;                           // 异步模式
        bool show_hidden = false;                          // 显示隐藏网络
        bool passive_scan = false;                         // 被动扫描模式
        uint32_t max_ms_per_channel = SCAN_PER_CHANNEL_MS; // 使用宏定义
        uint8_t channel = 0;                               // 扫描所有信道
    };

    // 创建并配置结构体实例
    ScanConfig config;
    config.async_mode = false;                       // 同步模式，扫描完成才返回
    config.show_hidden = true;                       // 显示隐藏网络（以防主机隐藏）
    config.passive_scan = false;                     // 主动扫描更快
    config.max_ms_per_channel = SCAN_PER_CHANNEL_MS; // 使用宏定义
    config.channel = 0;                              // 扫描所有信道（2.4GHz的1-13信道）

    Serial.printf("[扫描] 配置：主动扫描，%dms/信道，扫描所有信道\n", config.max_ms_per_channel);

    // 使用配置执行快速扫描
    int numNetworks = WiFi.scanNetworks(
        config.async_mode,
        config.show_hidden,
        config.passive_scan,
        config.max_ms_per_channel,
        config.channel);

    Serial.printf("[扫描] 扫描完成，发现 %d 个网络\n", numNetworks);

    // 寻找信号最强的SmartDorm_Control网络
    int bestRSSI = -1000;
    int bestIndex = -1;
    int foundCount = 0;

    for (int i = 0; i < numNetworks; ++i)
    {
        String ssid = WiFi.SSID(i);

        // 检查是否为SmartDorm_Control开头的网络
        if (ssid.startsWith("SmartDorm_Control"))
        {
            foundCount++;
            int rssi = WiFi.RSSI(i);
            int channel = WiFi.channel(i);

            Serial.printf("[扫描] 发现目标网络 #%d: %s, 信道:%d, 信号:%d dBm\n",
                          foundCount, ssid.c_str(), channel, rssi);

            // 选择信号最强的网络
            if (rssi > bestRSSI)
            {
                bestRSSI = rssi;
                bestIndex = i;
            }
        }
    }

    if (bestIndex == -1)
    {
        Serial.println("[扫描] 未找到SmartDorm_Control开头的网络");
        // 清理扫描结果释放内存
        WiFi.scanDelete();
        return false;
    }

    Serial.printf("[扫描] 共找到 %d 个目标网络，选择信号最强的\n", foundCount);

    // 记录主机信息
    hostSSID = WiFi.SSID(bestIndex);
    hostChannel = WiFi.channel(bestIndex);

    // 获取MAC地址字符串并转换为字节数组
    String macStr = WiFi.BSSIDstr(bestIndex);
    sscanf(macStr.c_str(), "%2hhx:%2hhx:%2hhx:%2hhx:%2hhx:%2hhx",
           &hostMacAddr[0], &hostMacAddr[1], &hostMacAddr[2],
           &hostMacAddr[3], &hostMacAddr[4], &hostMacAddr[5]);

    hostFound = true;

    // 打印找到的主机信息
    Serial.println("\n[扫描] 找到最强信号主机:");
    Serial.printf("  SSID: %s\n", hostSSID.c_str());
    Serial.printf("  MAC: %s\n", macStr.c_str());
    Serial.printf("  信道: %d\n", hostChannel);
    Serial.printf("  信号强度: %d dBm\n", bestRSSI);
    Serial.printf("  扫描时间: ~%dms × 13信道 ≈ 3.9秒\n", config.max_ms_per_channel);

    // 清理扫描结果释放内存
    WiFi.scanDelete();
    return true;
}

bool send_sensor_data_via_espnow()
{
    if (!hostFound)
    {
        Serial.println("[ESP-NOW] 未找到主机");
        return false;
    }

    // 获取传感器数据
    extern float sht40_get_temperature();
    extern float sht40_get_humidity();
    extern float bh1750_get_light_level();

    float temperature = sht40_get_temperature();
    float humidity = sht40_get_humidity();
    float light_level = bh1750_get_light_level();

    // 构建JSON传感器数据
    String sensorData = "{";
    sensorData += "\"sensor_data\":{";
    sensorData += "\"sensors\":{";
    sensorData += "\"temp\":" + String(temperature, 1) + ",";
    sensorData += "\"humi\":" + String(humidity, 1) + ",";
    sensorData += "\"lux\":" + String(light_level, 0);
    sensorData += "}";
    sensorData += "}";
    sensorData += "}";

    // 重置发送状态标记
    last_send_success = true; // 先假设成功

    // 发送传感器数据
    esp_err_t result = esp_now_send(hostMacAddr, (uint8_t *)sensorData.c_str(), sensorData.length());

    if (result == ESP_OK)
    {
        Serial.println("[ESP-NOW] 传感器数据调用发送成功");
        Serial.printf("[ESP-NOW] 数据内容: %s\n", sensorData.c_str());

        return last_send_success;
    }
    else
    {
        Serial.printf("[ESP-NOW] 传感器数据发送失败，错误码: %d\n", result);
        send_fail_count++;
        return false;
    }
}

void enter_light_sleep()
{
    Serial.println("[睡眠] 准备进入浅度睡眠...");
    Serial.printf("[睡眠] 当前工作循环睡眠时间: %d 秒\n", SLEEP_DURATION_MS / 1000);
    pinMode(19, OUTPUT);
    digitalWrite(19, LOW); // 关闭指示LED

    // 检查是否需要重新检索主机
    if (send_fail_count >= MAX_FAIL_COUNT)
    {
        Serial.println("[恢复] 发送失败次数过多，重新检索主机...");

        // 断开连接
        esp_now_deinit();
        WiFi.disconnect(true);

        // 重新扫描主机
        hostFound = false;
        if (scanAndRecordHost())
        {
            Serial.println("[恢复] 重新找到主机");
            send_fail_count = 0;                     // 重置失败计数 ✅ 应该在这里重置
            Serial.println("[恢复] 失败计数已重置"); // ✅ 添加提示

            // 重新初始化ESP-NOW
            if (esp_now_init() == ESP_OK)
            {
                esp_now_register_send_cb(OnDataSent);
                esp_now_register_recv_cb(OnDataRecv);

                if (addPeersToEspNow())
                {
                    Serial.println("[恢复] 网络重新初始化成功");
                }
            }
        }
        else
        {
            Serial.println("[恢复] 未找到主机，保持睡眠");
        }
    }

    // 保存当前主机信息
    uint8_t savedMacAddr[6];
    int savedChannel = hostChannel;
    bool savedHostFound = hostFound;
    memcpy(savedMacAddr, hostMacAddr, 6);

    // 断开连接准备睡眠
    if (savedHostFound)
    {
        esp_now_deinit();
        WiFi.disconnect(true);
        WiFi.mode(WIFI_OFF);
    }

    // 设置唤醒定时器（自动将毫秒转换为微秒）
    esp_sleep_enable_timer_wakeup(SLEEP_DURATION_MS * 1000ULL);

    Serial.printf("[睡眠] 进入浅度睡眠，%d秒后唤醒...\n", SLEEP_DURATION_MS / 1000);
    Serial.flush();

    esp_light_sleep_start();

    // 唤醒后的处理
    Serial.println("[睡眠] 从浅度睡眠唤醒，重新初始化网络...");

    if (savedHostFound)
    {
        WiFi.mode(WIFI_STA);

        // 设置信道
        esp_wifi_set_channel(savedChannel, WIFI_SECOND_CHAN_NONE);

        // 重新初始化ESP-NOW
        if (esp_now_init() == ESP_OK)
        {
            esp_now_register_send_cb(OnDataSent);
            esp_now_register_recv_cb(OnDataRecv);

            // 重新添加对等设备
            esp_now_peer_info_t peerInfo = {};
            memcpy(peerInfo.peer_addr, savedMacAddr, 6);
            peerInfo.channel = savedChannel;
            peerInfo.encrypt = false;

            if (esp_now_add_peer(&peerInfo) == ESP_OK)
            {
                Serial.println("[恢复] ESP-NOW对等设备重新添加成功");
                hostFound = true;
                hostChannel = savedChannel;
                memcpy(hostMacAddr, savedMacAddr, 6);
            }
            else
            {
                Serial.println("[恢复] ESP-NOW对等设备添加失败");
                hostFound = false;
                send_fail_count++;
            }
        }
    }
}

void network_setup()
{
    Serial.begin(115200);

    //==--==|初始化WiFi|==--==//
    // wifiMulti.addAP(ssid1, password1);
    // wifiMulti.addAP(ssid2, password2);
    // wifiMulti.addAP(ssid3, password3);

    WiFi.mode(WIFI_STA);
    // WiFi.begin(ssid, password);//警告：由wifiMulti.run()负责连接WiFi和保持连接，所以不使用这句，不能共存

    // 循环扫描直到找到主机，扫描间隔使用浅度睡眠节省功耗
    Serial.println("\n[初始化] 开始寻找主机...");

    int retry_count = 0;

    while (!scanAndRecordHost())
    {
        retry_count++;

        if (retry_count >= SCAN_MAX_RETRY_COUNT)
        {
            Serial.printf("\n[初始化] 错误：超过最大重试次数(%d)，进入深度睡眠省电模式\n",
                          SCAN_MAX_RETRY_COUNT);
            Serial.printf("[初始化] 将深度睡眠 %d 秒后重试...\n",
                          SCAN_DEEP_SLEEP_SECONDS);

            // 深度睡眠
            esp_deep_sleep(SCAN_DEEP_SLEEP_SECONDS * 1000000ULL);
            // 程序不会执行到这里
        }

        Serial.printf("[初始化] 第%d次重试未找到主机，进入浅度睡眠 %d 秒...\n",
                      retry_count, SCAN_RETRY_INTERVAL_MS / 1000);

        // 浅度睡眠（使用宏定义）
        esp_sleep_enable_timer_wakeup(SCAN_RETRY_INTERVAL_MS * 1000ULL);
        Serial.flush();
        esp_light_sleep_start();

        Serial.println("[初始化] 从浅度睡眠唤醒，继续扫描...");
    }

    Serial.printf("[初始化] 成功找到主机，重试次数: %d\n", retry_count);

    // 设置为主机信道
    esp_err_t ret = esp_wifi_set_channel(hostChannel, WIFI_SECOND_CHAN_NONE);
    if (ret != ESP_OK)
    {
        Serial.printf("WiFi信道设置失败，错误代码: 0x%x\n", ret);
    }

    // 初始化ESP-NOW
    ret = esp_now_init();
    if (ret != ESP_OK)
    {
        // ... 错误处理代码保持不变
        return;
    }

    Serial.println("ESP-NOW初始化成功");

    // 现在才添加对等设备
    if (!addPeersToEspNow())
    {
        Serial.println("对等设备添加失败");
        return;
    }

    // 注册接收回调函数
    ret = esp_now_register_recv_cb(OnDataRecv);
    if (ret != ESP_OK)
    {
        Serial.printf("接收回调函数注册失败，错误代码: 0x%x\n", ret);
    }

    // 注册发送回调函数
    ret = esp_now_register_send_cb(OnDataSent);
    if (ret != ESP_OK)
    {
        Serial.printf("[初始化] 发送回调函数注册失败，错误代码: 0x%x\n", ret);
    }
    Serial.println("ESP-NOW回调函数注册完成");

    // Serial.println("Connecting Wifi...");
    // while (wifiMulti.run() != WL_CONNECTED)
    // {
    //     Serial.print(".");
    //     delay(500);
    // }

    // Serial.println("");
    // Serial.print("WiFi connected to:");
    // Serial.println(WiFi.SSID());
    // Serial.print("IP address: ");
    // Serial.println(WiFi.localIP());

    //==--==|初始化工具库|==--==//
    // heartLink.begin(onTransmit);
    // sf_udp.begin(localPort, udpDataCallback); // UDP通讯库
    Serial.println("Ready");
    // Serial.printf("   UDP服务在 %d 端口开启\n", localPort);
}
/**
 * @brief 网络更新主循环 - 负责控制睡眠、唤醒、发送数据的完整循环
 *
 * 工作流程：
 * 1. 首次运行：直接发送数据 → 短暂延时 → 进入睡眠
 * 2. 后续循环：唤醒 → 延时稳定 → 发送数据 → 延时确认 → 再次睡眠
 * 3. 使用宏定义的时间参数控制各阶段时长
 */
void network_update()
{
    static bool first_run = true; // 首次运行标志

    //=========================| 首次运行 |=========================//
    if (first_run)
    {
        first_run = false; // 清除首次运行标志

        Serial.println("[主循环] 首次运行，开始初始化循环...");

        // 1. 发送传感器数据
        Serial.println("[主循环] 发送首次传感器数据...");
        send_sensor_data_via_espnow();

        // 2. 等待数据发送完成并给回调函数执行时间
        Serial.printf("[主循环] 等待 %dms 确保数据发送完成...\n", SEND_COMPLETE_DELAY_MS);
        delay(SEND_COMPLETE_DELAY_MS);

        // 3. 进入浅度睡眠
        Serial.println("[主循环] 首次数据发送完成，准备进入睡眠...");
        enter_light_sleep();
    }

    //=========================| 后续循环 |=========================//
    else
    {
        // 1. 唤醒后等待网络稳定
        Serial.printf("[主循环] 从睡眠唤醒，等待 %dms 让网络稳定...\n", WAKEUP_SEND_DELAY_MS);
        delay(WAKEUP_SEND_DELAY_MS);

        // 2. 发送传感器数据
        Serial.println("[主循环] 发送周期传感器数据...");
        bool send_result = send_sensor_data_via_espnow();

        // 3. 检查发送结果并记录
        if (!send_result)
        {
            Serial.println("[主循环] 发送失败，累计失败次数: " + String(send_fail_count));
            if (send_fail_count >= MAX_FAIL_COUNT)
            {
                Serial.println("[主循环] 失败次数达到阈值，将在下次睡眠前重新检索主机");
            }
        }
        else
        {
            Serial.println("[主循环] 数据发送调用成功");
        }

        // 4. 等待数据发送完成并给回调函数执行时间
        Serial.printf("[主循环] 等待 %dms 确保数据发送完成...\n", SEND_COMPLETE_DELAY_MS);
        delay(SEND_COMPLETE_DELAY_MS);

        // 5. 再次进入浅度睡眠
        Serial.println("[主循环] 周期数据发送完成，准备进入睡眠...");
        enter_light_sleep();
    }
}