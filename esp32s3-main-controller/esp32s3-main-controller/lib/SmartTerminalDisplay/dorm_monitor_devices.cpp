#include "LVGLBackendManager.h"

// 更新连接AP的客户端设备列表的时间间隔（毫秒）
#define AP_CLIENT_LIST_UPDATE_INTERVAL_MS 10000

/**
 * @brief 检查当前 Wi-Fi 模式是否启用了 AP 模式
 *
 * 该函数通过调用 WiFi.getMode() 获取当前 Wi-Fi 工作模式，
 * 若当前模式为 WIFI_MODE_AP 或 WIFI_MODE_APSTA，则返回 true（1），
 * 表示 AP 模式已启用；否则返回 false（0）。
 *
 * @return uint8_t
 *         - 1：AP 模式已启用（纯 AP 或 AP+STA）
 *         - 0：AP 模式未启用（关闭或仅 STA）
 */
uint8_t checkWiFiMode()
{
    /* 可能的返回值：
    WIFI_MODE_NULL  Wi-Fi 功能完全关闭
    WIFI_MODE_STA   仅 Station 模式
    WIFI_MODE_AP    仅 Soft-AP 模式
    WIFI_MODE_APSTA Station + AP
    WIFI_MODE_NAN   Neighbor Awareness Networking (NAN) 模式。用于设备间近距离发现与通信（类似蓝牙广播）
    WIFI_MODE_MAX   仅用于内部边界检查
    */
    wifi_mode_t mode = WiFi.getMode();
    switch (mode)
    {
    case WIFI_MODE_NULL:
        return 0;
        break;
    case WIFI_MODE_STA:
        return 0;
        break;
    case WIFI_MODE_AP:
        return 1;
        break;
    case WIFI_MODE_APSTA:
        return 1;
        break;
    }
    return 0; // 至少有一种返回值
}

/**
 * @brief 更新连接到本机 AP 的客户端设备列表，并刷新 UI 中的设备列表
 *
 * 该函数首先检查当前 Wi-Fi 模式是否启用了 AP 模式。
 * 若未启用（仅 STA 或关闭），则直接返回，不执行后续操作。
 * 后续将在此处添加：
 *   - 获取已连接的 STA 客户端列表
 *   - 清空并重建 LVGL 列表项
 */
void update_ap_client_list(void)
{
    // 检查是否处于AP模式
    if (checkWiFiMode() == 0)
    {
        return;
    }

    // 获取已连接的客户端列表
    wifi_sta_list_t sta_list;
    esp_err_t err = esp_wifi_ap_get_sta_list(&sta_list);

    // 清空显示设备的列表组件
    lv_obj_clean(objects.ui_list_dorm_overview_1);

    if (err != ESP_OK || sta_list.num == 0)
    {
        // 添加 暂无设备 提示文本
        lv_obj_t *placeholder = lv_list_add_text(objects.ui_list_dorm_overview_1, "暂无设备");

        // 设置提示文本的字体为默认的思源字体
        if (placeholder)
        {
            lv_obj_set_style_text_font(placeholder, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        return;
    }

    // 遍历所有连接的设备，创建列表项
    for (int i = 0; i < sta_list.num; i++)
    {
        char text[32];
        snprintf(text, sizeof(text), "设备 %d", i + 1); // 显示为“设备 1”、“设备 2”...

        // 添加带图标的按钮
        lv_obj_t *btn = lv_list_add_btn(objects.ui_list_dorm_overview_1, &img_ctrl_back, text);

        // 让按钮内部的图标和文字在垂直方向居中
        lv_obj_set_flex_align(btn, LV_FLEX_ALIGN_START, // 子元素靠左
                              LV_FLEX_ALIGN_CENTER,     // 垂直居中
                              LV_FLEX_ALIGN_CENTER);    // 多行时行对齐

        // 设置 label 字体
        lv_obj_t *label = lv_obj_get_child(btn, 1); // 因为有图标，label 是第1个子对象
        if (label)
        {
            lv_obj_set_style_text_font(label, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
}

// 刷新按钮事件回调
void lv_event_cb_dorm_button_3(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    // 按下时触发一次
    if (event_code == LV_EVENT_PRESSED)
    {
        // 更新连接AP的客户端设备列表
        update_ap_client_list();
    }
}

void dorm_monitor_devices_init()
{
    // 关闭设备列表的滚动条显示
    lv_obj_set_scrollbar_mode(objects.ui_list_dorm_overview_1, LV_SCROLLBAR_MODE_OFF);

    // 添加刷新按钮事件回调
    lv_obj_add_event_cb(objects.ui_btn_dorm_overview_3, lv_event_cb_dorm_button_3, LV_EVENT_ALL, NULL);
}

void dorm_monitor_devices_loop()
{
    // 每隔一段时间更新连接AP网络的从机设备列表
    static uint32_t device_list_update_timer;
    // (uint32_t)作用为防止millis()溢出
    if ((uint32_t)(millis() - device_list_update_timer) >= AP_CLIENT_LIST_UPDATE_INTERVAL_MS)
    {
        device_list_update_timer = millis();
        // 更新连接AP的客户端设备列表
        update_ap_client_list();
    }
}