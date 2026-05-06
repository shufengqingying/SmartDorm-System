#include "display.h"            // 显示模块聚合头文件

//==========|日志定义|==========
#define ENABLE_LOG_INFO 1
#define ENABLE_LOG_WARN 1
#define ENABLE_LOG_ERROR 1
#define ENABLE_LOG_DEBUG 0

#define LOG_TAG "DeviceControl"

#if ENABLE_LOG_INFO
#define LOG_INFO(fmt, ...) ESP_LOGI(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(fmt, ...) \
    do                     \
    {                      \
    } while (0)
#endif

#if ENABLE_LOG_WARN
#define LOG_WARN(fmt, ...) ESP_LOGW(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(fmt, ...) \
    do                     \
    {                      \
    } while (0)
#endif

#if ENABLE_LOG_ERROR
#define LOG_ERROR(fmt, ...) ESP_LOGE(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_ERROR(fmt, ...) \
    do                      \
    {                       \
    } while (0)
#endif

#if ENABLE_LOG_DEBUG
#define LOG_DEBUG(fmt, ...) ESP_LOGD(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(fmt, ...) \
    do                      \
    {                       \
    } while (0)
#endif



static void device_mode_switch_handler(lv_obj_t *target, DeviceMouseMode_t mode, bool is_checked);

// 各开关的独立回调函数
void lv_event_cb_ui_switch_device_control_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        bool is_checked = lv_obj_has_state(target, LV_STATE_CHECKED);
        device_mode_switch_handler(target, Mouse, is_checked);
    }
}

void lv_event_cb_ui_switch_device_control_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        bool is_checked = lv_obj_has_state(target, LV_STATE_CHECKED);
        device_mode_switch_handler(target, KeyboardMouse, is_checked);
    }
}

void lv_event_cb_ui_switch_device_control_3(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        bool is_checked = lv_obj_has_state(target, LV_STATE_CHECKED);
        device_mode_switch_handler(target, Keyboard, is_checked);
    }
}

void lv_event_cb_ui_switch_device_control_4(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        bool is_checked = lv_obj_has_state(target, LV_STATE_CHECKED);
        device_mode_switch_handler(target, TouchPad, is_checked);
    }
}

void lv_event_cb_ui_switch_device_control_5(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        bool is_checked = lv_obj_has_state(target, LV_STATE_CHECKED);
        device_mode_switch_handler(target, AbsoluteMouse, is_checked);
    }
}

