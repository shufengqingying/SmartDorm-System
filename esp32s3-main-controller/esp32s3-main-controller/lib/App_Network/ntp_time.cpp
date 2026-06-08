#include "network.h"     // 网络模块聚合头文件
#include "network_api.h" // 网络模块内部 API 头文件

#include "display_api.h" // 更新主页面时间显示
#include <time.h>

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 0  // 信息日志开关

// 日志标签
#define LOG_TAG "NTP"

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

// 创建并明确初始化所有成员为0
NTPTime ntptime = {
    .month = 0,
    .day = 0,
    .hour = 0,
    .minute = 0,
    .weekday = 0};

// NTP同步状态
static bool ntp_synced = false;
static uint32_t last_sync_time = 0;
static const uint32_t NTP_SYNC_INTERVAL_MS = 3600000; // 每小时同步一次

// 时区配置：中国标准时间 (UTC+8)
#define TIMEZONE "CST-8"

/**
 * @brief 更新 NTPTime 结构体中的时间字段
 */
static void update_ntp_time_struct(void)
{
    time_t now = time(nullptr);
    if (now < 1000000000) // 时间戳小于2001年，未同步
    {
        return;
    }

    struct tm *timeinfo = localtime(&now);

    ntptime.month = timeinfo->tm_mon + 1; // tm_mon 范围 0-11
    ntptime.day = timeinfo->tm_mday;
    ntptime.hour = timeinfo->tm_hour;
    ntptime.minute = timeinfo->tm_min;
    ntptime.weekday = timeinfo->tm_wday; // 0=星期日, 1=星期一...

    // ========== 新增：更新LVGL时间显示 ==========
    display_update_time(ntptime.hour, ntptime.minute,
                        ntptime.month, ntptime.day,
                        ntptime.weekday);
}

/**
 * @brief NTP时间服务初始化
 * @note 需要 WiFi 已连接后才能调用
 */
void ntp_init(void)
{
    if (WiFi.status() != WL_CONNECTED)
    {
        LOG_WARN("[NTP] WiFi未连接，无法初始化NTP");
        return;
    }

    // 配置时区和NTP服务器
    configTzTime(TIMEZONE, "ntp.aliyun.com", "pool.ntp.org", "time.windows.com");

    LOG_INFO("[NTP] 时间服务初始化完成，等待同步...");
    ntp_synced = false;
}

/**
 * @brief NTP时间服务循环（非阻塞）
 * @note 需要在 network_loop 中周期性调用
 */
void ntp_loop(void)
{
    // 检查WiFi连接状态
    if (WiFi.status() != WL_CONNECTED)
    {
        return;
    }

    // 检查NTP是否已同步
    if (!ntp_synced)
    {
        time_t now = time(nullptr);
        if (now >= 1000000000) // 时间戳大于2001年，说明已同步
        {
            ntp_synced = true;
            update_ntp_time_struct();
            LOG_INFO("[NTP] 时间同步成功: %04d-%02d-%02d %02d:%02d (星期%d)",
                     ntp_get_year(), ntptime.month, ntptime.day,
                     ntptime.hour, ntptime.minute, ntptime.weekday);
        }
        return;
    }

    // 定时更新本地时间（不频繁调用time()）
    static uint32_t last_update = 0;
    uint32_t current_ms = millis();

    if (current_ms - last_update >= 60000) // 每分钟更新一次
    {
        last_update = current_ms;
        update_ntp_time_struct();
    }

    // 每小时重新同步一次（防止时间漂移）
    if (current_ms - last_sync_time >= NTP_SYNC_INTERVAL_MS)
    {
        last_sync_time = current_ms;
        time_t now = time(nullptr);
        if (now >= 1000000000)
        {
            update_ntp_time_struct();
            LOG_DEBUG("[NTP] 时间同步刷新: %02d:%02d", ntptime.hour, ntptime.minute);
        }
        else
        {
            // 如果时间丢失，重新初始化
            ntp_synced = false;
            ntp_init();
        }
    }
}

/**
 * @brief 获取当前格式化时间字符串
 * @param buffer 输出缓冲区
 * @param size 缓冲区大小
 * @return 是否成功
 */
bool ntp_get_time_string(char *buffer, size_t size)
{
    if (!ntp_synced || size < 20)
    {
        return false;
    }

    snprintf(buffer, size, "%02d:%02d", ntptime.hour, ntptime.minute);
    return true;
}

/**
 * @brief 获取当前格式化日期字符串
 * @param buffer 输出缓冲区
 * @param size 缓冲区大小
 * @return 是否成功
 */
bool ntp_get_date_string(char *buffer, size_t size)
{
    if (!ntp_synced || size < 12)
    {
        return false;
    }

    snprintf(buffer, size, "%02d-%02d", ntptime.month, ntptime.day);
    return true;
}

/**
 * @brief 获取当前年份
 */
int ntp_get_year(void)
{
    time_t now = time(nullptr);
    if (now < 1000000000)
        return 0;
    return localtime(&now)->tm_year + 1900;
}