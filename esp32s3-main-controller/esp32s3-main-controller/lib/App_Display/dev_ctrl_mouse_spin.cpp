#include "display.h"            // 显示模块聚合头文件

#define MOUSE_MOVE_INTERVAL_MS 5 // 鼠标移动间隔时间（毫秒）

/**
 * @brief 鼠标控制状态结构体
 */
typedef struct
{
    int16_t rotate_speed;                          // 旋转速度（左右移动），范围：-127~127，默认0
    int16_t vertical_speed;                        // 垂直移动速度（上下移动），范围：-127~127，默认0
    int16_t scroll_wheel_speed;                    // 垂直滚轮滚动速度，范围：-127~127，默认0
    int16_t scroll_hwheel_speed;                   // 水平滚轮滚动速度，范围：-127~127，默认0
    uint8_t is_running;                            // 运行状态：0-停止，1-运行，默认0
    uint8_t long_press_enabled;                    // 长按按键功能：0-关闭，1-开启，默认0
    uint8_t enable_long_press;                     // 开启长按：0-无操作，1-开启长按，默认0
    uint8_t disable_long_press;                    // 关闭长按：0-无操作，1-关闭长按，默认0
    dev_ctrl_ble_mouse_button_t long_press_button; // 长按的按键类型，默认左键
} mouse_control_state_t;

// 鼠标控制状态实例，初始化为全0
mouse_control_state_t g_mouse_ctrl = {
    .long_press_button = BLE_MOUSE_BUTTON_LEFT // 默认长按左键
};

//==========|速度值范围限制|==========
#define MOUSE_SPEED_MIN -127
#define MOUSE_SPEED_MAX 127

/**
 * @brief 增加旋转速度（左右移动）
 */
void mouse_increase_rotate_speed(void)
{
    if (g_mouse_ctrl.rotate_speed < MOUSE_SPEED_MAX)
    {
        g_mouse_ctrl.rotate_speed += 1;
        // 更新滑条位置
        lv_slider_set_value(objects.ui_slider_device_spin_1, g_mouse_ctrl.rotate_speed, LV_ANIM_OFF);
    }
}
/**
 * @brief 减少旋转速度（左右移动）
 */
void mouse_decrease_rotate_speed(void)
{
    if (g_mouse_ctrl.rotate_speed > MOUSE_SPEED_MIN)
    {
        g_mouse_ctrl.rotate_speed -= 1;
        // 更新滑条位置
        lv_slider_set_value(objects.ui_slider_device_spin_1, g_mouse_ctrl.rotate_speed, LV_ANIM_OFF);
    }
}
/**
 * @brief 增加垂直移动速度（上下移动）
 */
void mouse_increase_vertical_speed(void)
{
    if (g_mouse_ctrl.vertical_speed < MOUSE_SPEED_MAX)
    {
        g_mouse_ctrl.vertical_speed += 1;
        // 更新滑条位置
        lv_slider_set_value(objects.ui_slider_device_spin_2, g_mouse_ctrl.vertical_speed, LV_ANIM_OFF);
    }
}
/**
 * @brief 减少垂直移动速度（上下移动）
 */
void mouse_decrease_vertical_speed(void)
{
    if (g_mouse_ctrl.vertical_speed > MOUSE_SPEED_MIN)
    {
        g_mouse_ctrl.vertical_speed -= 1;
        // 更新滑条位置
        lv_slider_set_value(objects.ui_slider_device_spin_2, g_mouse_ctrl.vertical_speed, LV_ANIM_OFF);
    }
}
/**
 * @brief 增加水平滚轮速度
 */
void mouse_increase_hwheel_speed(void)
{
    if (g_mouse_ctrl.scroll_hwheel_speed < MOUSE_SPEED_MAX)
    {
        g_mouse_ctrl.scroll_hwheel_speed += 1;
        // 更新滑条位置
        lv_slider_set_value(objects.ui_slider_device_spin_3, g_mouse_ctrl.scroll_hwheel_speed, LV_ANIM_OFF);
    }
}
/**
 * @brief 减少水平滚轮速度
 */
