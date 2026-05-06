#include "display.h"            // 显示模块聚合头文件
#include "network_api.h"
#include <WiFi.h>
#include <esp_wifi.h>

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

// 日志标签
#define LOG_TAG "DeviceList"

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
 * @brief 设备发现开关事件回调
 * @param e LVGL事件指针
 */
void lv_event_cb_ui_switch_devices_add(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        device_discovery_enabled = lv_obj_has_state(target, LV_STATE_CHECKED) ? true : false;
        // LOG_INFO("设备发现模式: %s", device_discovery_enabled ? "开启" : "关闭");
    }
}

// 检查MAC是否已注册
bool is_mac_registered(const String &mac)
{
    SF_HeartLink_Error status = heartLink.isMACActive(mac.c_str());
    return (status == SF_HEARTLINK_ERROR_DEVICE_ACTIVE ||
            status == SF_HEARTLINK_ERROR_DEVICE_INACTIVE);
}

/**
 * @brief 清空列表并填充未注册的新设备
 */
static void refresh_device_list(void)
{
    lv_obj_t *list = objects.ui_list_dorm_overview_2;
    if (list == NULL)
        return;

    // 清空列表中的所有按钮
    lv_obj_clean(list);

    // 检查WiFi模式
    wifi_mode_t mode = WiFi.getMode();
    if (mode != WIFI_MODE_AP && mode != WIFI_MODE_APSTA)
    {
        lv_obj_t *placeholder = lv_list_add_text(list, "AP模式未启用");
        if (placeholder)
        {
            lv_obj_set_style_text_font(placeholder, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        return;
    }

    // 获取AP连接的设备列表
    wifi_sta_list_t station_list;
    esp_err_t err = esp_wifi_ap_get_sta_list(&station_list);

    if (err != ESP_OK || station_list.num == 0)
    {
        lv_obj_t *placeholder = lv_list_add_text(list, "暂无连接设备");
        if (placeholder)
        {
            lv_obj_set_style_text_font(placeholder, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        return;
    }

    int new_device_count = 0;

    // 遍历连接的设备，找出未注册的
    for (int i = 0; i < station_list.num; i++)
    {
        // 格式化MAC地址
        char mac_str[18];
        sprintf(mac_str, "%02X:%02X:%02X:%02X:%02X:%02X",
                station_list.sta[i].mac[0], station_list.sta[i].mac[1],
                station_list.sta[i].mac[2], station_list.sta[i].mac[3],
                station_list.sta[i].mac[4], station_list.sta[i].mac[5]);
        String mac = String(mac_str);

        // 检查是否已注册
        if (!is_mac_registered(mac))
        {
            new_device_count++;

            // 构建显示文本
            String btn_text = "新设备\n" + mac;

            // 添加按钮到列表
            lv_obj_t *btn = lv_list_add_btn(list, &img_ctrl_back, btn_text.c_str());

            // 设置label字体
            lv_obj_t *label = lv_obj_get_child(btn, 1);
            if (label)
            {
                lv_obj_set_style_text_font(label, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            }
        }
    }

    if (new_device_count == 0)
    {
        lv_obj_t *placeholder = lv_list_add_text(list, "无新设备");
        if (placeholder)
        {
            lv_obj_set_style_text_font(placeholder, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
}

// 屏幕卸载事件回调
void lv_event_cb_screen_unload(lv_event_t *e)
{
    // 关闭设备发现模式
    device_discovery_enabled = false;

    // 同步开关UI状态
    lv_obj_clear_state(objects.ui_switch_dorm_overview_2, LV_STATE_CHECKED);

    // LOG_INFO("离开页面，设备发现模式已自动关闭");
}

void dorm_monitor_devices_add_init()
{
    // 注册开关事件回调
    lv_obj_add_event_cb(objects.ui_switch_dorm_overview_2, lv_event_cb_ui_switch_devices_add, LV_EVENT_ALL, NULL);

    // 获取当前屏幕并注册卸载事件
    lv_obj_add_event_cb(objects.dorm_monitor_devices_add, lv_event_cb_screen_unload, LV_EVENT_SCREEN_UNLOADED, NULL);

    // LOG_INFO("设备发现组件初始化完成");
}

#define LIST_UPDATE_INTERVAL 3000
void dorm_monitor_devices_add_loop()
{
    static uint32_t list_update_timer = 0;

    if ((uint32_t)(millis() - list_update_timer) >= LIST_UPDATE_INTERVAL)
    {
        list_update_timer = millis();
        refresh_device_list();
        // LOG_DEBUG("设备列表已刷新");
    }
}