#include "network.h"     // 网络服务头文件
#include "network_api.h" // 网络模块对外接口

// 在文件开头添加日志定义
#define ENABLE_LOG_INFO 1  // 信息日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关

// 日志标签
#define LOG_TAG "WiFiConfigManager"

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

const char *ssid1 = "SFQY2";
const char *password1 = "123456789";

const char *ssid2 = "ABCD";
const char *password2 = "123456789";

// 用于 AP 模式（ESP32 自建热点）
const char *ap_ssid = "SmartDorm_Control";
const char *ap_password = "123456789";

WifiConfig_Sta_t sf_wifi_config; // 全局WiFi配置结构体实例

void init_wifi_config_default(WifiConfig_Sta_t *config)
{
    if (config == NULL)
        return;

    // STA模式配置
    config->sta_enable = STA_MODE_ENABLE_DEFAULT;

    // 默认WiFi配置
    config->use_default_wifi = DEFAULT_WIFI_ENABLED;

    // STA模式状态
    config->sta_connected = false;
    config->sta_current_ip[0] = '\0';
    config->sta_rssi = 0;

    // ESPNOW默认配置
    config->espnow_enable = 0;

    // AP模式配置
    strcpy(config->ap_ssid, ap_ssid);
    strcpy(config->ap_password, ap_password);
    config->ap_ip = IPAddress(DEFAULT_AP_IP_ADDR);
    config->ap_gateway = IPAddress(DEFAULT_AP_GATEWAY_ADDR);
    config->ap_subnet = IPAddress(DEFAULT_AP_SUBNET_ADDR);
    config->ap_enable = AP_MODE_ENABLE_DEFAULT;

    // AP模式状态
    config->ap_sta_count = 0;

    // 其他信息
    config->wifi_channel = 0;
}

/**
 * @brief 将最近连接过的WiFi网络添加到连接列表
 * @param config WiFi配置结构体指针
 */
void network_wifi_connect_all(WifiConfig_Sta_t *config)
{
    if (config == NULL)
    {
        LOG_ERROR("配置指针为空");
        return;
    }

    // 如果STA模式未启用，直接返回
    if (!config->sta_enable)
    {
        LOG_INFO("WiFi未启用，不进行连接");
        return;
    }

    LOG_INFO("开始遍历配置中的WiFi网络");
    LOG_INFO("共%d个配置WiFi", MAX_STA_NETWORKS);

    // 遍历所有配置的WiFi，添加到wifiMulti
    int added_count = 0;
    for (int i = 0; i < MAX_STA_NETWORKS; i++)
    {
        // 检查SSID是否有效（非空）
        if (config->sta_networks[i].ssid[0] == '\0')
        {
            LOG_INFO("配置WiFi[%d]为空，跳过", i);
            continue;
        }

        LOG_INFO("添加配置WiFi[%d]: %s", i, config->sta_networks[i].ssid);
        wifi_multi_add_network(config->sta_networks[i].ssid, config->sta_networks[i].password);
        added_count++;
    }

    if (added_count == 0)
    {
        LOG_WARN("没有有效的配置WiFi可添加");
        return;
    }
}

/**
 * @brief 把默认WiFi添加到连接列表
 * @param config WiFi配置结构体指针
 * @note 当配置中的WiFi都连接失败时调用此函数把默认WiFi添加到连接列表，增加连接成功的机会
 */
void network_wifi_connect_default(WifiConfig_Sta_t *config)
{
    if (config == NULL)
    {
        LOG_ERROR("配置指针为空");
        return;
    }

    // ==--==|检查默认WiFi配置|==--==

    if (!config->use_default_wifi || !config->sta_enable)
    {
        LOG_INFO("默认WiFi未启用，跳过");
        return;
    }

    // 添加三个默认WiFi到连接列表
    wifi_multi_add_network(ssid1, password1);
    wifi_multi_add_network(ssid2, password2);

    // 以下是废案，尝试自己管理WiFi列表失败了，arduino库函数封装得像个黑箱，还是使用wifiMulti吧

    // LOG_INFO("尝试连接默认WiFi: %s", default_ssids[1]);
    // network_wifi_connect(
    //     default_ssids[1],
    //     default_passwords[1]);

    // // 无限循环等待连接结果
    // LOG_INFO("等待连接结果...");
    // while (1)
    // {
    //     vTaskDelay(pdMS_TO_TICKS(1000));

    //     wifi_state_t state = network_wifi_check_status();
    //     Serial.print(".");

    //     if (state == WIFI_STATE_CONNECTED)
    //     {
    //         LOG_INFO("\n✓ WiFi连接成功！");
    //         break;
    //     }
    // }
}

/**
 * @brief 监测WiFi连接状态并更新配置
 * @param config 指向WifiConfig_Sta_t结构体的指针
 * @note 该函数应在loop中周期性调用
 */
