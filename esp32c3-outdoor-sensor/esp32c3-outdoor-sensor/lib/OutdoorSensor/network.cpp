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

//====================|WiFi网络设置|====================//

const char *ssid1 = "ABCD";
const char *password1 = "123456789";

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
void sendSensorDataResponse()
{
    // 获取传感器数据（直接从结构体读取）
    float temperature = sht40_get_temperature();
    float humidity = sht40_get_humidity();
    float light_level = bh1750_get_light_level();

    // 构建JSON回复消息
    String response = "{";
    response += "\"sensor_data\":{";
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

    // 检查是否存在sensor_control_command对象
    if (jsonData.hasOwnProperty("sensor_control_command"))
    {
        JSONVar commandObj = jsonData["sensor_control_command"];
        bool hasQuery = false;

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
        if (!hasQuery)
        {
            Serial.println("[控制] 消息中未找到有效的查询指令");
            return false;
        }

        return true;
    }
    else
    {
        Serial.println("JSON中未找到sensor_control_command对象，忽略此消息");
        return false;
    }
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
        // 向STA主机发送数据包
        sf_udp.sendData(localPort, data.c_str(), TCPIP_ADAPTER_IF_STA, ip.toString());

        Serial.printf("发送数据包->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
        return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者SF_HEARTLINK_ERROR_SEND_FAIL
    }

    // 回调函数被调用时，请确保在任何情况下都有返回值，否则会导致程序崩溃。
    return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者发送失败SF_HEARTLINK_ERROR_SEND_FAIL
}

//====================|UDP通讯设置|====================//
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
        heartLink.inspectDevice(data, ip_, mac);                         // 添加或者更新设备列表
        heartLink.sendToDeviceType("Im_host_box", "outdoor_sensor_box"); // 向列表中的所有Im_host_box设备发送我是light_box设备的消息
        Serial.println("已响应Im_host_box的注册广播心跳请求");
        return;
    }

    // 如果收到设备的指定心跳请求
    else if (data == "Im_host_box" && localIp == WiFi.localIP().toString())
    {
        // 更新双方设备列表
        heartLink.inspectDevice(data, ip_, mac);                         // 添加或者更新设备列表
        heartLink.sendToDeviceType("Im_host_box", "outdoor_sensor_box"); // 向列表中的所有Im_host_box设备发送我是light_box设备的消息
        Serial.println("已响应Im_host_box的单向心跳请求");
        return;
    }
    else
    {
        // 调用独立的JSON解析函数
        parseAndHandleControlCommand(data);
    }
}

//====================|ESPNWO通讯设置|====================//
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
void OnDataRecv(const uint8_t *mac_addr, const uint8_t *data, int data_len)
{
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

    // 这里可以添加数据处理逻辑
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
 */
bool scanAndRecordHost()
{
    Serial.println("\n[扫描] 开始扫描SmartDorm_Control主机...");

    // 执行扫描并获取找到的网络数量
    int numNetworks = WiFi.scanNetworks();
    if (numNetworks == 0)
    {
        Serial.println("[扫描] 未发现任何网络。");
        return false;
    }

    // 寻找信号最强的SmartDorm_Control网络
    int bestRSSI = -1000;
    int bestIndex = -1;

    for (int i = 0; i < numNetworks; ++i)
    {
        String ssid = WiFi.SSID(i);

        // 检查是否为SmartDorm_Control开头的网络
        if (ssid.startsWith("SmartDorm_Control"))
        {
            int rssi = WiFi.RSSI(i);
            Serial.printf("[扫描] 发现目标网络: %s, 信号强度: %d dBm\n",
                          ssid.c_str(), rssi);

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
        return false;
    }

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

    // 清理扫描结果释放内存
    WiFi.scanDelete();
    return true;
}
void network_setup()
{
    Serial.begin(115200);

    //==--==|初始化WiFi|==--==//
    wifiMulti.addAP(ssid1, password1);
    wifiMulti.addAP(ssid2, password2);
    wifiMulti.addAP(ssid3, password3);

    WiFi.mode(WIFI_STA);
    // WiFi.begin(ssid, password);//警告：由wifiMulti.run()负责连接WiFi和保持连接，所以不使用这句，不能共存

    // 先扫描记录主机信息
    while (!scanAndRecordHost())
    {
        Serial.println("未找到主机，2秒后重试...");
        delay(2000);
    }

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

    // 注册回调函数
    ret = esp_now_register_send_cb(OnDataSent);
    if (ret != ESP_OK)
    {
        Serial.printf("发送回调函数注册失败，错误代码: 0x%x\n", ret);
    }

    ret = esp_now_register_recv_cb(OnDataRecv);
    if (ret != ESP_OK)
    {
        Serial.printf("接收回调函数注册失败，错误代码: 0x%x\n", ret);
    }

    Serial.println("ESP-NOW回调函数注册完成");

    Serial.println("Connecting Wifi...");
    while (wifiMulti.run() != WL_CONNECTED)
    {
        Serial.print(".");
        delay(500);
    }

    Serial.println("");
    Serial.print("WiFi connected to:");
    Serial.println(WiFi.SSID());
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());

    //==--==|初始化工具库|==--==//
    heartLink.begin(onTransmit);
    sf_udp.begin(localPort, udpDataCallback); // UDP通讯库
    Serial.println("Ready");
    Serial.printf("   UDP服务在 %d 端口开启\n", localPort);
}

void network_update()
{
    ArduinoOTA.handle();
    if (wifiMulti.run() != WL_CONNECTED)
    {
        Serial.println("WiFi not connected!");
        delay(1000);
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

    static uint32_t espNowSendTimer;
    // 每隔5秒通过ESP-NOW发送传感器数据到主机
    if ((uint32_t)(millis() - espNowSendTimer) >= 5000)
    {
        espNowSendTimer = millis();

        if (hostFound)
        {
            // 获取传感器数据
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

            // 发送传感器数据
            esp_err_t result = esp_now_send(hostMacAddr, (uint8_t *)sensorData.c_str(), sensorData.length());

            if (result == ESP_OK)
            {
                Serial.println("[ESP-NOW] 传感器数据发送成功");
                Serial.printf("[ESP-NOW] 数据内容: %s\n", sensorData.c_str());
            }
            else
            {
                Serial.printf("[ESP-NOW] 传感器数据发送失败，错误码: %d\n", result);
            }
        }
        else
        {
            Serial.println("[ESP-NOW] 未找到主机，无法发送传感器数据");
        }
    }
}
