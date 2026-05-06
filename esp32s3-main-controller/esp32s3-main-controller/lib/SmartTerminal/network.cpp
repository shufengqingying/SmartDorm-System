
#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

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

#include "smart_terminal.h" // 智能终端头文件
#include "network.h"        // 网络服务头文件
#include "network_api.h"    // 网络模块对外接口

#include "screens.h"

//==========|WiFi相关|==========

WiFiMulti wifiMulti; // WiFiMulti对象，用于管理多个WiFi连接

uint16_t localPort = 54321;          // 定义端口
IPAddress local_IP(10, 255, 255, 1); // 设置AP网络固定IP地址
IPAddress gateway(10, 255, 255, 1);  // 设置AP网络默认网关
IPAddress subnet(255, 255, 255, 0);  // 设置AP网络子网掩码

uint8_t broadcastAddr[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}; // 广播地址

//==========|设备注册相关|==========

DeviceConfig_t deviceConfigs[MAX_DEVICE_CONFIG] = {0};

void loadDeviceConfigs(void)
{
  // 遍历所有设备配置槽位
  for (uint8_t i = 0; i < MAX_DEVICE_CONFIG; i++)
  {
    // 从Flash读取数据字符串
    String data = sf_table.readString(STORAGE_DEVICE_CONFIG_START + i);

    // 数据长度不足6字节（MAC），跳过
    if (data.length() < 6)
      continue;

    // 读取MAC地址（前6字节）
    memcpy(deviceConfigs[i].macAddress, data.c_str(), 6);

    // 读取快捷键编号（第7字节），数据不足7字节则设为0
    deviceConfigs[i].shortcutKey = (data.length() >= 7) ? (uint8_t)data[6] : 0;

    // 将MAC地址转为字符串
    char macStr[18];
    sprintf(macStr, "%02X:%02X:%02X:%02X:%02X:%02X",
            deviceConfigs[i].macAddress[0], deviceConfigs[i].macAddress[1],
            deviceConfigs[i].macAddress[2], deviceConfigs[i].macAddress[3],
            deviceConfigs[i].macAddress[4], deviceConfigs[i].macAddress[5]);

    // 注册到心跳库（仅注册MAC，不激活）
    heartLink.addDevice(macStr);
  }
}

void saveDeviceConfigs(void)
{
  // 遍历所有设备配置槽位
  for (uint8_t i = 0; i < MAX_DEVICE_CONFIG; i++)
  {
    // MAC为0表示该槽位无设备，跳过
    uint8_t zeroMac[6] = {0};
    if (memcmp(deviceConfigs[i].macAddress, zeroMac, 6) == 0)
      continue;

    // 40字节缓冲区，预留扩展空间
    uint8_t buffer[40] = {0};

    // 写入MAC地址（前6字节）
    memcpy(buffer, deviceConfigs[i].macAddress, 6);

    // 写入快捷键编号（第7字节）
    buffer[6] = deviceConfigs[i].shortcutKey;

    // 写入Flash（以\0结尾自动识别）
    sf_table.write(STORAGE_DEVICE_CONFIG_START + i, (const char *)buffer);
  }

  // 通知存储服务立即保存
  if (system_events != NULL)
  {
    xEventGroupSetBits(system_events, EVENT_SAVE_IMMEDIATE);
  }
}

void delete_device(uint16_t index)
{
  if (index >= MAX_DEVICE_CONFIG)
    return;

  uint8_t zeroMac[6] = {0};
  if (memcmp(deviceConfigs[index].macAddress, zeroMac, 6) == 0)
    return; // 已是空槽位

  // 将MAC转为字符串
  char macStr[18];
  sprintf(macStr, "%02X:%02X:%02X:%02X:%02X:%02X",
          deviceConfigs[index].macAddress[0], deviceConfigs[index].macAddress[1],
          deviceConfigs[index].macAddress[2], deviceConfigs[index].macAddress[3],
          deviceConfigs[index].macAddress[4], deviceConfigs[index].macAddress[5]);

  // 从心跳库删除
  heartLink.removeDevice(macStr);

  // 清除配置槽位
  memset(&deviceConfigs[index], 0, sizeof(DeviceConfig_t));

  // 保存到Flash
  saveDeviceConfigs();

  LOG_INFO("[设备管理] 设备已删除: 索引=%d, MAC=%s", index, macStr);
}