// 统一的互斥处理函数
static void device_mode_switch_handler(lv_obj_t *target, DeviceMouseMode_t mode, bool is_checked)
{
    if (is_checked)
    {
        // 用户打开了当前开关，需要关闭其他所有开关
        // 先移除所有开关的事件回调，避免递归触发
        lv_obj_remove_event_cb(objects.ui_switch_device_control_1, lv_event_cb_ui_switch_device_control_1);
        lv_obj_remove_event_cb(objects.ui_switch_device_control_2, lv_event_cb_ui_switch_device_control_2);
        lv_obj_remove_event_cb(objects.ui_switch_device_control_3, lv_event_cb_ui_switch_device_control_3);
        lv_obj_remove_event_cb(objects.ui_switch_device_control_4, lv_event_cb_ui_switch_device_control_4);
        lv_obj_remove_event_cb(objects.ui_switch_device_control_5, lv_event_cb_ui_switch_device_control_5);

        // 关闭其他所有开关（保留当前开关的状态）
        if (target != objects.ui_switch_device_control_1)
            lv_obj_clear_state(objects.ui_switch_device_control_1, LV_STATE_CHECKED);
        if (target != objects.ui_switch_device_control_2)
            lv_obj_clear_state(objects.ui_switch_device_control_2, LV_STATE_CHECKED);
        if (target != objects.ui_switch_device_control_3)
            lv_obj_clear_state(objects.ui_switch_device_control_3, LV_STATE_CHECKED);
        if (target != objects.ui_switch_device_control_4)
            lv_obj_clear_state(objects.ui_switch_device_control_4, LV_STATE_CHECKED);
        if (target != objects.ui_switch_device_control_5)
            lv_obj_clear_state(objects.ui_switch_device_control_5, LV_STATE_CHECKED);

        // 重新注册事件回调
        lv_obj_add_event_cb(objects.ui_switch_device_control_1, lv_event_cb_ui_switch_device_control_1, LV_EVENT_ALL, NULL);
        lv_obj_add_event_cb(objects.ui_switch_device_control_2, lv_event_cb_ui_switch_device_control_2, LV_EVENT_ALL, NULL);
        lv_obj_add_event_cb(objects.ui_switch_device_control_3, lv_event_cb_ui_switch_device_control_3, LV_EVENT_ALL, NULL);
        lv_obj_add_event_cb(objects.ui_switch_device_control_4, lv_event_cb_ui_switch_device_control_4, LV_EVENT_ALL, NULL);
        lv_obj_add_event_cb(objects.ui_switch_device_control_5, lv_event_cb_ui_switch_device_control_5, LV_EVENT_ALL, NULL);

        // 保存当前设备模式
        sf_table.write(STORAGE_BLE_HID_DEVICE_MODE, (int)mode);

        LOG_INFO("设备模式已切换为: %d", mode);
    }
    else
    {
        // 用户关闭了当前开关，保存为 Disabled 状态
        sf_table.write(STORAGE_BLE_HID_DEVICE_MODE, (int)Disabled);

        LOG_INFO("设备模式已关闭");
    }

    // 发送立即保存事件
    if (system_events != NULL)
    {
        xEventGroupSetBits(system_events, EVENT_SAVE_IMMEDIATE);
    }
}

void device_control_init()
{
    // 回复按钮的选中状态
    int current_device_mode = sf_table.readInt(STORAGE_BLE_HID_DEVICE_MODE); // 读取当前设备模式设置，确保在事件回调中可以正确处理
    if (current_device_mode < 0 || current_device_mode >= DEVICE_MODE_MAX)
    {
        current_device_mode = Disabled;                                   // 如果读取的值无效，默认不开启
        sf_table.write(STORAGE_BLE_HID_DEVICE_MODE, current_device_mode); // 修正存储中的值
    }

    // 根据当前设备模式设置对应开关的选中状态
    switch (current_device_mode)
    {
    case Mouse:
        lv_obj_add_state(objects.ui_switch_device_control_1, LV_STATE_CHECKED);
        break;
    case KeyboardMouse:
        lv_obj_add_state(objects.ui_switch_device_control_2, LV_STATE_CHECKED);
        break;
    case Keyboard:
        lv_obj_add_state(objects.ui_switch_device_control_3, LV_STATE_CHECKED);
        break;
    case TouchPad:
        lv_obj_add_state(objects.ui_switch_device_control_4, LV_STATE_CHECKED);
        break;
    case AbsoluteMouse:
        lv_obj_add_state(objects.ui_switch_device_control_5, LV_STATE_CHECKED);
        break;
    case Disabled:
    default:
        // 未启用时，所有开关都已在初始化时默认不选中
        break;
    }

    // 注册事件回调
    lv_obj_add_event_cb(objects.ui_switch_device_control_1,
                        lv_event_cb_ui_switch_device_control_1,
                        LV_EVENT_ALL, NULL);

    lv_obj_add_event_cb(objects.ui_switch_device_control_2,
                        lv_event_cb_ui_switch_device_control_2,
                        LV_EVENT_ALL, NULL);

    lv_obj_add_event_cb(objects.ui_switch_device_control_3,
                        lv_event_cb_ui_switch_device_control_3,
                        LV_EVENT_ALL, NULL);

    lv_obj_add_event_cb(objects.ui_switch_device_control_4,
                        lv_event_cb_ui_switch_device_control_4,
                        LV_EVENT_ALL, NULL);

    lv_obj_add_event_cb(objects.ui_switch_device_control_5,
                        lv_event_cb_ui_switch_device_control_5,
                        LV_EVENT_ALL, NULL);
}

void device_control_loop()
{
}