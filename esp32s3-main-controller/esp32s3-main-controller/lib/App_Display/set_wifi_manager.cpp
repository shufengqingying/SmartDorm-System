#include "display.h"            // 显示模块聚合头文件

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

// 日志标签
#define LOG_TAG "ModuleWiFiManager"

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

/**
 * @brief WiFi STA模式开关事件回调
 * @param e LVGL事件指针
 */
void lv_event_cb_ui_switch_wifi_manager_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        uint8_t sta_enable = lv_obj_has_state(target, LV_STATE_CHECKED) ? 1 : 0;
        set_sta_enable(sta_enable);
        sf_table.write(STORAGE_WIFI_STA_ENABLE, sta_enable);

        if (system_events != NULL)
        {
            xEventGroupSetBits(system_events, EVENT_SAVE_IMMEDIATE);
        }
    }
}

/**
 * @brief WiFi AP模式开关事件回调
 * @param e LVGL事件指针
 */
void lv_event_cb_ui_switch_wifi_manager_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        uint8_t ap_enable = lv_obj_has_state(target, LV_STATE_CHECKED) ? 1 : 0;
        set_ap_enable(ap_enable);
        sf_table.write(STORAGE_WIFI_AP_ENABLE, ap_enable);

        if (system_events != NULL)
        {
            xEventGroupSetBits(system_events, EVENT_SAVE_IMMEDIATE);
        }
    }
}

void setting_wifi_manager_setup()
{
    // 读取STA模式启用状态
    int sta_enable = sf_table.readInt(STORAGE_WIFI_STA_ENABLE);
    if (sta_enable < 0 || sta_enable > 1)
    {
        sta_enable = 0;
        sf_table.write(STORAGE_WIFI_STA_ENABLE, sta_enable);
    }

    // 恢复STA开关状态
    if (sta_enable)
    {
        lv_obj_add_state(objects.ui_switch_wifi_manager_1, LV_STATE_CHECKED);
    }
    else
    {
        lv_obj_clear_state(objects.ui_switch_wifi_manager_1, LV_STATE_CHECKED);
    }

    // 读取AP模式启用状态
    int ap_enable = sf_table.readInt(STORAGE_WIFI_AP_ENABLE);
    if (ap_enable < 0 || ap_enable > 1)
    {
        ap_enable = 0;
        sf_table.write(STORAGE_WIFI_AP_ENABLE, ap_enable);
    }

    // 恢复AP开关状态
    if (ap_enable)
    {
        lv_obj_add_state(objects.ui_switch_wifi_manager_2, LV_STATE_CHECKED);
    }
    else
    {
        lv_obj_clear_state(objects.ui_switch_wifi_manager_2, LV_STATE_CHECKED);
    }

    // 注册回调函数
    lv_obj_add_event_cb(objects.ui_switch_wifi_manager_1,
                        lv_event_cb_ui_switch_wifi_manager_1,
                        LV_EVENT_ALL, NULL);

    lv_obj_add_event_cb(objects.ui_switch_wifi_manager_2,
                        lv_event_cb_ui_switch_wifi_manager_2,
                        LV_EVENT_ALL, NULL);
}

void setting_wifi_manager_loop()
{
}