/**
 * 设备注册流程：
 * 1.设备发现阶段
 * 如果开启了搜索添加模式，那么将会检索注册表，如果检索到新的连接设备的MAC
 * 先检索是否存在，如果不存在，那么向其发送主机心跳注册请求
 * 收到回复后，记录其MAC码。
 *
 * 在开机启动时，只从Flash恢复已经注册的MAC码，不记录设备类型
 * 所以开机后设备连接，如果检测到被记录了MAC的设备连接，但是不处于活跃状态
 * 那么向其发送一次活跃请求，与注册请求的内容一致
 * 设备回复后才记录其设备类型，并且标记为活跃
 *
 */

bool device_discovery_enabled = false; // 是否开启设备自动发现和注册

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

  // 获取AP连接的设备列表
  wifi_sta_list_t station_list;
  tcpip_adapter_sta_list_t adapter_sta_list;
  esp_wifi_ap_get_sta_list(&station_list);
  tcpip_adapter_get_sta_list(&station_list, &adapter_sta_list);

  // 遍历AP设备列表，根据IP地址查找对应的MAC地址
  char found_mac[18] = "";
  uint8_t found_mac_bytes[6] = {0};
  for (int i = 0; i < adapter_sta_list.num; i++)
  {
    tcpip_adapter_sta_info_t station = adapter_sta_list.sta[i];

    char ip_str[16];
    sprintf(ip_str, IPSTR, IP2STR(&station.ip));

    if (remoteIp == ip_str)
    {
      sprintf(found_mac, "%02X:%02X:%02X:%02X:%02X:%02X",
              station.mac[0], station.mac[1], station.mac[2],
              station.mac[3], station.mac[4], station.mac[5]);
      memcpy(found_mac_bytes, station.mac, 6);
      break;
    }
  }

  if (strlen(found_mac) == 0)
  {
    LOG_WARN("未在AP列表中找到IP %s 对应的MAC地址", remoteIp.c_str());
    return 0;
  }

  // 检查设备活跃状态
  SF_HeartLink_Error status = heartLink.isMACActive(found_mac);

  switch (status)
  {
  case SF_HEARTLINK_ERROR_DEVICE_ACTIVE:
    // 设备已存在且活跃，更新设备类型和IP
    heartLink.updateDeviceType(found_mac, deviceType);
    heartLink.updateDeviceIP(remoteIp.c_str(), found_mac);
    LOG_INFO("设备已注册且活跃，更新类型和IP: %s, MAC: %s, IP: %s", data.c_str(), found_mac, remoteIp.c_str());
    return 1;

  case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
    // 已注册设备被唤醒，直接激活
    heartLink.inspectDevice(found_mac, remoteIp.c_str());
    heartLink.updateDeviceType(found_mac, deviceType);
    heartLink.updateDeviceIP(remoteIp.c_str(), found_mac);
    LOG_INFO("设备已唤醒并激活: %s, MAC: %s, IP: %s", data.c_str(), found_mac, remoteIp.c_str());
    return 1;

  case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
    // 新设备需要发现模式开启才能注册
    if (!device_discovery_enabled)
    {
      return 0;
    }
    heartLink.addDevice(found_mac, remoteIp.c_str(), &deviceType);
    heartLink.inspectDevice(found_mac, remoteIp.c_str());

    // 查找空闲槽位写入MAC
    for (uint8_t j = 0; j < MAX_DEVICE_CONFIG; j++)
    {
      uint8_t zeroMac[6] = {0};
      if (memcmp(deviceConfigs[j].macAddress, zeroMac, 6) == 0)
      {
        memcpy(deviceConfigs[j].macAddress, found_mac_bytes, 6);
        break;
      }
    }

    saveDeviceConfigs(); // 立即保存
    LOG_INFO("新设备已注册并激活: %s, MAC: %s, IP: %s", data.c_str(), found_mac, remoteIp.c_str());
    return 1;

  default:
    return 0;
  }
}

