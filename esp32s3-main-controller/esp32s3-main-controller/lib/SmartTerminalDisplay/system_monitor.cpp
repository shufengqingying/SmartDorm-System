#include "LVGLBackendManager.h"
#include <WiFi.h> // 确保包含了WiFi库

#include "esp_netif.h"
#include "esp_wifi.h"

Adafruit_MAX17048 maxlipo; // 电量监测
// WiFi状态监控函数
// WiFi状态监控函数
void WiFi_status_monitoring()
{
    // 获取当前连接的WiFi SSID
    String currentWiFiSSID = WiFi.SSID();

    // 检查WiFi连接状态
    if (WiFi.status() == WL_CONNECTED)
    {
        char wifi_text[45];
        // 显示WiFi名称和信号强度
        snprintf(wifi_text, sizeof(wifi_text), "WiFi: %s (RSSI:%d dBm)", currentWiFiSSID.c_str(), WiFi.RSSI());
        lv_label_set_text(objects.lv_lable_system_monitor_2, wifi_text);

        // 在 lv_lable_system_monitor_4 显示STA模式的IP地址
        IPAddress staIP = WiFi.localIP();
        char sta_ip_text[20];
        snprintf(sta_ip_text, sizeof(sta_ip_text), "STA IP: %d.%d.%d.%d",
                 staIP[0], staIP[1], staIP[2], staIP[3]);
        lv_label_set_text(objects.lv_lable_system_monitor_4, sta_ip_text);
    }
    else
    {
        // 未连接WiFi时的显示
        lv_label_set_text(objects.lv_lable_system_monitor_2, "WiFi: 未连接");
        lv_label_set_text(objects.lv_lable_system_monitor_4, "STA IP: 未连接");
    }

    // 在 lv_lable_system_monitor_3 显示AP名称
    const char *ap_ssid = "SmartDorm_Control"; // 替换为你的AP名称
    char ap_name_text[30];
    snprintf(ap_name_text, sizeof(ap_name_text), "AP名称: %s", ap_ssid);
    lv_label_set_text(objects.lv_lable_system_monitor_3, ap_name_text);

    // 在 lv_lable_system_monitor_5 显示AP的IP地址
    IPAddress apIP = WiFi.softAPIP();
    char ap_ip_text[20];
    snprintf(ap_ip_text, sizeof(ap_ip_text), "AP IP: %d.%d.%d.%d",
             apIP[0], apIP[1], apIP[2], apIP[3]);
    lv_label_set_text(objects.lv_lable_system_monitor_5, ap_ip_text);

    // 在 lv_lable_system_monitor_6 显示AP连接数量
    uint8_t stationCount = WiFi.softAPgetStationNum();
    char ap_conn_text[25];
    snprintf(ap_conn_text, sizeof(ap_conn_text), "AP连接数: %d", stationCount);
    lv_label_set_text(objects.lv_lable_system_monitor_6, ap_conn_text);

    // 在这里增加显示WiFi信道
    uint8_t wifiChannel = WiFi.channel();
    char channel_text[25];
    snprintf(channel_text, sizeof(channel_text), "WiFi信道: %d", wifiChannel);
    lv_label_set_text(objects.lv_lable_system_monitor_7, channel_text);

    // 轮询输出所有已连接设备的IP和MAC地址到串口
    // static uint32_t lastClientPrintTime = 0;
    // if (millis() - lastClientPrintTime >= 5000) { // 每5秒输出一次，避免过于频繁
    //     lastClientPrintTime = millis();

    //     // 正确使用 esp_netif_get_sta_list API
    //     wifi_sta_list_t wifi_sta_list;
    //     esp_netif_sta_list_t netif_sta_list;

    //     // 先获取WiFi STA列表
    //     if (esp_wifi_ap_get_sta_list(&wifi_sta_list) == ESP_OK) {
    //         // 然后获取网络接口STA列表（包含IP信息）
    //         if (esp_netif_get_sta_list(&wifi_sta_list, &netif_sta_list) == ESP_OK) {
    //             if (netif_sta_list.num > 0) {
    //                 Serial.printf("=== AP客户端列表 (数量: %d) ===\n", netif_sta_list.num);

    //                 for (int i = 0; i < netif_sta_list.num; i++) {
    //                     esp_netif_sta_info_t station = netif_sta_list.sta[i];

    //                     // 格式化MAC地址
    //                     char mac_str[18];
    //                     snprintf(mac_str, sizeof(mac_str), "%02X:%02X:%02X:%02X:%02X:%02X",
    //                              station.mac[0], station.mac[1], station.mac[2],
    //                              station.mac[3], station.mac[4], station.mac[5]);

    //                     // 直接获取IP地址
    //                     Serial.printf("[客户端%d] MAC: %s, IP: %d.%d.%d.%d\n",
    //                                 i + 1, mac_str,
    //                                 station.ip.addr & 0xFF,
    //                                 (station.ip.addr >> 8) & 0xFF,
    //                                 (station.ip.addr >> 16) & 0xFF,
    //                                 (station.ip.addr >> 24) & 0xFF);
    //                 }
    //                 Serial.println("================================");
    //             } else {
    //                 Serial.println("=== 当前没有设备连接到AP ===");
    //             }
    //         } else {
    //             Serial.println("=== 获取网络接口STA列表失败 ===");
    //         }
    //     } else {
    //         Serial.println("=== 获取WiFi STA列表失败 ===");
    //     }
    // }
}

// 电量检测
void Battery_level_monitoring()
{
    float cellVoltage = maxlipo.cellVoltage();
    if (isnan(cellVoltage))
    {
        Serial.println("Failed to read cell voltage, check battery is connected!");
        delay(2000);
        return;
    }

    // 电量百分比显示
    int battery = maxlipo.cellPercent();
    if (battery > 100)
        battery = 100;
    map(battery, 0, 97, 0, 100);
    lv_label_set_text_fmt(objects.ui_lable_dian_liang, "%d", battery);

    // 分离整数和小数部分显示
    int voltage_int = (int)cellVoltage;
    int voltage_dec = (int)((cellVoltage - voltage_int) * 1000);

    char voltage_text[32];
    snprintf(voltage_text, sizeof(voltage_text), "电池电压: %d.%03d V", voltage_int, voltage_dec);
    lv_label_set_text(objects.lv_lable_system_monitor_1, voltage_text);
}

void system_monitor_setup()
{
    maxlipo.begin(); // 电量监测
}

void system_monitor_update()
{
    //=-=|二级时间轮 1000ms|=-=//
    static uint32_t time_1000;
    if ((uint32_t)(millis() - time_1000) >= 3000)
    {
        time_1000 = millis();
        Battery_level_monitoring();
        WiFi_status_monitoring(); // 新增：调用WiFi状态监控
    }
}