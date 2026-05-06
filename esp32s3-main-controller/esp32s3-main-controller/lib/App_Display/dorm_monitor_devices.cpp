#include "display.h"            // 显示模块聚合头文件
#include "network_api.h"
#include "SF_HeartLink.h"

// 更新连接AP的客户端设备列表的时间间隔（毫秒）
#define AP_CLIENT_LIST_UPDATE_INTERVAL_MS 10000

uint16_t current_selected_device_index = 0; // 当前选中的设备索引

/**
 * @brief 根据设备类型字符串返回显示名称
 */
String get_device_display_name(SF_HeartLink_DeviceType_t deviceType)
{
    switch (deviceType)
    {
    case DEVICE_TYPE_HOST_BOX:
        return "主机";
    case DEVICE_TYPE_SERIAL_PORT:
        return "无线串口模块";
    case DEVICE_TYPE_LIGHT_BOX:
        return "单路灯光控制模块";
    case DEVICE_TYPE_QUAD_POWER_BOX:
        return "四路开关模块";
    case DEVICE_TYPE_OUTDOOR_SENSOR:
        return "户外传感器模块";
    case DEVICE_TYPE_QUAD_POWER_BOX_HOST:
        return "四路开关主机";
    default:
        return "未知设备 连接后自动确认";
    }
}

// 列表按钮点击事件回调
void lv_event_cb_device_list_btn(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *btn = lv_event_get_target(e); // 获取触发的按钮指针

    if (event_code == LV_EVENT_CLICKED)
    {
        // 获取用户数据（设备索引）
        uint8_t index = (uint8_t)(uintptr_t)lv_obj_get_user_data(btn);
        current_selected_device_index = index; // 记录当前选中
        // 将MAC转为字符串
        char macStr[18];
        sprintf(macStr, "%02X:%02X:%02X:%02X:%02X:%02X",
                deviceConfigs[index].macAddress[0], deviceConfigs[index].macAddress[1],
                deviceConfigs[index].macAddress[2], deviceConfigs[index].macAddress[3],
                deviceConfigs[index].macAddress[4], deviceConfigs[index].macAddress[5]);

        // 获取设备类型
        SF_HeartLink_DeviceType_t deviceType = DEVICE_TYPE_UNKNOWN;
        heartLink.getDeviceType(&deviceType, macStr);

        Serial.printf("[设备列表] 点击设备索引: %d, 类型: %d, MAC: %s, 快捷键: %d\r\n",
                      index, deviceType, macStr, deviceConfigs[index].shortcutKey);

        // 显示设备详情面板
        lv_obj_clear_flag(objects.ui_panel_dorm_overview_1, LV_OBJ_FLAG_HIDDEN);
    }
}

/**
 * @brief 更新已注册设备列表，并刷新 UI 中的设备列表
 */
void update_ap_client_list(void)
{
    // 检查AP模式是否启用
    if (!wifi_config_get_ap_enable())
    {
        return;
    }

    // 清空显示设备的列表组件
    lv_obj_clean(objects.ui_list_dorm_overview_1);

    int active_count = 0;

    // 遍历设备配置数组
    for (int i = 0; i < MAX_DEVICE_CONFIG; i++)
    {
        uint8_t zeroMac[6] = {0};
        if (memcmp(deviceConfigs[i].macAddress, zeroMac, 6) == 0)
        {
            continue; // 跳过空槽位
        }

        // 将MAC转为字符串
        char macStr[18];
        sprintf(macStr, "%02X:%02X:%02X:%02X:%02X:%02X",
                deviceConfigs[i].macAddress[0], deviceConfigs[i].macAddress[1],
                deviceConfigs[i].macAddress[2], deviceConfigs[i].macAddress[3],
                deviceConfigs[i].macAddress[4], deviceConfigs[i].macAddress[5]);

        // 从心跳库获取设备类型
        SF_HeartLink_DeviceType_t deviceType = DEVICE_TYPE_UNKNOWN;
        heartLink.getDeviceType(&deviceType, macStr);

        // 获取显示名称
        String displayName = get_device_display_name(deviceType);

        // 构建显示文本：设备名称 + 快捷键编号
        String btn_text = displayName;
        if (deviceConfigs[i].shortcutKey > 0)
        {
            btn_text += "\n快捷键 " + String(deviceConfigs[i].shortcutKey);
        }
        else
        {
            btn_text += "\n无快捷键";
        }

        // 添加按钮
        lv_obj_t *btn = lv_list_add_btn(objects.ui_list_dorm_overview_1, NULL, btn_text.c_str());
        lv_obj_set_user_data(btn, (void *)(uintptr_t)i);

        lv_obj_set_flex_align(btn, LV_FLEX_ALIGN_START,
                              LV_FLEX_ALIGN_CENTER,
                              LV_FLEX_ALIGN_CENTER);

        lv_obj_t *label = lv_obj_get_child(btn, 1);
        if (label)
        {
            lv_obj_set_style_text_font(label, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }

        // 注册按钮点击事件
        lv_obj_add_event_cb(btn, lv_event_cb_device_list_btn, LV_EVENT_CLICKED, NULL);

        active_count++;
    }

    if (active_count == 0)
    {
        lv_obj_t *placeholder = lv_list_add_text(objects.ui_list_dorm_overview_1, "暂无设备");
        if (placeholder)
        {
            lv_obj_set_style_text_font(placeholder, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
}

// 删除设备按钮事件回调
void lv_event_cb_delete_device_btn(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED)
    {
        delete_device(current_selected_device_index);
        update_ap_client_list(); // 刷新列表

        lv_obj_add_flag(objects.ui_panel_dorm_overview_1, LV_OBJ_FLAG_HIDDEN); // 主动隐藏设备详情
    }
}

/**
 * @brief 屏幕加载完成事件回调
 * @note 切换到该页面时自动刷新设备列表
 * @param e LVGL事件指针
 */
void lv_event_cb_screen_loaded(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_SCREEN_LOADED)
    {
        update_ap_client_list(); // 刷新设备列表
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

    // 注册屏幕加载事件回调
    lv_obj_add_event_cb(objects.dorm_monitor_devices, lv_event_cb_screen_loaded, LV_EVENT_SCREEN_LOADED, NULL);

    // 注册删除设备按钮事件回调
    lv_obj_add_event_cb(objects.ui_btn_dorm_overview_10, lv_event_cb_delete_device_btn, LV_EVENT_CLICKED, NULL);

    // 主动隐藏设备详情
    lv_obj_add_flag(objects.ui_panel_dorm_overview_1, LV_OBJ_FLAG_HIDDEN);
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