//==========|网络心跳管理设置|==========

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

  // **检查AP模式是否启用**
  if (!sf_wifi_config.ap_enable)
  {
    LOG_WARN("AP模式未启用，无法发送UDP信息");
    return SF_HEARTLINK_ERROR_SEND_FAIL;
  }

  // 其他情况直接向指定IP和MAC地址发送数据包,对于向多个同类型设备发送信息，回调函数会无延时调用多次，请自行处理发送间隔
  // 检查IP地址是否为0.0.0.0
  if (ip != IPAddress(0, 0, 0, 0))
  {
    // 检查AP模式是否启用
    if (!sf_wifi_config.ap_enable)
    {
      LOG_WARN("AP模式未启用，无法发送UDP数据");
      return SF_HEARTLINK_ERROR_SEND_FAIL;
    }

    // IP不为0.0.0.0，通过UDP发送数据
    sf_udp.sendData(localPort, data, TCPIP_ADAPTER_IF_AP, ip.toString());
    LOG_INFO("UDP发送->数据:%s, 设备类型:%d, 目标IP:%s, 目标MAC:%s\r\n", data, deviceType, ip.toString().c_str(), mac);

    vTaskDelay(pdMS_TO_TICKS(50)); // 避免发送过快导致数据包丢失
    return SF_HEARTLINK_ERROR_SEND_SUCCESS;
  }
  else
  {
    // IO地址为零时使用ESPNOW发送

    // 检查ESPNOW模式是否启用
    if (!sf_wifi_config.espnow_enable)
    {
      LOG_WARN("ESP-NOW模式未启用，无法发送数据");
      return SF_HEARTLINK_ERROR_SEND_FAIL;
    }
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

//==========|UDP通讯|==========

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

  // IP地址粗判断：只接受10.255.255.xxx网段的数据
  if (remoteIp != NULL && !remoteIp.startsWith("10.255.255."))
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

  // 处理设备注册消息（仅当数据长度不超过设备类型预分配大小时才可能是注册消息）
  if (data.length() <= DEVICE_TYPE_RESERVE_SIZE)
  {
    if (handle_device_register(data, remoteIp) == 1)
    {
      return; // 设备注册消息已处理，不再解析JSON
    }
  }

  // 调用JSON解析函数
  parseSensorDataAndSendToQueue(data);
}

