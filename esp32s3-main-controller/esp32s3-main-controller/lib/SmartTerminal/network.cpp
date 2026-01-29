#include "smart_terminal.h" // 智能终端头文件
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

uint16_t localPort = 54321;          // 定义端口
IPAddress local_IP(10, 255, 255, 1); // 设置AP网络固定IP地址
IPAddress gateway(10, 255, 255, 1);  // 设置AP网络默认网关
IPAddress subnet(255, 255, 255, 0);  // 设置AP网络子网掩码

WiFiMulti wifiMulti; // WiFiMulti对象，用于管理多个WiFi连接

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
  // Serial.printf("心跳包传输回调函数被调用: 数据:%s, 设备数量:%d, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), number, type.c_str(), ip.toString().c_str(), mac.c_str());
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
      Serial.printf("[WiFi异步UDP通讯服务]按键按下，广播设备心跳请求到AP局域网:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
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
      Serial.printf("[WiFi异步UDP通讯服务]未发现设备，将自动定时心跳请求广播到主机AP局域网:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
    }

    // Serial.printf("广播数据包:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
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
      Serial.printf("UDP发送->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n",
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
      //         Serial.printf("ESP-NOW发送成功->数据:%s, 设备类型:%s, 目标MAC:%s\r\n",
      //                       data.c_str(), type.c_str(), mac.c_str());

      //         vTaskDelay(pdMS_TO_TICKS(50)); // 避免发送过快导致数据包丢失
      //         return SF_HEARTLINK_ERROR_SEND_SUCCESS;
      //       }
      //       else
      //       {
      //         Serial.printf("ESP-NOW发送失败->数据:%s, 设备类型:%s, 目标MAC:%s, 错误码:%d\r\n",
      //                       data.c_str(), type.c_str(), mac.c_str(), result);
      //         return SF_HEARTLINK_ERROR_SEND_FAIL;
      //       }
      //     }
      //     else
      //     {
      //       // MAC地址解析失败
      //       Serial.printf("MAC地址解析失败->数据:%s, 设备类型:%s, 目标MAC:%s\r\n",
      //                     data.c_str(), type.c_str(), mac.c_str());
      //       return SF_HEARTLINK_ERROR_SEND_FAIL;
      //     }
      //   }
      //   else
      //   {
      //     // IP为0.0.0.0且MAC为"0"，什么都不做
      //     Serial.printf("跳过发送->数据:%s, 设备类型:%s, IP为0.0.0.0且MAC为0\r\n",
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

//====================|UDP通讯设置|====================//
// UDP接收到数据后的回调函数
// data:接收到的数据内容 remoteIp:发送方IP localIp:发送方目标IP,定向发送时为本机IP，广播时为255.255.255.255
void udpDataCallback(String data, String remoteIp, String localIp)
{
  Serial.print("Recive UDP message Success: ");
  Serial.print("From IP: ");
  Serial.print(remoteIp);
  Serial.print(" To IP: ");
  Serial.print(localIp);
  Serial.print(" Data: ");
  Serial.println(data);
  // sf_parse.pushCircularBuffer(data); // 将数据放入环形缓冲区

  // IP地址粗判断：只接受10.255.255.xxx网段的数据
  if (!remoteIp.startsWith("10.255.255.")) // 检查是否以"10.255.255."开头
  {
    Serial.printf("拒绝非AP网段(10.255.255.xxx)的IP: %s\n", remoteIp.c_str());
    return;
  }

  // 临时变量声明
  IPAddress senderIpAddress; // 发送方IP地址对象
  senderIpAddress.fromString(remoteIp);
  // IPAddress targetIpAddress;        // 目标IP地址对象
  // targetIpAddress.fromString(localIp);

  String senderMacAddress = "0"; // UDP信息不包含MAC地址，置0

  // 通过向本机建立的AP网络发送请求心跳的UDP数据后,传感器会通过连接的本机建立的AP网络向本机发送心跳请求字符串
  // 接收到特定字符串后，调用心跳库的inspectDevice函数添加或更新设备列表
  SF_HeartLink_Error err;
  if (data == DEVICE_SERIAL_PORT_DEVICE)
  {
    err = heartLink.inspectDevice(data, senderIpAddress, senderMacAddress); // 添加或者更新设备心跳列表
    Serial.printf("发现无线串口模块，IP:%s\r\n", remoteIp.c_str());
  }
  else if (data == DEVICE_LIGHT_BOX)
  {
    err = heartLink.inspectDevice(data, senderIpAddress, senderMacAddress); // 添加或者更新设备心跳列表
    Serial.printf("发现单路灯光控制模块，IP:%s\r\n", remoteIp.c_str());
  }
  else if (data == DEVICE_QUAD_POWER_BOX)
  {
    err = heartLink.inspectDevice(data, senderIpAddress, senderMacAddress); // 添加或者更新设备心跳列表
    Serial.printf("发现四路开关模块，IP:%s\r\n", remoteIp.c_str());
  }
  else if (data == DEVICE_OUTDOOR_SENSOR_BOX)
  {
    err = heartLink.inspectDevice(data, senderIpAddress, senderMacAddress); // 添加或者更新设备心跳列表
    Serial.printf("发现户外传感器模块,IP:%s\r\n", remoteIp.c_str());
  }
  // 心跳错误码处理打印
  if (err == SF_HEARTLINK_ERROR_NEW_DEVICE_ADDED)
  {
    Serial.print("新设备已添加到心跳列表,");
    Serial.printf("设备类型:%s,IP:%s,Mac:%s\r\n", data.c_str(), remoteIp.c_str(), senderMacAddress.c_str());
  }
  else if (err == SF_HEARTLINK_ERROR_NONE)
  {
    Serial.print("设备心跳已更新,");
    Serial.printf("设备类型:%s,IP:%s,Mac:%s\r\n", data.c_str(), remoteIp.c_str(), senderMacAddress.c_str());
  }
  else if (err == SF_HEARTLINK_ERROR_DEVICE_LIST_FULL)
  {
    Serial.println("心跳列表已满,无法添加新活跃设备,请等待其他设备超时或在头文件新增HeartLinkNumber宏定义的数量");
  }
  else
  {
    // 如果不是心跳消息，调用JSON解析函数
    parseSensorDataAndSendToQueue(data);
  }

  return; // 心跳获取后直接返回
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

  // 将数据转换为String
  String receivedDataStr = String((const char *)data, data_len);

  // 如果是广播消息，直接进行数据解析
  if (is_broadcast)
  {
    Serial.println("收到广播消息，进行数据解析");
    parseSensorDataAndSendToQueue(receivedDataStr);
    return; // 广播消息只做数据解析，不处理心跳
  }

  // 单播消息处理（心跳消息或传感器数据）

  // 将MAC地址格式化为字符串 (如: "A1:B2:C3:D4:E5:F6")
  char macStr[18]; // MAC地址字符串长度：6*2 + 5个冒号 + 1个终止符 = 18
  snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X",
           src_mac[0], src_mac[1], src_mac[2], src_mac[3], src_mac[4], src_mac[5]);
  String senderMacAddress = String(macStr);

  // 创建固定IP地址 0.0.0.0（用于心跳列表）
  IPAddress senderIpAddress(0, 0, 0, 0);

  // 判断是否处于设备发现模式（信号量为1表示开启）
  if (xSemaphoreTake(discoveryModeActiveSem, 0) == pdTRUE)
  {
    // 信号量为1：当前处于发现模式
    // TODO: 执行发现模式下的逻辑（如添加/更新设备）
    if (receivedDataStr == DEVICE_LIGHT_BOX)
    {
      Serial.printf("配对请求：单路灯光控制模块，MAC:%s\r\n", senderMacAddress.c_str());
    }
    // 归还信号量，保持二进制信号量的值始终为1，直到被手动清除
    xSemaphoreGive(discoveryModeActiveSem);
  }

  // 当从机传来心跳请求时，调用心跳库的inspectDevice函数添加或更新设备列表
  SF_HeartLink_Error err = SF_HEARTLINK_ERROR_NONE; // 初始化错误码

  // 判断是否是心跳消息
  if (receivedDataStr == DEVICE_SERIAL_PORT_DEVICE)
  {
    err = heartLink.inspectDevice(receivedDataStr, senderIpAddress, senderMacAddress);
    Serial.printf("发现无线串口模块，MAC:%s\r\n", senderMacAddress.c_str());
  }
  else if (receivedDataStr == DEVICE_LIGHT_BOX)
  {
    err = heartLink.inspectDevice(receivedDataStr, senderIpAddress, senderMacAddress);
    Serial.printf("发现单路灯光控制模块，MAC:%s\r\n", senderMacAddress.c_str());
    err = heartLink.inspectDevice(receivedDataStr, senderIpAddress, senderMacAddress);
    Serial.printf("发现单路灯光控制模块，MAC:%s\r\n", senderMacAddress.c_str());

    // 直接使用src_mac指针，不需要解析字符串
    // 检查是否已经存在这个对等设备
    if (!esp_now_is_peer_exist(src_mac))
    {
      // 新建临时对等设备信息
      esp_now_peer_info_t tempPeerInfo = {};
      memcpy(tempPeerInfo.peer_addr, src_mac, 6);
      tempPeerInfo.channel = 0; // 使用当前信道
      tempPeerInfo.encrypt = false;

      // 尝试添加对等设备
      esp_err_t result = esp_now_add_peer(&tempPeerInfo);
      if (result == ESP_OK)
      {
        Serial.printf("[ESPNOW] 已添加对等设备: %s\n", senderMacAddress.c_str());
      }
      else if (result == ESP_ERR_ESPNOW_EXIST)
      {
        Serial.printf("[ESPNOW] 对等设备已存在: %s\n", senderMacAddress.c_str());
      }
      else
      {
        Serial.printf("[ESPNOW] 添加对等设备失败: %s, 错误码: 0x%x\n", senderMacAddress.c_str(), result);
      }
    }
    else
    {
      Serial.printf("[ESPNOW] 对等设备已存在，无需重复添加: %s\n", senderMacAddress.c_str());
    }
  }
  else if (receivedDataStr == DEVICE_QUAD_POWER_BOX)
  {
    err = heartLink.inspectDevice(receivedDataStr, senderIpAddress, senderMacAddress);
    Serial.printf("发现四路开关模块，MAC:%s\r\n", senderMacAddress.c_str());
  }
  else if (receivedDataStr == DEVICE_OUTDOOR_SENSOR_BOX)
  {
    err = heartLink.inspectDevice(receivedDataStr, senderIpAddress, senderMacAddress);
    Serial.printf("发现户外传感器模块，MAC:%s\r\n", senderMacAddress.c_str());
  }
  else
  {
    // 如果不是心跳消息，调用JSON解析函数
    // 解析传感器信息（单播的传感器数据）
    Serial.println("收到单播传感器数据，进行解析");
    parseSensorDataAndSendToQueue(receivedDataStr);
    return; // 如果不是心跳消息，直接返回，不执行下面的错误处理
  }

  // 心跳错误码处理打印（仅当是心跳消息时才执行）
  if (err == SF_HEARTLINK_ERROR_NEW_DEVICE_ADDED)
  {
    Serial.print("新设备已添加到心跳列表,");
    Serial.printf("设备类型:%s,IP:%s,Mac:%s\r\n",
                  receivedDataStr.c_str(),
                  "0.0.0.0",
                  senderMacAddress.c_str());
  }
  else if (err == SF_HEARTLINK_ERROR_NONE)
  {
    Serial.print("设备心跳已更新,");
    Serial.printf("设备类型:%s,IP:%s,Mac:%s\r\n",
                  receivedDataStr.c_str(),
                  "0.0.0.0",
                  senderMacAddress.c_str());
  }
  else if (err == SF_HEARTLINK_ERROR_DEVICE_LIST_FULL)
  {
    Serial.println("心跳列表已满,无法添加新活跃设备,请等待其他设备超时或在头文件新增HeartLinkNumber宏定义的数量");
  }
}

void network_init()
{
  Serial.println("[WiFi网络服务] 开始初始化,等待储存服务初始化...");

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

  // ==========|初始化开始|=========

  wifiMulti.addAP(ssid1, password1);
  wifiMulti.addAP(ssid2, password2);
  wifiMulti.addAP(ssid3, password3);

  WiFi.softAPConfig(local_IP, gateway, subnet); // 设置静态IP、网关和子网掩码

  WiFi.mode(WIFI_AP_STA);
  // WiFi.begin(ssid, password);//警告：由wifiMulti.run()负责连接WiFi和保持连接，所以不使用这句，不能共存

  WiFi.softAP(ap_ssid, ap_password); // 使用专门为AP定义的SSID和密码

  // 先设置默认信道，连接WiFi后会同步为WiFi路由器信道，AP共用信道
  esp_err_t ret = esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
  if (ret != ESP_OK)
  {
    Serial.printf("WiFi信道设置失败，错误代码: 0x%x\n", ret);
  }

  // 初始化ESP-NOW
  ret = esp_now_init();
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

  Serial.println("ESP-NOW初始化成功");

  // 注册发送回调函数
  ret = esp_now_register_send_cb(OnDataSent);
  if (ret != ESP_OK)
  {
    Serial.printf("发送回调函数注册失败，错误代码: 0x%x\n", ret);
    // 可以选择继续执行或处理错误
  }

  // 注册接收回调函数
  ret = esp_now_register_recv_cb(OnDataRecv);
  if (ret != ESP_OK)
  {
    Serial.printf("接收回调函数注册失败，错误代码: 0x%x\n", ret);
    // 可以选择继续执行或处理错误
  }

  Serial.println("ESP-NOW回调函数注册完成");

  Serial.println("Connecting Wifi...");
  if (wifiMulti.run() == WL_CONNECTED)
  {
    Serial.println("");
    Serial.println("WiFi connected");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());
  }

  Serial.println("AP IP address: ");
  Serial.println(WiFi.softAPIP()); // 打印AP的IP地址，方便其他设备连接

  // 初始化工具库
  heartLink.begin(onTransmit);
  sf_udp.begin(localPort, udpDataCallback); // UDP通讯库

  // 添加对等设备（广播地址）
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, broadcastAddr, 6);
  peerInfo.channel = 1;
  peerInfo.encrypt = false;
  esp_now_add_peer(&peerInfo);
  Serial.println("ESP-NOW广播设备配置完成");

  // 获取AP模式信道
  Serial.printf("AP模式信道: %d\n", WiFi.channel());

  // 获取STA模式信道（如果已连接）
  if (WiFi.status() == WL_CONNECTED)
  {
    Serial.printf("STA模式信道: %d\n", WiFi.channel());
  }
  else
  {
    Serial.println("STA模式: 未连接");
  }

  // ==========|初始化结束通知|=========

  if (system_events != NULL)
  {
    xEventGroupSetBits(system_events, EVENT_NETWORK_CONNECTED);
    Serial.println("[WiFi网络服务] 初始化完成，已通知系统");
  }
}

void network_loop()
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

    // 把这个也放这里吧
    if (wifiMulti.run() != WL_CONNECTED)
    {
      // Serial.println("WiFi not connected!");
    }
  }
}