void mouse_decrease_hwheel_speed(void)
{
    if (g_mouse_ctrl.scroll_hwheel_speed > MOUSE_SPEED_MIN)
    {
        g_mouse_ctrl.scroll_hwheel_speed -= 1;
        // 更新滑条位置
        lv_slider_set_value(objects.ui_slider_device_spin_3, g_mouse_ctrl.scroll_hwheel_speed, LV_ANIM_OFF);
    }
}
/**
 * @brief 增加垂直滚轮速度
 */
void mouse_increase_wheel_speed(void)
{
    if (g_mouse_ctrl.scroll_wheel_speed < MOUSE_SPEED_MAX)
    {
        g_mouse_ctrl.scroll_wheel_speed += 1;
        // 更新滑条位置
        lv_slider_set_value(objects.ui_slider_device_spin_4, g_mouse_ctrl.scroll_wheel_speed, LV_ANIM_OFF);
    }
}
/**
 * @brief 减少垂直滚轮速度
 */
void mouse_decrease_wheel_speed(void)
{
    if (g_mouse_ctrl.scroll_wheel_speed > MOUSE_SPEED_MIN)
    {
        g_mouse_ctrl.scroll_wheel_speed -= 1;
        // 更新滑条位置
        lv_slider_set_value(objects.ui_slider_device_spin_4, g_mouse_ctrl.scroll_wheel_speed, LV_ANIM_OFF);
    }
}
/**
 * @brief 一键重置所有数值为0
 */
void mouse_reset_all_speeds(void)
{
    g_mouse_ctrl.rotate_speed = 0;
    g_mouse_ctrl.vertical_speed = 0;
    g_mouse_ctrl.scroll_wheel_speed = 0;
    g_mouse_ctrl.scroll_hwheel_speed = 0;

    // 更新所有标签显示
    lv_label_set_text_fmt(objects.ui_labe_device_spin_1, "左右旋转速度: %d", g_mouse_ctrl.rotate_speed);
    lv_label_set_text_fmt(objects.ui_labe_device_spin_2, "上下旋转速度: %d", g_mouse_ctrl.vertical_speed);
    lv_label_set_text_fmt(objects.ui_labe_device_spin_3, "水平滚动速度: %d", g_mouse_ctrl.scroll_hwheel_speed);
    lv_label_set_text_fmt(objects.ui_labe_device_spin_4, "上下滚动速度: %d", g_mouse_ctrl.scroll_wheel_speed);

    // 更新所有滑条位置
    lv_slider_set_value(objects.ui_slider_device_spin_1, 0, LV_ANIM_OFF);
    lv_slider_set_value(objects.ui_slider_device_spin_2, 0, LV_ANIM_OFF);
    lv_slider_set_value(objects.ui_slider_device_spin_3, 0, LV_ANIM_OFF);
    lv_slider_set_value(objects.ui_slider_device_spin_4, 0, LV_ANIM_OFF);

    Serial.println("所有鼠标速度参数已重置为0");
}
/**
 * @brief 一键重置按钮事件
 * @param e LVGL事件指针
 */
void lv_event_cb_ui_btn_device_spin_11(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        mouse_reset_all_speeds();
    }
}

// 开始
void lv_event_cb_ui_btn_device_spin_3(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        g_mouse_ctrl.is_running = 1; // 开始旋转鼠标
        Serial.println("开始旋转鼠标");
    }
}
// 结束
void lv_event_cb_ui_btn_device_spin_4(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        g_mouse_ctrl.is_running = 0; // 结束旋转鼠标
        Serial.println("结束旋转鼠标");
    }
}
/**
 * @brief 长按功能复选框事件回调
 * @param e LVGL事件指针
 */
void lv_event_cb_ui_checkbox_device_spin_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        // 获取复选框状态并更新到结构体
        uint8_t new_state = (lv_obj_get_state(target) & LV_STATE_CHECKED) ? 1 : 0;

        // 判断是开启还是关闭
        if (new_state == 1 && g_mouse_ctrl.long_press_enabled == 0)
        {
            // 从关闭变为开启
            g_mouse_ctrl.enable_long_press = 1;
            g_mouse_ctrl.disable_long_press = 0;
        }
        else if (new_state == 0 && g_mouse_ctrl.long_press_enabled == 1)
        {
            // 从开启变为关闭
            g_mouse_ctrl.enable_long_press = 0;
            g_mouse_ctrl.disable_long_press = 1;
        }

        // 更新长按状态
        g_mouse_ctrl.long_press_enabled = new_state;
    }
}
/**
 * @brief 长按按键选择开关事件回调
 * @param e LVGL事件指针
 */