//==========|ESPNWO通讯设置|==========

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
  Serial.print("ESP-NOW收到数据，来自MAC: ");
  for (int i = 0; i < 6; i++)
  {
    Serial.printf("%02X", src_mac[i]);
    if (i < 5)
      Serial.print(":");
  }
  Serial.print("，数据长度: ");
  Serial.print(data_len);
  Serial.print("，内容: ");
  Serial.write(data, data_len);
  Serial.println();

  // 传感器数据解析 (7字节原始数据)
  /* 传感器数据格式 (7字节):
   *   字节0: 温度高八位
   *   字节1: 温度低八位  (实际值÷10=°C)
   *   字节2: 湿度高八位
   *   字节3: 湿度低八位  (实际值÷10=%)
   *   字节4: 光照高八位
   *   字节5: 光照中八位
   *   字节6: 光照低八位  (实际值÷10=lux)
   */
  if (data_len == 7)
  {
    Serial.println("[传感器] 检测到7字节传感器数据包");

    uint16_t temp_raw = ((uint16_t)data[0] << 8) | data[1];
    uint16_t humi_raw = ((uint16_t)data[2] << 8) | data[3];
    uint32_t lux_raw = ((uint32_t)data[4] << 16) | ((uint32_t)data[5] << 8) | data[6];

    float temperature = temp_raw / 10.0f;
    float humidity = humi_raw / 10.0f;
    float light_level = lux_raw / 10.0f;

    Serial.printf("[传感器] 温度: %.1f°C, 湿度: %.1f%%, 光照: %.1f lux\n",
                  temperature, humidity, light_level);

    char buf[32];

    snprintf(buf, sizeof(buf), "%.1f°C", temperature);
    lv_label_set_text(objects.ui_lable_dorm_overview_3, buf);

    snprintf(buf, sizeof(buf), "%.1f%%", humidity);
    lv_label_set_text(objects.ui_lable_dorm_overview_4, buf);

    snprintf(buf, sizeof(buf), "%.1f lux", light_level);
    lv_label_set_text(objects.ui_lable_dorm_overview_14, buf);

    Serial.println("[传感器] 界面更新完成");

    // 同时更新最新通讯设备标签
    char mac_str[32];
    snprintf(mac_str, sizeof(mac_str), "最新通讯设备: %02X:%02X:%02X:%02X:%02X:%02X",
             src_mac[0], src_mac[1], src_mac[2],
             src_mac[3], src_mac[4], src_mac[5]);
    lv_label_set_text(objects.ui_monitor_label_5, mac_str);

    return; // 传感器数据处理完毕，不执行后续队列发送
  }

  // 非传感器数据，调用原有业务函数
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
      LOG_ERROR("心跳包传输回调函数未设置，无法发送定时心跳包");
    }
    else if (heartLinkResult == SF_HEARTLINK_ERROR_DEVICE_TIMEOUT)
    {
      LOG_INFO("有设备因心跳超时被移除");
    }
    else if (heartLinkResult == SF_HEARTLINK_ERROR_SEND_FAIL)
    {
      LOG_ERROR("定时心跳包广播发送失败");
    }
  }
}

/**
 * @brief 定时扫描连接AP的设备列表并检查活跃状态
 * @note 一段时间执行一次，根据模式对不存在的设备发送注册请求，对不活跃的设备维持或更新心跳
 */
void network_ap_scan_clients(void)
{
  static uint32_t scan_timer = 0;

  // 5秒定时器
  if ((uint32_t)(millis() - scan_timer) < 1500)
  {
    return;
  }
  scan_timer = millis();

  // 检查AP模式是否启用
  if (!sf_wifi_config.ap_enable)
  {
    return;
  }

  // 获取当前连接的设备数量
  uint8_t client_count = WiFi.softAPgetStationNum();

  if (client_count == 0)
  {
    // LOG_INFO("[AP设备扫描] 当前无设备连接");
    return;
  }
  // LOG_INFO("[AP设备扫描] 当前连接设备数: %d", client_count);

  // 获取设备列表
  wifi_sta_list_t station_list;
  tcpip_adapter_sta_list_t adapter_sta_list;
  esp_wifi_ap_get_sta_list(&station_list);
  tcpip_adapter_get_sta_list(&station_list, &adapter_sta_list);

  // 遍历每个设备
  for (int i = 0; i < adapter_sta_list.num; i++)
  {
    // 获取IP和MAC信息
    tcpip_adapter_sta_info_t station = adapter_sta_list.sta[i];
    // 格式化MAC地址
    char mac_str[18];
    sprintf(mac_str, "%02X:%02X:%02X:%02X:%02X:%02X",
            station.mac[0], station.mac[1], station.mac[2],
            station.mac[3], station.mac[4], station.mac[5]);

    // 格式化IP地址
    char ip_str[16];
    sprintf(ip_str, IPSTR, IP2STR(&station.ip));

    LOG_INFO("设备信息：%d - MAC: %s, IP: %s", i + 1, mac_str, ip_str);

    // 获取设备在注册表中的状态
    SF_HeartLink_Error status = heartLink.isMACActive(mac_str);

    switch (status)
    {
    case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
      // 设备不存在，如果开启了发现模式则发送注册请求
      if (device_discovery_enabled)
      {
        LOG_INFO("[AP设备扫描] 发现新设备，发送注册请求: MAC=%s, IP=%s", mac_str, ip_str);
        sf_udp.sendData(localPort, DEVICE_HOST_BOX, TCPIP_ADAPTER_IF_AP, String(ip_str));
        vTaskDelay(pdMS_TO_TICKS(5000));
      }
      break;

    case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
      // 设备已记录但不活跃，发送唤醒请求
      LOG_INFO("[AP设备扫描] 已记录设备不活跃，发送唤醒请求: MAC=%s, IP=%s", mac_str, ip_str);
      sf_udp.sendData(localPort, DEVICE_HOST_BOX, TCPIP_ADAPTER_IF_AP, String(ip_str));
      vTaskDelay(pdMS_TO_TICKS(5000));
      break;

    case SF_HEARTLINK_ERROR_DEVICE_ACTIVE:
      // 设备活跃，更新心跳（只匹配MAC）
      LOG_INFO("[AP设备扫描] 设备活跃，更新心跳: MAC=%s, IP=%s", mac_str, ip_str);
      heartLink.inspectDevice(mac_str, NULL); // 只匹配MAC
      break;

    default:
      break;
    }
  } // end for

  // 更新配置中的客户端数量
  sf_wifi_config.ap_sta_count = client_count;
}

