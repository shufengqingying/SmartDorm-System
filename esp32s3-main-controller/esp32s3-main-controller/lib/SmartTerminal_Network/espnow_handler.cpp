#include "network.h" // 网络服务头文件
#include "network_api.h" // 网络模块对外接口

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

void network_espnow_init(void)
{
}

void network_espnow_loop(void)
{
}