void lv_event_cb_ui_switch_device_spin_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        // 获取开关状态：0-左键，1-右键
        uint8_t switch_state = lv_obj_has_state(target, LV_STATE_CHECKED) ? 1 : 0;

        // 根据开关状态设置长按按键类型
        if (switch_state == 0)
        {
            g_mouse_ctrl.long_press_button = BLE_MOUSE_BUTTON_LEFT;
            Serial.println("长按按键切换为: 左键");
        }
        else
        {
            g_mouse_ctrl.long_press_button = BLE_MOUSE_BUTTON_RIGHT;
            Serial.println("长按按键切换为: 右键");
        }
    }
}

//==========|水平移动|==========

void lv_event_cb_ui_btn_device_spin_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        mouse_decrease_rotate_speed(); // 减少速度
        lv_label_set_text_fmt(objects.ui_labe_device_spin_1, "左右旋转速度: %d", g_mouse_ctrl.rotate_speed);
    }
}
void lv_event_cb_ui_btn_device_spin_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        mouse_increase_rotate_speed(); // 增加速度
        lv_label_set_text_fmt(objects.ui_labe_device_spin_1, "左右旋转速度: %d", g_mouse_ctrl.rotate_speed);
    }
}
void lv_event_cb_ui_slider_device_spin_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        g_mouse_ctrl.rotate_speed = lv_slider_get_value(objects.ui_slider_device_spin_1);
        lv_label_set_text_fmt(objects.ui_labe_device_spin_1, "左右旋转速度: %d", g_mouse_ctrl.rotate_speed);
        Serial.println("当前鼠标旋转速度: " + String(g_mouse_ctrl.rotate_speed));
    }
}

//==========|垂直移动|==========

void lv_event_cb_ui_btn_device_spin_5(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        mouse_decrease_vertical_speed(); // 减少速度
        lv_label_set_text_fmt(objects.ui_labe_device_spin_2, "上下旋转速度: %d", g_mouse_ctrl.vertical_speed);
    }
}
void lv_event_cb_ui_btn_device_spin_6(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        mouse_increase_vertical_speed(); // 增加速度
        lv_label_set_text_fmt(objects.ui_labe_device_spin_2, "上下旋转速度: %d", g_mouse_ctrl.vertical_speed);
    }
}
void lv_event_cb_ui_slider_device_spin_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        g_mouse_ctrl.vertical_speed = lv_slider_get_value(objects.ui_slider_device_spin_2);
        lv_label_set_text_fmt(objects.ui_labe_device_spin_2, "上下旋转速度: %d", g_mouse_ctrl.vertical_speed);
        Serial.println("当前鼠标垂直速度: " + String(g_mouse_ctrl.vertical_speed));
    }
}

//==========|水平滚动速度|==========

/**
 * @brief 水平滚轮速度减少按钮事件
 * @param e LVGL事件指针
 */
void lv_event_cb_ui_btn_device_spin_7(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        mouse_decrease_hwheel_speed();                                                                              // 减少水平滚轮速度
        lv_label_set_text_fmt(objects.ui_labe_device_spin_3, "水平滚动速度: %d", g_mouse_ctrl.scroll_hwheel_speed); // 后面是测试空格
    }
}
/**
 * @brief 水平滚轮速度增加按钮事件
 * @param e LVGL事件指针
 */
void lv_event_cb_ui_btn_device_spin_8(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        mouse_increase_hwheel_speed(); // 增加水平滚轮速度
        lv_label_set_text_fmt(objects.ui_labe_device_spin_3, "水平滚动速度: %d", g_mouse_ctrl.scroll_hwheel_speed);
    }
}
/**
 * @brief 水平滚轮速度滑条事件
 * @param e LVGL事件指针
 */
void lv_event_cb_ui_slider_device_spin_3(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        g_mouse_ctrl.scroll_hwheel_speed = lv_slider_get_value(objects.ui_slider_device_spin_3);
        lv_label_set_text_fmt(objects.ui_labe_device_spin_3, "水平滚动速度: %d", g_mouse_ctrl.scroll_hwheel_speed);
        Serial.println("当前水平滚轮速度: " + String(g_mouse_ctrl.scroll_hwheel_speed));
    }
}

