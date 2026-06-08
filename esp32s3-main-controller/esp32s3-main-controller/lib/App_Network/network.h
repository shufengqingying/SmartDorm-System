#ifndef _NETWORK_H_
#define _NETWORK_H_

#include <Arduino.h>

// 项目内部头文件
#include "app_global_types.h"   // 系统全局类型定义
#include "app_rtos_resources.h" // 系统 RTOS 全局资源

//==--==|系统库|==--==//
#include <WiFi.h>
#include "esp_wifi.h"
#include <esp_now.h>
#include <WiFiMulti.h> // 列表WiFi连接库
#include <Arduino_json.h>

#include "esp_hmac.h" // HMAC消息认证码库

//==--==|中间件工具库|==--==//
#include "SF_HeartLink.h"  //网络心跳管理库
#include "SF_UDP_ESP32.h"  //UDP通讯库
#include "SF_FlashTable.h" //储存管理库
#include "SF_Log.h"        //日志库

#include <BleMouse.h>     // 蓝牙鼠标库
extern BleMouse bleMouse; // 可自定义设备名、制造商、电池电量
//==========|ESP-NOW相关|==========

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
extern void network_espnow_init();

/**
 * @brief ESP-NOW 通信子系统循环处理
 * @note 网络系统层
 * @return void
 */
extern void network_espnow_loop();

//==========|WiFi相关|==========

// 默认WiFi信息设置
#define STA_MODE_ENABLE_DEFAULT 0 // STA模式默认 (1:启用, 0:禁用)
#define AP_MODE_ENABLE_DEFAULT 0  // AP模式默认  (1:启用, 0:禁用)

#define MAX_STA_NETWORKS 1     // 最大支持的STA网络数量
#define DEFAULT_WIFI_ENABLED 1 // 是否启用默认WiFi,当无有效配置时使用默认WiFi连接

#define DEFAULT_AP_IP_ADDR 10, 255, 255, 1      // AP默认IP地址
#define DEFAULT_AP_GATEWAY_ADDR 10, 255, 255, 1 // AP默认网关
#define DEFAULT_AP_SUBNET_ADDR 255, 255, 255, 0 // AP默认子网掩码

typedef struct
{
    // ==--==|开关使能|==--==
    // uint8_t wifi_enable; // WiFi总开关，似乎不需要这个，暂时保留

    uint8_t sta_enable;    // STA模式是否启用
    uint8_t ap_enable;     // AP模式是否启用
    uint8_t espnow_enable; // espnow模式是否启用

    // 记录最近连接过的WiFi网络列表，最多支持MAX_STA_NETWORKS个
    struct
    {
        char ssid[33];     // WiFi名称，最大32字符 + 1 null terminator
        char password[64]; // WiFi密码，最大63字符 + 1 null terminator
    } sta_networks[MAX_STA_NETWORKS];

    // ==--==|默认WiFi配置|==--==
    uint8_t use_default_wifi; // 是否启用默认WiFi（当无有效配置时）

    // ==--==|STA模式状态|==--==

    uint8_t sta_connected;   // 是否已连接
    char sta_current_ip[16]; // 当前IP地址 xxx.xxx.xxx.xxx
    int32_t sta_rssi;        // 信号强度

    // ==--==|AP模式配置|==--==

    char ap_ssid[33];     // AP热点名称
    char ap_password[64]; // AP密码
    IPAddress ap_ip;      // AP固定IP
    IPAddress ap_gateway; // AP网关
    IPAddress ap_subnet;  // AP子网掩码

    // ==--==|AP模式状态|==--==
    uint8_t ap_sta_count; // 连接的客户端数量

    // ==--==|其他信息|==--==
    uint8_t wifi_channel; // 当前信道，ap和sta共用一个信道，当连接路由器时，两种信道会自动切换以匹配路由器信道

} WifiConfig_Sta_t;

extern WifiConfig_Sta_t sf_wifi_config; // 全局WiFi配置结构体实例

