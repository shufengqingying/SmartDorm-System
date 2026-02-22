

#include "smart_terminal.h" // 智能终端头文件
#include "network.h"        // 网络服务头文件

//==--==|系统库|==--==//
#include <WiFi.h>
#include "esp_wifi.h"
#include <esp_now.h>
#include <WiFiMulti.h> // 列表WiFi连接库
#include <Arduino_json.h>

// HMAC消息认证码库
#include "esp_hmac.h"

//==--==|个人工具库|==--==//
#include "SF_HeartLink.h" //网络心跳管理库
#include "SF_UDP_ESP32.h" //UDP通讯库

#include "SF_Log.h" //日志库

#define ENABLE_LOG_INFO 1  // 信息日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关

// 日志标签
#define LOG_TAG "ModuleNetwork"

#if ENABLE_LOG_INFO
#define LOG_INFO(fmt, ...) SF_Log_Info(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(fmt, ...) \
  do                       \
  {                        \
  } while (0)
#endif

#if ENABLE_LOG_WARN
#define LOG_WARN(fmt, ...) SF_Log_Warn(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(fmt, ...) \
  do                       \
  {                        \
  } while (0)
#endif

#if ENABLE_LOG_ERROR
#define LOG_ERROR(fmt, ...) SF_Log_Error(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_ERROR(fmt, ...) \
  do                        \
  {                         \
  } while (0)
#endif

#if ENABLE_LOG_DEBUG
#define LOG_DEBUG(fmt, ...) SF_Log_Debug(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(fmt, ...) \
  do                        \
  {                         \
  } while (0)
#endif

//====================|WiFi网络设置|====================//

const char *ssid1 = "SFQY";
const char *password1 = "123456789";

const char *ssid2 = "ABCD";
const char *password2 = "123456789";

const char *ssid3 = "CMCC-ttzT";
const char *password3 = "usue9745";

// 用于 AP 模式（ESP32 自建热点）
const char *ap_ssid = "SmartDorm_Control";
const char *ap_password = "123456789";

/**
 * @brief WiFi网络配置与状态结构体
 *
 * 功能：
 * - 存储WiFi连接配置
 * - 记录当前连接状态
 * - 提供LVGL显示所需信息
 */
typedef struct
{
  // ========== STA模式配置 ==========
  char sta_ssid[32];     // 要连接的WiFi SSID
  char sta_password[64]; // WiFi密码
  bool sta_enable;       // STA模式是否启用
  bool sta_auto_connect; // 是否自动连接

  // ========== STA模式状态 ==========
  bool sta_connected;      // 是否已连接
  char sta_current_ip[16]; // 当前IP地址 xxx.xxx.xxx.xxx
  int32_t sta_rssi;        // 信号强度
  char sta_status_str[20]; // 状态描述字符串（用于LVGL）

  // ========== AP模式配置 ==========
  char ap_ssid[32];     // AP热点名称
  char ap_password[64]; // AP密码
  IPAddress ap_ip;      // AP固定IP
  IPAddress ap_gateway; // AP网关
  IPAddress ap_subnet;  // AP子网掩码
  bool ap_enable;       // AP模式是否启用

  // ========== AP模式状态 ==========
  uint8_t ap_sta_count;   // 连接的客户端数量
  char ap_status_str[20]; // 状态描述字符串

  // ========== 系统信息 ==========
  uint32_t last_update_time; // 最后更新时间（用于LVGL刷新）
  uint8_t wifi_channel;      // 当前信道
  char wifi_mode_str[10];    // 模式字符串 "STA/AP/AP+STA"

} WifiConfig_Sta_t;

WiFiMulti wifiMulti; // WiFiMulti对象，用于管理多个WiFi连接

uint16_t localPort = 54321;          // 定义端口
IPAddress local_IP(10, 255, 255, 1); // 设置AP网络固定IP地址
IPAddress gateway(10, 255, 255, 1);  // 设置AP网络默认网关
IPAddress subnet(255, 255, 255, 0);  // 设置AP网络子网掩码

uint8_t broadcastAddr[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}; // 广播地址

//====================|网络心跳管理设置|====================//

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

