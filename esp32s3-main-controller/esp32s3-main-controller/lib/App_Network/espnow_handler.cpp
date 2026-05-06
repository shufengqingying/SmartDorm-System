#include "network.h"     // 网络服务头文件
#include "network_api.h" // 网络模块对外接口

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

// 日志标签
#define LOG_TAG "ESPNOW"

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

static const char *TAG = "ESPNOW_RX"; // 你可以改成 "ESPNOW" 或 "NETWORK"
void handleEspNowReceivedData(const uint8_t *src_mac, const uint8_t *data, int data_len)
{
    // ESPNOW_LOGD(TAG, "Received %d bytes", data_len);

    // 基本检查
    if (espNowRxQueue == NULL || data_len <= 0 || data == NULL || src_mac == NULL)
    {
        return;
    }

    // 第一步：生成 MAC 字符串
    char mac_str[20]; // "[FF:FF:FF:FF:FF:FF]" = 19 chars + '\0'
    snprintf(mac_str, sizeof(mac_str), "[%02X:%02X:%02X:%02X:%02X:%02X]",
             src_mac[0], src_mac[1], src_mac[2],
             src_mac[3], src_mac[4], src_mac[5]);

    // 第二步：安全复制原始数据为字符串（自动截断）
    char data_str[ESPNOW_BUFFER_SIZE + 1];  // +1 保证能放 '\0'
    size_t max_copy = sizeof(data_str) - 1; // 最多能复制多少字节
    size_t copy_len = (data_len > (int)max_copy) ? max_copy : (size_t)data_len;

    memcpy(data_str, data, copy_len);
    data_str[copy_len] = '\0'; // 确保以 null 结尾

    // 第三步：合成最终消息（snprintf 自动截断并 null-terminate）
    EspNowMsg_t rxMsg;
    snprintf(rxMsg.data, sizeof(rxMsg.data), "%s%s", mac_str, data_str);

    // 第四步：发送到队列
    xQueueSend(espNowRxQueue, &rxMsg, 0);
}

/**
 * @brief 检查并初始化ESP-NOW广播对等设备
 *
 * 等待WiFi连接成功后，获取当前信道并添加广播peer。
 * 通过静态标志位确保只执行一次。
 */
void network_espnow_check_and_add_peer(void)
{
    static bool peer_added = false;

    // 已添加则跳过
    if (peer_added)
        return;

    // 等待WiFi连接成功
    if (WiFi.status() != WL_CONNECTED)
        return;

    // 获取当前WiFi实际信道
    uint8_t currentChannel = 0;
    wifi_second_chan_t secondChan;
    esp_wifi_get_channel(&currentChannel, &secondChan);
    LOG_INFO("[ESP-NOW] 当前WiFi信道: %d", currentChannel);

    // 添加广播对等设备
    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, broadcastAddr, 6);
    peerInfo.channel = currentChannel;
    peerInfo.encrypt = false;

    if (esp_now_add_peer(&peerInfo) != ESP_OK)
    {
        LOG_WARN("[ESP-NOW] 添加广播对等设备失败（可能已存在）");
    }
    else
    {
        LOG_INFO("[ESP-NOW] 广播对等设备已添加，信道: %d", currentChannel);
    }

    peer_added = true;
}

void network_espnow_init(void)
{
    // 检查ESP-NOW模式是否启用
    // if (!sf_wifi_config.espnow_enable)
    // {
    //     LOG_INFO("[ESP-NOW] 模式未启用，跳过初始化");
    //     return;
    // }

    LOG_INFO("[ESP-NOW] 开始初始化...");

    // 初始化ESP-NOW
    if (esp_now_init() != ESP_OK)
    {
        LOG_ERROR("[ESP-NOW] 初始化失败");
        return;
    }

    // 注册发送回调函数
    esp_now_register_send_cb(OnDataSent);

    // 注册接收回调函数
    esp_now_register_recv_cb(OnDataRecv);

    LOG_INFO("[ESP-NOW] 初始化完成");
}

void network_espnow_loop(void)
{
    // 循环检测WiFi连接，连接后自动添加广播peer
    network_espnow_check_and_add_peer();
}
