#include "display.h"            // 显示模块聚合头文件

uint8_t state_touch_chakeable; // 选择是否开启多点触摸

struct __btn_state__
{
    uint8_t state_up;
    uint8_t state_down;
    uint8_t state_left;
    uint8_t state_right;
};
__btn_state__ _btn_state_;

// 向从机串口助手发送消息
void udp_sent_uart_cj(String msg)
{
    // 向已经连接的串口设备发送
    // for (uint8_t i = 0; i < HeartLinkNumber; i++)
    // { // 如果处于活跃状态
    //     if (heartLink.getActive(i))
    //     { // 发送请求
    //         if (heartLink.getType(i) == "serial_port_device")
    //         {
    //             sf_udp.sent(localPort, msg.c_str(), heartLink.getIP(i).toString());
    //         }
    //     } // end act
    // } // end for
}
void lv_event_cb_wk_up(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        _btn_state_.state_up = 1;
        Serial.println("已经按下");
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        _btn_state_.state_up = 0;
    }
}
void lv_event_cb_wk_down(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        _btn_state_.state_down = 1;
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        _btn_state_.state_down = 0;
    }
}
void lv_event_cb_wk_left(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        _btn_state_.state_left = 1;
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        _btn_state_.state_left = 0;
    }
}
void lv_event_cb_wk_right(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        _btn_state_.state_right = 1;
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        _btn_state_.state_right = 0;
    }
}
// LED ON 开启流水灯
void lv_event_cb_wk_function_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_CLICKED)
    {
        String data = "aa93456719zz";
        udp_sent_uart_cj(data);
        Serial.println(data);
    }
}
// 关闭流水灯
void lv_event_cb_wk_function_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_CLICKED)
    {
        String data = "aa93456709zz";
        udp_sent_uart_cj(data);
        Serial.println(data);
    }
}
// 歌曲1
void lv_event_cb_wk_function_3(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED)
    {
        String data = "aa93456791zz";
        udp_sent_uart_cj(data);
        Serial.println(data);
    }
}
// 歌曲2
void lv_event_cb_wk_function_4(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED)
    {
        String data = "aa93456792zz";
        udp_sent_uart_cj(data);
        Serial.println(data);
    }
}
// 歌曲3
void lv_event_cb_wk_function_5(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED)
    {
        String data = "aa93456793zz";
        udp_sent_uart_cj(data);
        Serial.println(data);
    }
}
// 是否启用多点触摸
void lv_event_cb_touch_chakeable(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        /* LVGL 8.x 的正确状态检查方式 */
        state_touch_chakeable = lv_obj_get_state(target) & LV_STATE_CHECKED;
        isOpen_Touch = !state_touch_chakeable;
        // Serial.printf("复选框状态为%d\n",state_touch_chakeable);
    }
}

// 初始化
void control_panel_init()
{
    // 是否启用多点触摸
    lv_obj_add_event_cb(objects.ui_change_touch, lv_event_cb_touch_chakeable, LV_EVENT_ALL, NULL);
    // 上下左右按钮
    lv_obj_add_event_cb(objects.ui_ys_up, lv_event_cb_wk_up, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_ys_down, lv_event_cb_wk_down, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_ys_left, lv_event_cb_wk_left, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_ys_right, lv_event_cb_wk_right, LV_EVENT_ALL, NULL);
    // 功能12345
    lv_obj_add_event_cb(objects.ui_ys_function_1, lv_event_cb_wk_function_1, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_ys_function_2, lv_event_cb_wk_function_2, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_ys_function_3, lv_event_cb_wk_function_3, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_ys_function_4, lv_event_cb_wk_function_4, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_ys_function_5, lv_event_cb_wk_function_5, LV_EVENT_ALL, NULL);
}

// 循环
void control_panel_loop()
{
    // if (_btn_state_.state_up)
    // {
    //     static uint32_t time_1000;
    //     if ((uint32_t)(millis() - time_1000) >= 1000)
    //     {
    //         time_1000 = millis();
    //         String data = (String)lv_textarea_get_text(objects.ui_test_tarea_1);
    //         udp_sent_uart_cj(data);
    //         Serial.println(data);
    //     }
    // }

    // if (_btn_state_.state_down)
    // {
    //     static uint32_t time_1000;
    //     if ((uint32_t)(millis() - time_1000) >= 1000)
    //     {
    //         time_1000 = millis();
    //         String data = (String)lv_textarea_get_text(objects.ui_test_tarea_2);
    //         udp_sent_uart_cj(data);
    //         Serial.println(data);
    //     }
    // }

    // if (_btn_state_.state_left)
    // {
    //     static uint32_t time_1000;
    //     if ((uint32_t)(millis() - time_1000) >= 1000)
    //     {
    //         time_1000 = millis();
    //         String data = (String)lv_textarea_get_text(objects.ui_test_tarea_3);
    //         udp_sent_uart_cj(data);
    //         Serial.println(data);
    //     }
    // }

    // if (_btn_state_.state_right)
    // {
    //     static uint32_t time_1000;
    //     if ((uint32_t)(millis() - time_1000) >= 1000)
    //     {
    //         time_1000 = millis();
    //         String data = (String)lv_textarea_get_text(objects.ui_test_tarea_4);
    //         udp_sent_uart_cj(data);
    //         Serial.println(data);
    //     }
    // }
}
