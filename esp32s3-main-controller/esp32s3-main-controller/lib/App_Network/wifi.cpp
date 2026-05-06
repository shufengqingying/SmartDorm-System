#include "network.h" // 网络服务头文件

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

// 日志标签
#define LOG_TAG "WiFiModule"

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

extern WiFiMulti wifiMulti; // WiFiMulti对象，用于管理多个WiFi连接

/**
 * 接口内容有
 * WiFi模式设置和读取
 *
 *
 *
 *
 *
 */
//==========|WiFi接口|==========

void wifi_config_set_sta_enable(bool enable)
{
    // 限制输入值只能为0或1
    sf_wifi_config.sta_enable = (enable) ? 1 : 0;

    LOG_INFO("STA模式已%s", sf_wifi_config.sta_enable ? "启用" : "禁用");
}
void wifi_config_set_ap_enable(bool enable)
{
    // 限制输入值只能为0或1
    sf_wifi_config.ap_enable = (enable) ? 1 : 0;

    LOG_INFO("AP模式已%s", sf_wifi_config.ap_enable ? "启用" : "禁用");
}
uint8_t wifi_config_get_sta_enable(void)
{
    return sf_wifi_config.sta_enable;
}
uint8_t wifi_config_get_ap_enable(void)
{
    return sf_wifi_config.ap_enable;
}

/**
 * @brief 运行WiFiMulti连接管理
 * @param connectTimeout 连接超时时间（毫秒）
 * @return wifi_status_t 连接状态，WIFI_STATUS_CONNECTED表示连接成功
 */
wifi_status_t network_wifi_multi_run(uint32_t connectTimeout)
{
    uint8_t status;

    // 如果connectTimeout为0，不传入参数（使用WiFiMulti的默认行为）
    if (connectTimeout == 0)
    {
        status = wifiMulti.run(); // 不传参，使用默认值
    }
    else
    {
        status = wifiMulti.run(connectTimeout); // 传入指定的超时时间
    }

    // 将Arduino的wl_status_t映射到自定义的wifi_status_t
    switch (status)
    {
    case WL_CONNECTED:
        return WIFI_STATUS_CONNECTED;
    case WL_NO_SSID_AVAIL:
        return WIFI_STATUS_NO_SSID_AVAIL;
    case WL_CONNECT_FAILED:
        return WIFI_STATUS_CONNECT_FAILED;
    case WL_CONNECTION_LOST:
        return WIFI_STATUS_CONNECTION_LOST;
    case WL_DISCONNECTED:
        return WIFI_STATUS_DISCONNECTED;
    case WL_IDLE_STATUS:
        return WIFI_STATUS_IDLE;
    case WL_SCAN_COMPLETED:
        return WIFI_STATUS_SCAN_COMPLETED;
    default:
        return WIFI_STATUS_DISCONNECTED;
    }
}

/**
 * @brief 添加一个WiFi网络到连接列表
 * @param ssid WiFi名称
 * @param password WiFi密码
 */
void wifi_multi_add_network(const char *ssid, const char *password)
{
    if (ssid == NULL || strlen(ssid) == 0)
    {
        LOG_WARN("添加WiFi失败：SSID为空");
        return;
    }

    if (password == NULL)
    {
        password = "";
    }

    wifiMulti.addAP(ssid, password);
    LOG_INFO("已添加WiFi: %s", ssid);
}

//==========|WiFi AP启动接口|==========

void wifi_ap_config(IPAddress local_ip, IPAddress gateway, IPAddress subnet)
{
    if (local_ip == INADDR_NONE || gateway == INADDR_NONE || subnet == INADDR_NONE)
    {
        LOG_ERROR("AP网络配置失败：IP地址参数无效");
        return;
    }

    if (!WiFi.softAPConfig(local_ip, gateway, subnet))
    {
        LOG_ERROR("AP网络配置失败");
    }
    else
    {
        LOG_INFO("AP网络配置成功 - IP: %s", local_ip.toString().c_str());
    }
}

void wifi_ap_start(const char *ssid, const char *password)
{
    if (ssid == NULL || strlen(ssid) == 0)
    {
        LOG_ERROR("AP启动失败：SSID不能为空");
        return;
    }

    if (password == NULL)
    {
        password = "";
    }

    if (!WiFi.softAP(ssid, password))
    {
        LOG_ERROR("AP启动失败 - SSID: %s", ssid);
    }
    else
    {
        LOG_INFO("AP启动成功 - SSID: %s, IP: %s",
                 ssid,
                 WiFi.softAPIP().toString().c_str());
    }
}

void network_wifi_ap_update_client_count(WifiConfig_Sta_t *config)
{
    if (config == NULL || !config->ap_enable)
    {
        return;
    }

    // 检查AP模式是否真的启动了
    if (WiFi.getMode() == WIFI_MODE_AP || WiFi.getMode() == WIFI_MODE_APSTA)
    {
        uint8_t current_count = WiFi.softAPgetStationNum();

        // 如果客户端数量发生变化，记录日志
        if (current_count != config->ap_sta_count)
        {
            LOG_INFO("AP客户端数量变化: %d -> %d", config->ap_sta_count, current_count);
            config->ap_sta_count = current_count;
        }
    }
}

uint8_t network_wifi_configure_mode()
{
    // 定义枚举变量用于设置WiFi模式，默认关闭射频模块
    wifi_config_mode_t mode = WIFI_CONFIG_MODE_NULL;
    // 用于存储模式名称的字符串
    const char *mode_name = "NULL模式";

    // 如果STA和AP都启用，设置为共存模式
    if (sf_wifi_config.sta_enable && sf_wifi_config.ap_enable)
    {
        mode = WIFI_CONFIG_MODE_STATION_AND_ACCESS_POINT;
        mode_name = "AP+STA共存模式";
    }
    // 否则如果只有AP启用，设置为AP模式
    else if (sf_wifi_config.ap_enable)
    {
        mode = WIFI_CONFIG_MODE_ACCESS_POINT_ONLY;
        mode_name = "仅AP模式";
    }
    // 否则如果只有STA启用，设置为STA模式
    else if (sf_wifi_config.sta_enable)
    {
        mode = WIFI_CONFIG_MODE_STATION_ONLY;
        mode_name = "仅STA模式";
    }
    else
    {
        mode_name = "NULL模式(关闭射频)";
    }

    LOG_INFO("正在设置WiFi模式: %s\n", mode_name);

    if (network_wifi_set_mode(mode) != 1)
    {
        LOG_ERROR("WiFi模式设置失败");
        return 0;
    }
    else
    {
        LOG_INFO("WiFi模式设置成功");
        return 1;
    }
}