wifi_connect_status_t network_wifi_connect(const char *ssid, const char *password)
{
  if (ssid == NULL || strlen(ssid) == 0)
  {
    return WIFI_CONNECT_ERROR; // 错误：参数无效
  }

  if (password == NULL)
  {
    password = "";
  }

  wl_status_t status = WiFi.begin(ssid, password);

  // 根据返回值映射到枚举值
  if (status == WL_CONNECTED)
  {
    return WIFI_CONNECT_ALREADY; // 已连接
  }
  else if (status == WL_IDLE_STATUS)
  {
    return WIFI_CONNECT_INIT; // 正在连接
  }
  else
  {
    return WIFI_CONNECT_ERROR; // 错误
  }
}

wifi_state_t network_wifi_check_status(void)
{
  wl_status_t status = WiFi.status();

  switch (status)
  {
  case WL_CONNECTED:
    return WIFI_STATE_CONNECTED;

  case WL_IDLE_STATUS:
    return WIFI_STATE_IDLE;

  case WL_NO_SSID_AVAIL:
    return WIFI_STATE_NO_SSID_AVAIL;

  case WL_CONNECT_FAILED:
    return WIFI_STATE_CONNECTION_FAILED;

  case WL_CONNECTION_LOST:
    return WIFI_STATE_CONNECTION_LOST;

  case WL_DISCONNECTED:
    return WIFI_STATE_DISCONNECTED;

  case WL_SCAN_COMPLETED:
  case WL_NO_SHIELD:
  default:
    return WIFI_STATE_UNKNOWN;
  }
}

uint8_t network_wifi_set_mode(wifi_config_mode_t mode)
{
  wifi_mode_t esp_mode;

  // 将自定义枚举映射到ESP32的WiFi模式
  switch (mode)
  {
  case WIFI_CONFIG_MODE_NULL:
    esp_mode = WIFI_MODE_NULL;
    break;
  case WIFI_CONFIG_MODE_STATION_ONLY:
    esp_mode = WIFI_MODE_STA;
    break;
  case WIFI_CONFIG_MODE_ACCESS_POINT_ONLY:
    esp_mode = WIFI_MODE_AP;
    break;
  case WIFI_CONFIG_MODE_STATION_AND_ACCESS_POINT:
    esp_mode = WIFI_MODE_APSTA;
    break;
  default:
    return 0; // 无效模式，返回失败
  }

  // 调用WiFi.mode()并返回结果
  return WiFi.mode(esp_mode) ? 1 : 0;
}

uint8_t network_wifi_hard_reset(void)
{
  LOG_INFO("正在复位WiFi...");

  WiFi.disconnect(); // 断开WiFi连接 不关闭射频模块 不擦除nvs WiFi配置
  // WiFi.mode(WIFI_MODE_NULL); // 关闭所有模式

  // 等待硬件稳定
  vTaskDelay(pdMS_TO_TICKS(100));

  LOG_INFO("WiFi硬件已复位");
  return 1;
}

//==========|从Flash恢复设置|==========

