#ifndef _NETWORK_H_
#define _NETWORK_H_

#include <Arduino.h>
#include "esp_log.h"

// 项目内部头文件
#include "smart_terminal_defs.h" // 类型定义：枚举、结构体、常量
#include "smart_terminal_rtos.h" // FreeRTOS相关：队列、事件组、任务句柄

/**
 * @brief 处理 ESP-NOW 接收到的数据包
 *
 * 该函数用于解耦 ESP-NOW 接收回调与业务逻辑，仅需发送方 MAC 和数据内容。
 *
 * @param src_mac 指向发送方 MAC 地址的指针（6 字节）
 * @param data    指向接收到的原始数据载荷的指针
 * @param data_len 接收到的数据长度（字节数）
 */
extern void handleEspNowReceivedData(const uint8_t *src_mac, const uint8_t *data, int data_len);

/**
 * @brief ESP-NOW 通信子系统初始化
 * @note 网络系统层
 * @return void
 */
extern void network_espnow_init(void);

/**
 * @brief ESP-NOW 通信子系统循环处理
 * @note 网络系统层
 * @return void
 */
extern void network_espnow_loop(void);

// 日志分级配置（仅本文件生效）
// 日志级别定义（数值越小，级别越高）
#define ESPNOW_LOG_LEVEL_NONE 0
#define ESPNOW_LOG_LEVEL_ERROR 1
#define ESPNOW_LOG_LEVEL_WARN 2
#define ESPNOW_LOG_LEVEL_INFO 3
#define ESPNOW_LOG_LEVEL_DEBUG 4

// 在这里设置本模块的日志输出级别
#define ESPNOW_LOG_LEVEL ESPNOW_LOG_LEVEL_DEBUG

#if ESPNOW_LOG_LEVEL > ESPNOW_LOG_LEVEL_NONE

// 宏：仅当请求级别 >= 当前设定级别时才启用
#if ESPNOW_LOG_LEVEL >= ESPNOW_LOG_LEVEL_DEBUG
#define ESPNOW_LOGD(tag, ...) ESP_LOGD(tag, __VA_ARGS__)
#else
#define ESPNOW_LOGD(tag, ...) \
    do                        \
    {                         \
    } while (0)
#endif

#if ESPNOW_LOG_LEVEL >= ESPNOW_LOG_LEVEL_INFO
#define ESPNOW_LOGI(tag, ...) ESP_LOGI(tag, __VA_ARGS__)
#else
#define ESPNOW_LOGI(tag, ...) \
    do                        \
    {                         \
    } while (0)
#endif

#if ESPNOW_LOG_LEVEL >= ESPNOW_LOG_LEVEL_WARN
#define ESPNOW_LOGW(tag, ...) ESP_LOGW(tag, __VA_ARGS__)
#else
#define ESPNOW_LOGW(tag, ...) \
    do                        \
    {                         \
    } while (0)
#endif

#if ESPNOW_LOG_LEVEL >= ESPNOW_LOG_LEVEL_ERROR
#define ESPNOW_LOGE(tag, ...) ESP_LOGE(tag, __VA_ARGS__)
#else
#define ESPNOW_LOGE(tag, ...) \
    do                        \
    {                         \
    } while (0)
#endif

#else
// 完全关闭所有日志
#define ESPNOW_LOGD(tag, ...) \
    do                        \
    {                         \
    } while (0)
#define ESPNOW_LOGI(tag, ...) \
    do                        \
    {                         \
    } while (0)
#define ESPNOW_LOGW(tag, ...) \
    do                        \
    {                         \
    } while (0)
#define ESPNOW_LOGE(tag, ...) \
    do                        \
    {                         \
    } while (0)
#endif

#endif // NETWORK_H