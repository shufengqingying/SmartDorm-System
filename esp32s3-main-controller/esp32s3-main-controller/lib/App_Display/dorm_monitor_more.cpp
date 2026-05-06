#include "display.h"            // 显示模块聚合头文件

void lv_event_cb_dorm_button_6(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    // 按下时触发一次
    if (event_code == LV_EVENT_PRESSED)
    {
        // 开启设备发现模式：释放信号量（置为 1）
        xSemaphoreGive(discoveryModeActiveSem);
    }
    // 放开时触发一次
    if (event_code == LV_EVENT_RELEASED)
    {
        // // 发送“开启设备发现模式”请求
        // xEventGroupSetBits(uiEventGroup, EVENT_UI_DISCOVER_DEVICES_REQUEST);
    }
}

void lv_event_cb_dorm_button_7(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    // 按下时触发一次
    if (event_code == LV_EVENT_PRESSED)
    {
        // 关闭设备发现模式：获取信号量（清为 0，非阻塞）
        xSemaphoreTake(discoveryModeActiveSem, 0); // timeout = 0，不阻塞
    }
    // 放开时触发一次
    if (event_code == LV_EVENT_RELEASED)
    {
        // // 发送“退出设备发现模式”请求
        // xEventGroupSetBits(uiEventGroup, EVENT_UI_EXIT_DISCOVER_MODE_REQUEST);
    }
}

void dorm_monitor_more_init()
{
    lv_obj_add_event_cb(objects.ui_btn_dorm_overview_6, lv_event_cb_dorm_button_6, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_btn_dorm_overview_7, lv_event_cb_dorm_button_7, LV_EVENT_ALL, NULL);
}

void dorm_monitor_more_loop()
{
}