/**
 * @brief 从Flash存储中恢复WiFi网络配置
 */
void loadWiFiConfigFromFlash(WifiConfig_Sta_t *config)
{
  if (config == NULL)
    return;

  LOG_INFO("开始从Flash恢复WiFi配置");

  // 读取AP模式启用状态
  int ap_enable = sf_table.readInt(STORAGE_WIFI_AP_ENABLE);
  if (ap_enable < 0 || ap_enable > 1)
  {
    LOG_WARN("AP模式存储值 %d 无效，重置为默认值 %d", ap_enable, AP_MODE_ENABLE_DEFAULT);
    ap_enable = AP_MODE_ENABLE_DEFAULT;
    sf_table.write(STORAGE_WIFI_AP_ENABLE, ap_enable);
  }
  else
  {
    LOG_INFO("读取AP模式存储值: %d", ap_enable);
  }
  config->ap_enable = ap_enable;

  // 读取STA模式启用状态
  int sta_enable = sf_table.readInt(STORAGE_WIFI_STA_ENABLE);
  if (sta_enable < 0 || sta_enable > 1)
  {
    LOG_WARN("STA模式存储值 %d 无效，重置为默认值 %d", sta_enable, STA_MODE_ENABLE_DEFAULT);
    sta_enable = STA_MODE_ENABLE_DEFAULT;
    sf_table.write(STORAGE_WIFI_STA_ENABLE, sta_enable);
  }
  else
  {
    LOG_INFO("读取STA模式存储值: %d", sta_enable);
  }
  config->sta_enable = sta_enable;

  LOG_INFO("WiFi配置恢复完成: AP=%d, STA=%d", config->ap_enable, config->sta_enable);
}

/**
 * @brief 从存储中恢复蓝牙HID设备的配置
 * @note 读取存储中的启用状态并应用到蓝牙鼠标模块
 * @return true 蓝牙HID已启用（非禁用模式），false 蓝牙HID未启用
 */