/**
 * @brief WiFi 配置子系统初始化
 * @note 网络系统层，负责从存储加载WiFi配置参数
 * @return void
 */
extern void network_wifi_config_init(void);

/**
 * @brief WiFi 配置子系统循环处理
 * @note 网络系统层，处理配置更新等事务
 * @return void
 */
extern void network_wifi_config_loop(void);

/**
 * @brief WiFi模式枚举
 * @note 用于WiFi配置模块，定义设备的工作模式
 */
typedef enum
{
    WIFI_CONFIG_MODE_NULL = 0,                // 空模式 - 关闭WiFi射频
    WIFI_CONFIG_MODE_STATION_ONLY,            // 仅站点模式 - 设备作为工作站连接外部热点
    WIFI_CONFIG_MODE_ACCESS_POINT_ONLY,       // 仅接入点模式 - 设备自身作为热点
    WIFI_CONFIG_MODE_STATION_AND_ACCESS_POINT // 站点和接入点双模式 - 同时作为工作站和热点
} wifi_config_mode_t;

extern uint8_t network_wifi_configure_mode();

/**
 * @brief 设置WiFi工作模式的中转接口
 *
 * @param mode WiFi模式
 * @return uint8_t 设置结果
 * @retval 1 设置成功
 * @retval 0 设置失败
 * @note 该函数作为network模块调用WiFi.mode()的接口，解耦具体实现
 */
extern uint8_t network_wifi_set_mode(wifi_config_mode_t mode);

/**
 * @brief WiFi开始连接时的状态枚举
 */
typedef enum
{
    WIFI_CONNECT_ERROR = 0,   // 错误（参数错误或连接失败）
    WIFI_CONNECT_ALREADY = 1, // 已连接（调用时已经处于连接状态）
    WIFI_CONNECT_INIT = 2     // 正在连接（成功发起连接请求）
} wifi_connect_status_t;

/**
 * @brief 初始化WiFi配置结构体为默认值
 * @param config 指向WifiConfig_Sta_t结构体的指针
 */
extern void init_wifi_config_default(WifiConfig_Sta_t *config);

/**
 * @brief 开始WiFi连接
 * @param config 指向WifiConfig_Sta_t结构体的指针
 */
extern void network_wifi_start_connect(WifiConfig_Sta_t *config);
/**
 * @brief 建立WiFi AP模式（使用配置结构体中的参数）
 * @param config 指向WifiConfig_Sta_t结构体的指针
 * @note 无返回值，内部处理错误
 */
extern void network_wifi_ap_start(WifiConfig_Sta_t *config);

/**
 * @brief 连接WiFi网络的中转接口
 *
 * @param ssid WiFi名称
 * @param password WiFi密码
 * @return wifi_connect_status_t 连接状态
 * @retval WIFI_CONNECT_ERROR    错误（参数错误或连接失败）
 * @retval WIFI_CONNECT_ALREADY  已连接（调用时已经处于连接状态）
 * @retval WIFI_CONNECT_INIT     正在连接（成功发起连接请求）
 * @note 该函数作为network模块调用WiFi.begin的接口，解耦具体实现
 */
extern wifi_connect_status_t network_wifi_connect(const char *ssid, const char *password);

/**
 * @brief WiFi运行时连接状态枚举
 */
typedef enum
{
    WIFI_STATE_DISCONNECTED = 0,      // 未连接
    WIFI_STATE_CONNECTED = 1,         // 已连接
    WIFI_STATE_CONNECTING = 2,        // 连接中
    WIFI_STATE_CONNECTION_FAILED = 3, // 连接失败
    WIFI_STATE_NO_SSID_AVAIL = 4,     // 找不到网络
    WIFI_STATE_CONNECTION_LOST = 5,   // 连接丢失
    WIFI_STATE_IDLE = 6,              // 空闲状态
    WIFI_STATE_UNKNOWN = 7            // 未知状态
} wifi_state_t;

