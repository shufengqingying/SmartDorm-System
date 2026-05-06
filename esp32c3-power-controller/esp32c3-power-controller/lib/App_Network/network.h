#ifndef NETWORK_H
#define NETWORK_H

#include "app_global_types.h"   // 系统全局类型定义
#include "app_rtos_resources.h" // 系统 RTOS 全局资源

#include "WiFi.h"
#include <WiFiMulti.h>  // 列表WiFi连接库
#include <ArduinoOTA.h> // OTA远程升级库
#include "esp_wifi.h"
#include <esp_now.h>

#include <Arduino_json.h>

//==--==|工具中间件库|==--==
#if (FEATURE_STORAGE_ENABLE == FEATURE_ON) // 判断存储模块功能是否开启
#include "SF_FlashTable.h"                 // Flash 表格
#endif

#include "SF_Log.h"       // 全局日志
#include "SF_UDP_ESP32.h" //UDP通讯库
#include "SF_HeartLink.h" //网络心跳管理库



/**
 * @brief 解析并执行控制指令
 * @param jsonData 已解析的JSON对象
 * @return true-指令已处理，false-指令处理失败
 */
extern bool parse_control_message(JSONVar jsonData);

/**
 * @brief 处理UDP接收到的消息
 * @param data 接收到的数据内容
 * @param remoteIp 发送方IP地址
 */
extern void process_udp_message(const String &data, const String &remoteIp);

#endif // NETWORK_H