// 数据传输回调函数，用于发送心跳包和数据包
// 当库自动发送心跳包时，type为DEVICE_ALL_DEVICES，此时需要实现广播发送，不需要广播时可以删除并且忽略
// 当用户调用sendToDeviceType发送数据时，type为设备类型字符串，此时可能被多次调用（同一类型多个设备）
SF_HeartLink_Error onTransmit(String data, int16_t number, String type, IPAddress ip, String mac)
{
  // LOG_INFO("心跳包传输回调函数被调用: 数据:%s, 设备数量:%d, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), number, type.c_str(), ip.toString().c_str(), mac.c_str());
  // 设备类型为ALL_DEVICES时，表示库定时自动调用的广播心跳包，需要自己实现广播功能，默认广播地址可在cpp文件中查看和修改
  // 默认广播地址定义
  // BROADCAST_IP(255, 255, 255, 255);
  // BROADCAST_MAC = "FF:FF:FF:FF:FF:FF";
  if (type == DEVICE_ALL_DEVICES)
  {
    // 如果number等于100，表示强制广播搜索所有设备
    if (number == 100)
    {
      sf_udp.sendData(localPort, data.c_str(), TCPIP_ADAPTER_IF_AP);
      LOG_INFO("[WiFi异步UDP通讯服务]按键按下，广播设备心跳请求到AP局域网:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
      vTaskDelay(1000); // 1秒内只能发送一次广播包，避免网络拥堵
      return SF_HEARTLINK_ERROR_SEND_SUCCESS;
    }

    // 在此实现广播数据包发送逻辑，例如使用UDP向广播地址发送数据
    uint8_t is_sent_success = 0;

    // 向无线串口工具请求心跳
    SF_HeartLink_Error sendResult = heartLink.sendToDeviceType(DEVICE_SERIAL_PORT_DEVICE, DEVICE_HOST_BOX);
    if (sendResult == SF_HEARTLINK_ERROR_SEND_SUCCESS)
    {
      is_sent_success = 1;
    }

    // 向舵机灯光控制模块请求心跳
    sendResult = heartLink.sendToDeviceType(DEVICE_LIGHT_BOX, DEVICE_HOST_BOX);
    if (sendResult == SF_HEARTLINK_ERROR_SEND_SUCCESS)
    {
      is_sent_success = 1;
    }

    // 向四路开关模块请求心跳
    sendResult = heartLink.sendToDeviceType(DEVICE_QUAD_POWER_BOX, DEVICE_HOST_BOX);
    if (sendResult == SF_HEARTLINK_ERROR_SEND_SUCCESS)
    {
      is_sent_success = 1;
    }

    // 向户外传感器模块请求心跳
    sendResult = heartLink.sendToDeviceType(DEVICE_OUTDOOR_SENSOR_BOX, DEVICE_HOST_BOX);
    if (sendResult == SF_HEARTLINK_ERROR_SEND_SUCCESS)
    {
      is_sent_success = 1;
    }

    // 如果没有发现任何已注册的设备，则发送到默认广播地址
    if (!is_sent_success)
    {
      sf_udp.sendData(localPort, DEVICE_HOST_BOX, TCPIP_ADAPTER_IF_AP);
      vTaskDelay(1000); // 1秒内只能发送一次广播包，避免网络拥堵
      LOG_INFO("[WiFi异步UDP通讯服务]未发现设备，将自动定时心跳请求广播到主机AP局域网:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
    }

    // LOG_INFO("广播数据包:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
    return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者发送失败SF_HEARTLINK_ERROR_SEND_FAIL
  }

  // 其他情况直接向指定IP和MAC地址发送数据包,对于向多个同类型设备发送信息，回调函数会无延时调用多次，请自行处理发送间隔
  else
  {
    // 检查IP地址是否为0.0.0.0
    if (ip != IPAddress(0, 0, 0, 0))
    {
      // IP不为0.0.0.0，通过UDP发送数据
      sf_udp.sendData(localPort, data.c_str(), TCPIP_ADAPTER_IF_AP, ip.toString());
      LOG_INFO("UDP发送->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n",
               data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());

      vTaskDelay(pdMS_TO_TICKS(50)); // 避免发送过快导致数据包丢失
      return SF_HEARTLINK_ERROR_SEND_SUCCESS;
    }
    else
    {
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
      //     return SF_HEARTLINK_ERROR_NONE;
      //   }
    }
    return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者SF_HEARTLINK_ERROR_SEND_FAIL
  }

  // 回调函数被调用时，请确保在任何情况下都有返回值，否则会导致程序崩溃。
  return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者发送失败SF_HEARTLINK_ERROR_SEND_FAIL
}
/**
 * @brief 解析传感器数据并通过队列发送
 * @param jsonString 要解析的JSON字符串
 */
void parseSensorDataAndSendToQueue(String jsonString)
{
  // 尝试解析JSON数据
  JSONVar jsonData = JSON.parse(jsonString);

  // 检查JSON解析是否成功
  if (JSON.typeof(jsonData) == "undefined")
  {
    // 不是有效的JSON格式，直接返回
    return;
  }

  // 检查是否存在light_control_data对象（灯光控制传感器回传信息）
  if (jsonData.hasOwnProperty("light_control_data"))
  {
    Serial.println("[队列] 检测到灯光控制传感器数据，发送到队列");

    // 将整个data信息发送到队列
    if (sensorDataQueue != NULL)
    {
      char queueData[256];
      strncpy(queueData, jsonString.c_str(), sizeof(queueData) - 1);
      queueData[sizeof(queueData) - 1] = '\0'; // 确保字符串终止

      // 发送到队列（如果队列满则覆盖旧数据）
      if (xQueueOverwrite(sensorDataQueue, queueData) == pdTRUE)
      {
        Serial.println("[队列] 传感器数据成功发送到队列");
      }
      else
      {
        Serial.println("[队列] 发送到队列失败");
      }
    }
    else
    {
      Serial.println("[队列] 错误：传感器数据队列未初始化");
    }
  }
  // 检查是否存在sensor_data对象（户外传感器回传信息）
  else if (jsonData.hasOwnProperty("sensor_data"))
  {
    Serial.println("[队列] 检测到户外传感器数据，发送到队列");

    // 将整个data信息发送到队列
    if (outdoorSensorDataQueue != NULL)
    {
      char queueData[256];
      strncpy(queueData, jsonString.c_str(), sizeof(queueData) - 1);
      queueData[sizeof(queueData) - 1] = '\0'; // 确保字符串终止

      // 发送到队列（如果队列满则覆盖旧数据）
      if (xQueueOverwrite(outdoorSensorDataQueue, queueData) == pdTRUE)
      {
        Serial.println("[队列] 户外传感器数据成功发送到队列");
      }
      else
      {
        Serial.println("[队列] 发送到队列失败");
      }
    }
    else
    {
      Serial.println("[队列] 错误：户外传感器数据队列未初始化");
    }
  }
  // 可以在这里添加其他JSON数据类型的检测
}

/**
 * @brief 根据设备类型字符串、IP地址和MAC地址，添加或更新设备心跳列表
 * @param deviceTypeStr 接收到的设备类型标识字符串
 * @param deviceIpAddress 设备的IP地址
 * @param deviceMacAddress 设备的MAC地址字符串
 * @return 0=非心跳消息，1=心跳消息处理成功，2=心跳列表已满
 */
uint8_t addOrUpdateDeviceHeartbeat(const String &deviceTypeStr, const IPAddress &deviceIpAddress, const String &deviceMacAddress)
{
  // 检查参数合法性
  if (deviceTypeStr == nullptr || deviceMacAddress == nullptr)
  {
    return 0;
  }

  // 检查设备类型字符串长度，超过预分配大小则认为不是心跳数据
  if (deviceTypeStr.length() > DEVICE_TYPE_RESERVE_SIZE)
  {
    return 0;
  }

  if (deviceIpAddress == NULL)
  {
    return 0;
  }

  // 检查MAC地址字符串长度，标准格式 "XX:XX:XX:XX:XX:XX" 为17字符，预留些许空间
  if (deviceMacAddress.length() > MAC_ADDRESS_RESERVE_SIZE)
  {
    return 0;
  }

  // 先检查是否是已知的设备类型，如果不是则返回0
  if (deviceTypeStr != DEVICE_SERIAL_PORT_DEVICE &&
      deviceTypeStr != DEVICE_LIGHT_BOX &&
      deviceTypeStr != DEVICE_QUAD_POWER_BOX &&
      deviceTypeStr != DEVICE_OUTDOOR_SENSOR_BOX)
  {
    return 0; // 非心跳消息
  }

  // 核心设备类型判断与处理逻辑
  SF_HeartLink_Error err = SF_HEARTLINK_ERROR_NONE;
  if (deviceTypeStr == DEVICE_SERIAL_PORT_DEVICE)
  {
    err = heartLink.inspectDevice(deviceTypeStr, deviceIpAddress, deviceMacAddress);
    LOG_INFO("发现无线串口模块，IP:%s, MAC:%s\r\n", deviceIpAddress.toString().c_str(), deviceMacAddress.c_str());
  }
  else if (deviceTypeStr == DEVICE_LIGHT_BOX)
  {
    err = heartLink.inspectDevice(deviceTypeStr, deviceIpAddress, deviceMacAddress);
    LOG_INFO("发现单路灯光控制模块，IP:%s, MAC:%s\r\n", deviceIpAddress.toString().c_str(), deviceMacAddress.c_str());
  }
  else if (deviceTypeStr == DEVICE_QUAD_POWER_BOX)
  {
    err = heartLink.inspectDevice(deviceTypeStr, deviceIpAddress, deviceMacAddress);
    LOG_INFO("发现四路开关模块，IP:%s, MAC:%s\r\n", deviceIpAddress.toString().c_str(), deviceMacAddress.c_str());
  }
  else if (deviceTypeStr == DEVICE_OUTDOOR_SENSOR_BOX)
  {
    err = heartLink.inspectDevice(deviceTypeStr, deviceIpAddress, deviceMacAddress);
    LOG_INFO("发现户外传感器模块，IP:%s, MAC:%s\r\n", deviceIpAddress.toString().c_str(), deviceMacAddress.c_str());
  }

  // 心跳错误码处理打印
  if (err == SF_HEARTLINK_ERROR_NEW_DEVICE_ADDED)
  {
    Serial.print("新设备已添加到心跳列表,");
    LOG_INFO("设备类型:%s,IP:%s,Mac:%s\r\n", deviceTypeStr.c_str(), deviceIpAddress.toString().c_str(), deviceMacAddress.c_str());
    return 1;
  }
  else if (err == SF_HEARTLINK_ERROR_NONE)
  {
    Serial.print("设备心跳已更新,");
    LOG_INFO("设备类型:%s,IP:%s,Mac:%s\r\n", deviceTypeStr.c_str(), deviceIpAddress.toString().c_str(), deviceMacAddress.c_str());
    return 1;
  }
  else if (err == SF_HEARTLINK_ERROR_DEVICE_LIST_FULL)
  {
    Serial.println("心跳列表已满,无法添加新活跃设备,请等待其他设备超时或在头文件新增HeartLinkNumber宏定义的数量");
    return 2;
  }

  return 1; // 其他情况默认为心跳消息处理成功
}

//====================|UDP通讯|====================//

// UDP接收到数据后的回调函数
// data:接收到的数据内容 remoteIp:发送方IP localIp:发送方目标IP,定向发送时为本机IP，广播时为255.255.255.255
void udpDataCallback(String data, String remoteIp, String localIp)
{
  // Serial.print("Recive UDP message Success: ");
  // Serial.print("From IP: ");
  // Serial.print(remoteIp);
  // Serial.print(" To IP: ");
  // Serial.print(localIp);
  // Serial.print(" Data: ");
  // Serial.println(data);

  // IP地址粗判断：只接受10.255.255.xxx网段的数据
  if (!remoteIp.startsWith("10.255.255."))
  {
    LOG_INFO("拒绝非AP网段(10.255.255.xxx)的IP: %s\n", remoteIp.c_str());
    return;
  }

  // 将remoteIp转换为IPAddress对象
  IPAddress senderIpAddress;
  if (!senderIpAddress.fromString(remoteIp))
  {
    LOG_ERROR("IP地址格式错误: %s\n", remoteIp.c_str());
    return;
  }

  // 处理设备心跳
  String senderMacAddress = "00:00:00:00:00:00"; // UDP消息中不包含MAC地址，使用默认值
  uint8_t ret = addOrUpdateDeviceHeartbeat(data, senderIpAddress, senderMacAddress);

  if (ret == 0)
  {
    // 非心跳消息，调用JSON解析函数
    parseSensorDataAndSendToQueue(data);
  }
}

//====================|ESPNWO通讯设置|====================//

/**
 * @brief ESP-NOW数据发送回调函数
 * @param mac_addr 目标设备的MAC地址（6字节数组）
 * @param status 发送状态（成功/失败）
 */
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status)
{
  Serial.print("ESP-NOW发送状态: ");
  Serial.print(status == ESP_NOW_SEND_SUCCESS ? "成功" : "失败");
  Serial.print("，目标MAC: ");
  for (int i = 0; i < 6; i++)
  {
    LOG_INFO("%02X", mac_addr[i]);
    if (i < 5)
      Serial.print(":");
  }
  Serial.println();
}

/**
 * @brief ESP-NOW数据接收回调函数
 * @param src_mac 源设备MAC地址（6字节数组）
 * @param data 接收到的数据指针
 * @param data_len 接收到的数据长度
 */
void OnDataRecv(const uint8_t *src_mac, const uint8_t *data, int data_len)
{
  // Serial.print("ESP-NOW收到数据，来自MAC: ");
  // for (int i = 0; i < 6; i++)
  // {
  //   LOG_INFO("%02X", src_mac[i]);
  //   if (i < 5)
  //     Serial.print(":");
  // }
  // Serial.print("，数据长度: ");
  // Serial.print(data_len);
  // Serial.print("，内容: ");
  // Serial.write(data, data_len);
  // Serial.println();

  // 调用业务函数
  handleEspNowReceivedData(src_mac, data, data_len);
}

/**
 * @brief 从 espNowTxQueue 队列中取出消息并发送（单次，非阻塞）
 *
 * 功能说明：
 * - 非阻塞读取队列，若无消息立即返回
 * - 消息长度超过 ESP-NOW 限制时自动截断（保留1字节安全余量）
 * - 使用广播地址发送，不重试
 *
 * @note 本函数仅发送单条消息，需要循环调用
 */
void processEspNowTxQueue()
{
  if (espNowTxQueue == NULL)
  {
    return;
  }

  EspNowTxMsg_t txMsg;
  // 非阻塞接收：若队列为空，立即返回
  if (xQueueReceive(espNowTxQueue, &txMsg, 0) != pdTRUE)
  {
    return;
  }

  size_t msg_len = strlen(txMsg.data);
  if (msg_len == 0)
  {
    return;
  }

  // 严格遵守 ESP-NOW 长度限制
  size_t send_len = msg_len;
  if (send_len >= ESP_NOW_MAX_DATA_LEN)
  {
    send_len = ESP_NOW_MAX_DATA_LEN - 1; // 确保 < ESP_NOW_MAX_DATA_LEN
    LOG_INFO("[ESPNOW TX] 消息过长 (%u bytes)，截断为 %u bytes\n",
             (unsigned)msg_len, (unsigned)send_len);
  }

  // 发送（广播）
  esp_err_t result = esp_now_send(broadcastAddr, (uint8_t *)txMsg.data, send_len);
  if (result != ESP_OK)
  {
    LOG_INFO("[ESPNOW TX] 发送失败，错误码: 0x%x\n", result);
  }
  // 成功与否都已处理，无需重试（由上层决定是否重发）
}

/**
 * @brief 心跳系统定时任务（每秒执行一次）
 *
 * 功能：
 * - 定时运行心跳管理系统
 * - 处理并输出心跳系统返回的错误码
 *
 * @note 该函数为软定时器实现，需要在主循环中周期性调用
 */
void heartbeatTick()
{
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
}

/**
 * @brief 从Flash存储中恢复WiFi网络配置
 *
 * 功能：
 * - 读取存储中保存的WiFi SSID和密码
 * - 恢复AP模式配置（IP、网关、子网掩码等）
 * - 如果读取失败或配置无效，使用默认配置
 *
 * @note 该函数在network_init()之前调用
 */
void loadWiFiConfigFromFlash(void)
{
  // TODO: 从Flash存储中读取WiFi配置
  // 1. 读取保存的STA模式SSID和密码
  // 2. 读取保存的AP模式配置
  // 3. 如果读取成功，更新全局配置变量
  // 4. 如果读取失败，保持默认配置
}

void network_init()
{
  LOG_INFO("[WiFi网络服务] 开始初始化,等待储存服务初始化...");

  // ==========|初始化准备|=========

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
      // 无限等待储存服务初始化完成
    }
  }

  // // ==========|初始化开始|=========

  // wifiMulti.addAP(ssid1, password1);
  // wifiMulti.addAP(ssid2, password2);
  // wifiMulti.addAP(ssid3, password3);

  // WiFi.softAPConfig(local_IP, gateway, subnet); // 设置静态IP、网关和子网掩码

  // WiFi.mode(WIFI_AP_STA);
  // // WiFi.begin(ssid, password);//警告：由wifiMulti.run()负责连接WiFi和保持连接，所以不使用这句，不能共存

  // WiFi.softAP(ap_ssid, ap_password); // 使用专门为AP定义的SSID和密码

  // // 先设置默认信道，连接WiFi后会同步为WiFi路由器信道，AP共用信道
  // esp_err_t ret = esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
  // if (ret != ESP_OK)
  // {
  //   LOG_INFO("WiFi信道设置失败，错误代码: 0x%x\n", ret);
  // }

  // // 初始化ESP-NOW
  // ret = esp_now_init();
  // if (ret != ESP_OK)
  // {
  //   switch (ret)
  //   {
  //   case ESP_ERR_ESPNOW_NOT_INIT:
  //     Serial.println("ESP-NOW初始化失败: WiFi未初始化");
  //     break;
  //   case ESP_ERR_ESPNOW_INTERNAL:
  //     Serial.println("ESP-NOW初始化失败: 内部错误");
  //     break;
  //   case ESP_ERR_ESPNOW_NO_MEM:
  //     Serial.println("ESP-NOW初始化失败: 内存不足");
  //     break;
  //   case ESP_ERR_ESPNOW_IF:
  //     Serial.println("ESP-NOW初始化失败: 接口错误");
  //     break;
  //   default:
  //     LOG_INFO("ESP-NOW初始化失败，未知错误: 0x%x\n", ret);
  //     break;
  //   }
  //   return; // 或者根据实际情况处理错误
  // }

  // Serial.println("ESP-NOW初始化成功");

  // // 注册发送回调函数
  // ret = esp_now_register_send_cb(OnDataSent);
  // if (ret != ESP_OK)
  // {
  //   LOG_INFO("发送回调函数注册失败，错误代码: 0x%x\n", ret);
  //   // 可以选择继续执行或处理错误
  // }

  // // 注册接收回调函数
  // ret = esp_now_register_recv_cb(OnDataRecv);
  // if (ret != ESP_OK)
  // {
  //   LOG_INFO("接收回调函数注册失败，错误代码: 0x%x\n", ret);
  //   // 可以选择继续执行或处理错误
  // }

  // Serial.println("ESP-NOW回调函数注册完成");

  // Serial.println("Connecting Wifi...");
  // if (wifiMulti.run() == WL_CONNECTED)
  // {
  //   Serial.println("");
  //   Serial.println("WiFi connected");
  //   Serial.println("IP address: ");
  //   Serial.println(WiFi.localIP());
  // }

  // Serial.println("AP IP address: ");
  // Serial.println(WiFi.softAPIP()); // 打印AP的IP地址，方便其他设备连接

  // // 初始化工具库
  // heartLink.begin(onTransmit);
  // sf_udp.begin(localPort, udpDataCallback); // UDP通讯库

  // // 添加对等设备（广播地址）
  // esp_now_peer_info_t peerInfo = {};
  // memcpy(peerInfo.peer_addr, broadcastAddr, 6);
  // peerInfo.channel = 1;
  // peerInfo.encrypt = false;
  // esp_now_add_peer(&peerInfo);
  // Serial.println("ESP-NOW广播设备配置完成");

  // // 获取AP模式信道
  // LOG_INFO("AP模式信道: %d\n", WiFi.channel());

  // // 获取STA模式信道（如果已连接）
  // if (WiFi.status() == WL_CONNECTED)
  // {
  //   LOG_INFO("STA模式信道: %d\n", WiFi.channel());
  // }
  // else
  // {
  //   Serial.println("STA模式: 未连接");
  // }

  // ==========|初始化结束通知|=========

  if (system_events != NULL)
  {
    xEventGroupSetBits(system_events, EVENT_NETWORK_CONNECTED);
    LOG_INFO("[WiFi网络服务] 初始化完成，已通知系统");
  }

  network_espnow_init();
}

void network_loop()
{
  network_espnow_loop();

  processEspNowTxQueue();

  heartbeatTick();

  // // 把这个也放这里吧
  // if (wifiMulti.run() != WL_CONNECTED)
  // {
  //   // Serial.println("WiFi not connected!");
  // }
}