/**
 * @brief 检查当前WiFi连接状态
 *
 * @return wifi_state_t 当前WiFi状态
 * @retval WIFI_STATE_CONNECTED    已连接
 * @retval WIFI_STATE_DISCONNECTED 未连接
 * @retval WIFI_STATE_CONNECTING   连接中
 * @retval 其他状态                其他
 * @note 该函数作为network模块调用WiFi.status()的接口，解耦具体实现
 */
extern wifi_state_t network_wifi_check_status(void);

/**
 * @brief 复位WiFi硬件和软件
 * @return 1表示成功，0表示失败
 */
extern uint8_t network_wifi_hard_reset(void);

/**
 * @brief 从Flash存储中恢复WiFi网络配置
 */
extern void loadWiFiConfigFromFlash(WifiConfig_Sta_t *config);

/**
 * @brief 添加一个WiFi网络到连接列表
 * @param ssid WiFi名称
 * @param password WiFi密码
 */
extern void wifi_multi_add_network(const char *ssid, const char *password);

/**
 * @brief WiFi连接状态枚举（与Arduino的wl_status_t对应）
 */
typedef enum
{
    WIFI_STATUS_IDLE = 0,            // 空闲状态
    WIFI_STATUS_NO_SSID_AVAIL = 1,   // 找不到网络
    WIFI_STATUS_SCAN_COMPLETED = 2,  // 扫描完成
    WIFI_STATUS_CONNECTED = 3,       // 已连接
    WIFI_STATUS_CONNECT_FAILED = 4,  // 连接失败
    WIFI_STATUS_CONNECTION_LOST = 5, // 连接丢失
    WIFI_STATUS_DISCONNECTED = 6     // 未连接
} wifi_status_t;

/**
 * @brief 运行WiFiMulti连接管理
 * @param connectTimeout 连接超时时间（毫秒）
 * @return wifi_status_t 连接状态，WIFI_STATUS_CONNECTED表示连接成功
 */
extern wifi_status_t network_wifi_multi_run(uint32_t connectTimeout);

//==========|WiFi AP启动接口|==========

/**
 * @brief 配置WiFi AP模式的网络参数
 * @param local_ip AP的静态IP地址
 * @param gateway 网关地址
 * @param subnet 子网掩码
 * @note 无返回值，内部处理错误
 */
extern void wifi_ap_config(IPAddress local_ip, IPAddress gateway, IPAddress subnet);
/**
 * @brief 启动WiFi AP模式
 * @param ssid AP的SSID名称
 * @param password AP的密码（可为空字符串表示开放网络）
 * @note 无返回值，内部处理错误
 */
extern void wifi_ap_start(const char *ssid, const char *password);

/**
 * @brief 更新AP的客户端数量统计
 * @param config 指向WifiConfig_Sta_t结构体的指针
 */
extern void network_wifi_ap_update_client_count(WifiConfig_Sta_t *config);

/**
 * @brief ESP-NOW数据发送回调函数
 * @param mac_addr 目标设备的MAC地址（6字节数组）
 * @param status 发送状态（ESP_NOW_SEND_SUCCESS / ESP_NOW_SEND_FAIL）
 */
extern void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status);

/**
 * @brief ESP-NOW数据接收回调函数
 * @param src_mac 源设备MAC地址（6字节数组）
 * @param data 接收到的数据指针
 * @param data_len 接收到的数据长度（字节）
 */
extern void OnDataRecv(const uint8_t *src_mac, const uint8_t *data, int data_len);

extern uint8_t broadcastAddr[]; // 广播地址

/**
 * @brief 解析传感器数据并更新界面显示
 * @param src_mac 源设备MAC地址（6字节数组）
 * @param data 接收到的数据指针
 * @param data_len 接收到的数据长度
 * @return true-传感器数据解析成功，false-非传感器数据或长度不匹配
 */
extern bool parse_sensor_data(const uint8_t *src_mac, const uint8_t *data, int data_len);

extern void onenet_init();
extern void onenet_loop();

extern void ntp_init();
extern void ntp_loop();

#endif // NETWORK_H