#include "LVGLBackendManager.h"


// 383默认最快速度右转,+1向左
int16_t speed_mouse = 383; // 鼠标旋转速度

uint8_t state_spin; //
void screen_script_mouse_spin_init()
{
    lv_obj_add_event_cb(objects.ui_btn_mouse_spin_jian, lv_event_cb_screen_script_mouse_spin_btn_1, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_btn_mouse_spin_jia, lv_event_cb_screen_script_mouse_spin_btn_2, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_btn_mouse_spin_start, lv_event_cb_screen_script_mouse_spin_btn_3_on, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_btn_mouse_spin_end, lv_event_cb_screen_script_mouse_spin_btn_4_off, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_silder_mouse_spin_speed, lv_event_cb_screen_script_mouse_spin_slider_1, LV_EVENT_ALL, NULL);

    lv_label_set_text_fmt(objects.ui_labe_mouse_spin_speed, "旋转速度: %d", speed_mouse);
}
// 循环 1mstask
void screen_script_mouse_spin_loop()
{
    if (state_spin)
    {
        uint32_t time_5;
        if ((uint32_t)(millis() - time_5) >= 5)
        {
            time_5 = millis();
            // if (Keyboard.isConnected())
            // {
                // Mouse.move(speed_mouse, 0); // 鼠标旋转
            // }
        }
    }
}

// 减少
void lv_event_cb_screen_script_mouse_spin_btn_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        speed_mouse -= 1; // 减少速度
        lv_label_set_text_fmt(objects.ui_labe_mouse_spin_speed, "旋转速度: %d", speed_mouse);
    }
}
// 增加
void lv_event_cb_screen_script_mouse_spin_btn_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        speed_mouse += 1; // 增加速度
        lv_label_set_text_fmt(objects.ui_labe_mouse_spin_speed, "旋转速度: %d", speed_mouse);
    }
}
// 开始
void lv_event_cb_screen_script_mouse_spin_btn_3_on(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        state_spin = 1; // 开始旋转鼠标
        Serial.println("开始旋转鼠标");
    }
}
// 结束
void lv_event_cb_screen_script_mouse_spin_btn_4_off(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        state_spin = 0; // 结束旋转鼠标
        Serial.println("结束旋转鼠标");
    }
}

void lv_event_cb_screen_script_mouse_spin_slider_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        speed_mouse = lv_slider_get_value(objects.ui_silder_mouse_spin_speed);
        lv_label_set_text_fmt(objects.ui_labe_mouse_spin_speed, "旋转速度: %d", speed_mouse);
        Serial.println("当前鼠标旋转速度: " + String(speed_mouse));
    }
}