bool ble_mouse_restore_config(void)
{
  // 定义默认值，不启用
  uint8_t default_value = 0;
  bool is_enabled = false;

  // 从存储中读取配置值
  uint8_t stored_value = sf_table.readInt(STORAGE_BLE_HID_DEVICE_MODE);

  // 判断读取的值是否在有效范围内
  if (stored_value >= DEVICE_MODE_MAX)
  {
    LOG_WARN("[蓝牙HID设备] 存储值 %d 超出有效范围(0-%d)，使用默认值%d",
             stored_value, DEVICE_MODE_MAX - 1, default_value);

    stored_value = default_value;

    // 将默认值写回存储
    sf_table.write(STORAGE_BLE_HID_DEVICE_MODE, stored_value);

    // 触发保存倒计时
    if (system_events != NULL)
    {
      xEventGroupSetBits(system_events, EVENT_SAVE_TIMER_START);
      LOG_INFO("[蓝牙鼠标] 默认值已写回存储，启动保存倒计时");
    }
  }

  // 根据最终值进行Switch判断
  switch (stored_value)
  {
  case Disabled:
    ble_hid_set_mode(Disabled);
    LOG_INFO("[蓝牙HID] 模式: 禁用");
    is_enabled = false;
    break;

  case Mouse:
    ble_hid_set_mode(Mouse);
    LOG_INFO("[蓝牙HID] 模式: 鼠标");
    is_enabled = true;
    break;

  case KeyboardMouse:
    ble_hid_set_mode(KeyboardMouse);
    LOG_INFO("[蓝牙HID] 模式: 键鼠");
    is_enabled = true;
    break;

  case Keyboard:
    ble_hid_set_mode(Keyboard);
    LOG_INFO("[蓝牙HID] 模式: 键盘");
    is_enabled = true;
    break;

  case TouchPad:
    ble_hid_set_mode(TouchPad);
    LOG_INFO("[蓝牙HID] 模式: 触摸板");
    is_enabled = true;
    break;

  case AbsoluteMouse:
    ble_hid_set_mode(AbsoluteMouse);
    LOG_INFO("[蓝牙HID] 模式: 绝对坐标鼠标");
    is_enabled = true;
    break;

  default:
    LOG_WARN("[蓝牙HID] 未知模式: %d", stored_value);
    ble_hid_set_mode(Disabled);
    is_enabled = false;
    break;
  }

  return is_enabled;
}
bool ble_hid_enabled = false; // 全局变量，记录蓝牙HID是否启用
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

  // ==========|初始化开始|=========

  // 注:ESPNOW必须在WiFi连接前初始化才能共存，蓝牙应用必须在WiFi设置模式前初始化否则报错

  // ==--==|蓝牙|==--==
  ble_hid_enabled = ble_mouse_restore_config(); // 从Flash恢复配置 读取储存的设置->设置蓝牙功能是否启用
  network_BleMouse_init();                      // 同一时间只能启用一种控制方式-> 键盘 鼠标 键盘+鼠标 绝对鼠标 触摸板

  // ==--==|设置WiFi模式|==--==
  init_wifi_config_default(&sf_wifi_config);

  loadWiFiConfigFromFlash(&sf_wifi_config); // 从Flash恢复WiFi配置

  // 如果蓝牙HID已经启用，则不设置WiFi模式
  if (!ble_hid_enabled)
  {
    network_wifi_configure_mode(); // 根据配置设置WiFi模式
  }
  else
  {
    LOG_WARN("[WiFi网络服务] 蓝牙HID已启用，跳过WiFi模式设置");
  }

  // 测试结果
  // WiFi.mode(WIFI_MODE_NULL); // 蓝牙鼠标正常使用和控制
  // WiFi.mode(WIFI_MODE_STA);    // 蓝牙无法正常工作，重启后蓝牙会连接上，并且键鼠可以工作1秒，随后无法控制，一分钟左右电脑显示蓝牙断连
  // WiFi.mode(WIFI_MODE_AP); // 蓝牙可连接，但是屏幕卡死了，无法操控
  // WiFi.mode(WIFI_MODE_APSTA);  // 蓝牙可连接，但是屏幕卡死了，无法操控

  // ==--==|ESP-NOW|==--==

  if (!ble_hid_enabled && (sf_wifi_config.ap_enable || sf_wifi_config.sta_enable))
  {
    network_espnow_init(); // 必须在设置WiFi工作模式后初始化 STA、AP+STA可双向发送 AP模式只能接收
  }

  // ==--==|WiFi连接|==--==
  if (!ble_hid_enabled)
  {
    // 如果蓝牙未启用，则启动WiFi
    // 先启动AP热点 -> 延时2000ms
    network_wifi_ap_start(&sf_wifi_config);
    // 启动STA连接
    network_wifi_start_connect(&sf_wifi_config);
  }
  else
  {
    LOG_WARN("[WiFi网络服务] 蓝牙HID已启用，WiFi启动已跳过，仅使用蓝牙功能");
  }

  // ==--==|网络中间件相关初始化|==--==
  heartLink.begin(onTransmit); // 设置心跳包传输回调函数
  loadDeviceConfigs();         // 从Flash加载设备配置到心跳管理系统
  if (!ble_hid_enabled && (sf_wifi_config.ap_enable || sf_wifi_config.sta_enable))
  {
    sf_udp.begin(localPort, udpDataCallback);
  }
  // ==========|初始化结束通知|=========

  if (system_events != NULL)
  {
    xEventGroupSetBits(system_events, EVENT_NETWORK_CONNECTED);
    LOG_INFO("[WiFi网络服务] 初始化完成，已通知系统");
  }
}

void network_loop()
{
  network_espnow_loop();

  processEspNowTxQueue();

  // 如果蓝牙未启用，且至少有一个WiFi模式启用，则执行WiFi相关循环
  if (!ble_hid_enabled && (sf_wifi_config.ap_enable || sf_wifi_config.sta_enable))
  {
    network_wifi_config_loop();
    heartbeatTick();
    network_ap_scan_clients(); // 会检测是否启用ap模式
  }
}