void network_wifi_monitor(WifiConfig_Sta_t *config)
{
    if (config == NULL)
    {
        LOG_ERROR("配置指针为空");
        return;
    }

    // **如果STA模式未启用，直接返回，不进行任何监测**
    if (!config->sta_enable)
    {
        return;
    }

    // 检查当前WiFi状态
    wifi_status_t wifi_status = network_wifi_multi_run(0);

    if (wifi_status == WIFI_STATUS_CONNECTED)
    {
        // 如果之前是未连接状态，现在变为已连接，更新信息
        if (!config->sta_connected)
        {
            LOG_INFO("WiFi已连接");

            // 更新配置结构体
            config->sta_connected = true;

            // 获取并更新IP地址
            // IPAddress ip = WiFi.localIP();
            // sprintf(config->sta_current_ip, "%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);

            // 获取并更新信号强度
            // config->sta_rssi = WiFi.RSSI();

            // 获取并更新信道
            // config->wifi_channel = WiFi.channel();
        }
        else
        {
            // 已连接状态下，定期更新RSSI和信道（可选）
            static uint32_t last_rssi_update = 0;
            if ((uint32_t)(millis() - last_rssi_update) > 5000) // 每5秒更新一次
            {
                last_rssi_update = millis();
                // config->sta_rssi = WiFi.RSSI();
                // config->wifi_channel = WiFi.channel();
            }
        }
    }
    else
    {
        // 如果之前是已连接状态，现在变为未连接，更新信息
        if (config->sta_connected)
        {
            LOG_WARN("WiFi连接断开");

            // 更新配置结构体
            config->sta_connected = false;
            config->sta_current_ip[0] = '\0';
            config->sta_rssi = 0;
            config->wifi_channel = 0;
        }
    }
}

void network_wifi_start_connect(WifiConfig_Sta_t *config)
{
    if (config == NULL)
    {
        LOG_ERROR("配置指针为空");
        return;
    }

    // ==--==|连接WiFi|==--==

    // 如果STA模式未启用，直接返回
    if (!config->sta_enable)
    {
        LOG_INFO("STA模式未启用，不进行连接");
        return;
    }

    // 添加历史连接WiFi到连接列表
    network_wifi_connect_all(config);
    // 添加默认WiFi到连接列表
    network_wifi_connect_default(config);

    // ==--==|连接WiFi|==--==

    LOG_INFO("等待WiFi连接...");

    if (network_wifi_multi_run(10000) == WIFI_STATUS_CONNECTED) // 10秒超时
    {
        LOG_INFO("WiFi连接成功");
        // 立即调用监测函数更新WiFi信息
        network_wifi_monitor(config);
    }
    else
    {
        LOG_WARN("WiFi连接失败");
    }
}

void network_wifi_ap_start(WifiConfig_Sta_t *config)
{
    if (config == NULL)
    {
        LOG_ERROR("AP建立失败：配置指针为空");
        return;
    }

    // 检查AP模式是否启用
    if (!config->ap_enable)
    {
        LOG_INFO("AP模式未启用，跳过AP建立");
        return;
    }

    LOG_INFO("正在建立AP热点...");

    // 步骤1：配置AP网络参数（IP、网关、子网掩码）
    LOG_INFO("配置AP网络参数 - IP: %s, 网关: %s, 子网掩码: %s",
             config->ap_ip.toString().c_str(),
             config->ap_gateway.toString().c_str(),
             config->ap_subnet.toString().c_str());

    wifi_ap_config(config->ap_ip, config->ap_gateway, config->ap_subnet);

    // 短暂延时，确保配置生效
    vTaskDelay(pdMS_TO_TICKS(100));

    // 步骤2：启动AP热点
    LOG_INFO("启动AP热点 - SSID: %s", config->ap_ssid);

    // 检查密码是否为空（开放网络）
    if (strlen(config->ap_password) == 0)
    {
        LOG_INFO("AP为开放网络，无密码");
        wifi_ap_start(config->ap_ssid, "");
    }
    else
    {
        // 密码不为空，检查密码长度
        if (strlen(config->ap_password) < 8)
        {
            LOG_WARN("AP密码长度小于8位，安全性较低");
        }
        wifi_ap_start(config->ap_ssid, config->ap_password);
    }

    vTaskDelay(pdMS_TO_TICKS(2000)); // 延时2000
}

void network_wifi_config_init(void)
{
}

uint32_t time_1 = 0;
void network_wifi_config_loop(void)
{
    // 周期性监测WiFi状态并更新配置
    // (uint32_t)用于避免millis()溢出导致的错误比较
    if ((uint32_t)(millis() - time_1) > 5000)
    {
        time_1 = millis();
        // LOG_INFO("WiFi状态监测...");
        network_wifi_monitor(&sf_wifi_config);
    }
}