//==========|上下滚动速度|==========

/**
 * @brief 垂直滚轮速度减少按钮事件
 * @param e LVGL事件指针
 */
void lv_event_cb_ui_btn_device_spin_9(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        mouse_decrease_wheel_speed(); // 减少垂直滚轮速度
        lv_label_set_text_fmt(objects.ui_labe_device_spin_4, "上下滚动速度: %d", g_mouse_ctrl.scroll_wheel_speed);
    }
}
/**
 * @brief 垂直滚轮速度增加按钮事件
 * @param e LVGL事件指针
 */
void lv_event_cb_ui_btn_device_spin_10(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        mouse_increase_wheel_speed(); // 增加垂直滚轮速度
        lv_label_set_text_fmt(objects.ui_labe_device_spin_4, "上下滚动速度: %d", g_mouse_ctrl.scroll_wheel_speed);
    }
}
/**
 * @brief 垂直滚轮速度滑条事件
 * @param e LVGL事件指针
 */
void lv_event_cb_ui_slider_device_spin_4(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        g_mouse_ctrl.scroll_wheel_speed = lv_slider_get_value(objects.ui_slider_device_spin_4);
        lv_label_set_text_fmt(objects.ui_labe_device_spin_4, "上下滚动速度: %d", g_mouse_ctrl.scroll_wheel_speed);
        Serial.println("当前垂直滚轮速度: " + String(g_mouse_ctrl.scroll_wheel_speed));
    }
}

// 测试用的空格 ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ...  ... ... ... 空格
void dev_ctrl_mouse_spin_init()
{
    // 开始运行
    lv_obj_add_event_cb(objects.ui_btn_device_spin_3, lv_event_cb_ui_btn_device_spin_3, LV_EVENT_ALL, NULL);
    // 结束运行
    lv_obj_add_event_cb(objects.ui_btn_device_spin_4, lv_event_cb_ui_btn_device_spin_4, LV_EVENT_ALL, NULL);
    // 一键重置按钮
    lv_obj_add_event_cb(objects.ui_btn_device_spin_11, lv_event_cb_ui_btn_device_spin_11, LV_EVENT_ALL, NULL);
    // 长按功能复选框
    lv_obj_add_event_cb(objects.ui_checkbox_device_spin_1, lv_event_cb_ui_checkbox_device_spin_1, LV_EVENT_ALL, NULL);
    // 长按按键选择开关
    lv_obj_add_event_cb(objects.ui_switch_device_spin_1, lv_event_cb_ui_switch_device_spin_1, LV_EVENT_ALL, NULL);

    // 减少左右速度
    lv_obj_add_event_cb(objects.ui_btn_device_spin_1, lv_event_cb_ui_btn_device_spin_1, LV_EVENT_ALL, NULL);
    // 增加左右速度
    lv_obj_add_event_cb(objects.ui_btn_device_spin_2, lv_event_cb_ui_btn_device_spin_2, LV_EVENT_ALL, NULL);
    // 左右速度滑条
    lv_obj_add_event_cb(objects.ui_slider_device_spin_1, lv_event_cb_ui_slider_device_spin_1, LV_EVENT_ALL, NULL);

    // 减少上下速度
    lv_obj_add_event_cb(objects.ui_btn_device_spin_5, lv_event_cb_ui_btn_device_spin_5, LV_EVENT_ALL, NULL);
    // 增加上下速度
    lv_obj_add_event_cb(objects.ui_btn_device_spin_6, lv_event_cb_ui_btn_device_spin_6, LV_EVENT_ALL, NULL);
    // 上下速度滑条
    lv_obj_add_event_cb(objects.ui_slider_device_spin_2, lv_event_cb_ui_slider_device_spin_2, LV_EVENT_ALL, NULL);

    // 减少水平滚动速度
    lv_obj_add_event_cb(objects.ui_btn_device_spin_7, lv_event_cb_ui_btn_device_spin_7, LV_EVENT_ALL, NULL);
    // 增加水平滚动速度
    lv_obj_add_event_cb(objects.ui_btn_device_spin_8, lv_event_cb_ui_btn_device_spin_8, LV_EVENT_ALL, NULL);
    // 水平滚动速度滑条
    lv_obj_add_event_cb(objects.ui_slider_device_spin_3, lv_event_cb_ui_slider_device_spin_3, LV_EVENT_ALL, NULL);

    // 减少垂直滚动速度
    lv_obj_add_event_cb(objects.ui_btn_device_spin_9, lv_event_cb_ui_btn_device_spin_9, LV_EVENT_ALL, NULL);
    // 增加垂直滚动速度
    lv_obj_add_event_cb(objects.ui_btn_device_spin_10, lv_event_cb_ui_btn_device_spin_10, LV_EVENT_ALL, NULL);
    // 垂直滚动速度滑条
    lv_obj_add_event_cb(objects.ui_slider_device_spin_4, lv_event_cb_ui_slider_device_spin_4, LV_EVENT_ALL, NULL);

    // 开机时恢复默认状态
    lv_label_set_text_fmt(objects.ui_labe_device_spin_1, "左右旋转速度: %d", g_mouse_ctrl.rotate_speed);
    lv_label_set_text_fmt(objects.ui_labe_device_spin_2, "上下旋转速度: %d", g_mouse_ctrl.vertical_speed);
    lv_label_set_text_fmt(objects.ui_labe_device_spin_3, "水平滚动速度: %d", g_mouse_ctrl.scroll_hwheel_speed);
    lv_label_set_text_fmt(objects.ui_labe_device_spin_4, "上下滚动速度: %d", g_mouse_ctrl.scroll_wheel_speed);
    // 同步复选框状态
    if (g_mouse_ctrl.long_press_enabled)
    {
        lv_obj_add_state(objects.ui_checkbox_device_spin_1, LV_STATE_CHECKED);
    }
    else
    {
        lv_obj_clear_state(objects.ui_checkbox_device_spin_1, LV_STATE_CHECKED);
    }
    // 同步开关状态
    if (g_mouse_ctrl.long_press_button == BLE_MOUSE_BUTTON_RIGHT)
    {
        lv_obj_add_state(objects.ui_switch_device_spin_1, LV_STATE_CHECKED);
    }
    else
    {
        lv_obj_clear_state(objects.ui_switch_device_spin_1, LV_STATE_CHECKED);
    }
}

void dev_ctrl_mouse_spin_loop()
{
    static uint32_t last_move_time = 0;
    static uint8_t long_press_active = 0; // 当前长按是否激活

    // (uint32_t)用于确保时间差计算正确，即使millis()发生溢出
    if ((uint32_t)(millis() - last_move_time) >= MOUSE_MOVE_INTERVAL_MS)
    {
        last_move_time = millis();

        // 只有在鼠标连接状态下才处理
        if (dev_ctrl_BleMouse_get_status())
        {
            // 优先处理长按开启请求
            if (g_mouse_ctrl.enable_long_press)
            {
                // 先检查按钮是否已被按下
                if (dev_ctrl_BleMouse_is_pressed(g_mouse_ctrl.long_press_button) == BLE_MOUSE_BUTTON_RELEASED)
                {
                    dev_ctrl_BleMouse_press(g_mouse_ctrl.long_press_button);
                    long_press_active = 1;
                    Serial.println("长按开启");
                }
                g_mouse_ctrl.enable_long_press = 0; // 清除请求标志
            }
            // 处理长按关闭请求
            else if (g_mouse_ctrl.disable_long_press)
            {
                // 先检查按钮是否已被按下
                if (dev_ctrl_BleMouse_is_pressed(g_mouse_ctrl.long_press_button) == BLE_MOUSE_BUTTON_PRESSED)
                {
                    dev_ctrl_BleMouse_release(g_mouse_ctrl.long_press_button);
                    long_press_active = 0;
                    Serial.println("长按关闭");
                }
                g_mouse_ctrl.disable_long_press = 0; // 清除请求标志
            }
            // 其他情况处理鼠标移动
            else if (g_mouse_ctrl.is_running)
            {
                dev_ctrl_BleMouse_move(g_mouse_ctrl.rotate_speed,
                                       g_mouse_ctrl.vertical_speed,
                                       g_mouse_ctrl.scroll_wheel_speed,
                                       g_mouse_ctrl.scroll_hwheel_speed);
            }
        }
    }
}
