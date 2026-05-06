#include "display.h"            // 显示模块聚合头文件

#define CLICK_MODE_DEFAULT 0 // 默认点击模式（0=点击，1=长按）

// 按钮状态
struct State
{
    uint8_t btn1;  // 上
    uint8_t btn2;  // 下
    uint8_t btn3;  // 左
    uint8_t btn4;  // 右
    uint8_t btn5;  // 开启
    uint8_t btn6;  // 关闭
    uint8_t chk1;  // 左键
    uint8_t chk2;  // 右键
    uint8_t chk3;  // 新增：点击模式选择（0=点击，1=长按）
    String key;    // 输入框key
    uint32_t time; // 输入框time
} state;

uint8_t isSaveData = 0; // 是否保存数据到Flash
/**
 * @brief 根据全局状态中的方向按钮状态持续移动鼠标指针
 *
 * 此函数被设计为在主循环中周期性调用（由 dev_ctrl_mouse_keyboard_loop 调用），
 * 根据 state.btn1~btn4 的实时状态组合控制鼠标移动方向。
 * - 支持多方向同时按下时的矢量合成（如同时按"上+右"则向右上移动）
 * - 严格限制最小移动间隔为 5ms，防止蓝牙数据包过载
 * - 每次移动偏移量固定为 1 像素（X/Y 轴独立计算）
 * - 无加速度逻辑（注：原注释中"加速度效果"描述有误，实际未实现）
 *
 * 注意：函数无参数，方向完全由全局 state 结构体中的按钮状态决定。
 *       按钮事件回调中调用此函数时应移除参数（原代码中 move_mouse_direction(1) 等调用需修正）。
 */
void move_mouse_direction()
{
    // 限制移动频率，避免蓝牙数据包过载或系统不稳定
    static uint32_t time_last_move = 0;
    uint32_t current_time = millis();

    // 未到最小间隔或未连接时直接返回
    if ((current_time - time_last_move) < 5 || !dev_ctrl_BleMouse_get_status())
    {
        return;
    }

    // 计算合成移动偏移量（支持多方向组合）
    int8_t move_x = 0;
    int8_t move_y = 0;

    if (state.btn3)
        move_x -= 1; // 左
    if (state.btn4)
        move_x += 1; // 右
    if (state.btn1)
        move_y -= 1; // 上
    if (state.btn2)
        move_y += 1; // 下

    // 仅当有有效移动时发送指令并更新时间戳
    if (move_x != 0 || move_y != 0)
    {
        dev_ctrl_BleMouse_move(move_x, move_y, 0, 0);
        time_last_move = current_time; // 仅成功移动后更新时间戳
    }
    // 无方向按下时：不更新时间戳，保持下次可立即响应新按键
}

// event cb
void lv_event_cb_ui_btn_auto_clicker_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        state.btn1 = 1;
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        state.btn1 = 0;
        Serial.println("上");
    }
} // 上下左右按钮
void lv_event_cb_ui_btn_auto_clicker_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        state.btn2 = 1;
        Serial.println("下");
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        state.btn2 = 0;
        Serial.println("下");
    }
} // 上下左右按钮
void lv_event_cb_ui_btn_auto_clicker_3(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        state.btn3 = 1;
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        state.btn3 = 0;
        Serial.println("左");
    }
} // 上下左右按钮
void lv_event_cb_ui_btn_auto_clicker_4(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        state.btn4 = 1;
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        state.btn4 = 0;
        Serial.println("右");
    }
} // 上下左右按钮
// 开始按钮
void lv_event_cb_ui_btn_auto_clicker_5(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        state.btn5 = 1;
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        // state.btn5 = 0;
        // 获取输入框的key按键内容
        state.key = (String)lv_textarea_get_text(objects.ui_text_area_mouse_keyboard_key);
        if (state.key.length() >= 30)
        {
            state.key = "";
            lv_textarea_set_text(objects.ui_text_area_mouse_keyboard_key, "too long");
        }
        // 获取输入框的time循环时间内容
        String t;
        t = (String)lv_textarea_get_text(objects.ui_text_area_mouse_keyboard_time);
        state.time = (uint32_t)t.toInt();

        if (state.time == 0)
        {
            state.time = 1000; // 用户未输入时默认为1000ms
        }
        if (state.time < 5)
        {
            state.time = 5; // 最小节拍时间为5
        }
        t = state.time;
        lv_textarea_set_text(objects.ui_text_area_mouse_keyboard_time, t.c_str()); // 反向显示确认

        Serial.printf("开始,时间:%d 按键:%s\n", state.time, state.key);
    }
}
// 结束按钮
void lv_event_cb_ui_btn_auto_clicker_6(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        state.btn6 = 1;
        state.btn5 = 0; // 关闭
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        state.btn6 = 0;
        Serial.println("结束");
    }
}
void lv_event_cb_screen_script_mouse_keyboard_CheckBox_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        /* LVGL 8.x 的正确状态检查方式 */
        state.chk1 = lv_obj_get_state(target) & LV_STATE_CHECKED;
        isOpen_Touch = !state.chk1;
        // Serial.printf("复选框状态为%d\n", state.chk1);

        isSaveData = 1; // 一段时间后保存数据到Flash
    }
}
void lv_event_cb_screen_script_mouse_keyboard_CheckBox_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        /* LVGL 8.x 的正确状态检查方式 */
        state.chk2 = lv_obj_get_state(target) & LV_STATE_CHECKED;
        isOpen_Touch = !state.chk2;
        // Serial.printf("复选框状态为%d\n", state.chk2);
        isSaveData = 1; // 一段时间后保存数据到Flash
    }
}
void lv_event_cb_screen_script_mouse_keyboard_text_area_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        state.time = (uint32_t)((String)lv_textarea_get_text(objects.ui_text_area_mouse_keyboard_time)).toInt();
        isSaveData = 1; // 一段时间后保存数据到Flash
    }
}
void lv_event_cb_screen_script_mouse_keyboard_text_area_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        state.key = (String)lv_textarea_get_text(objects.ui_text_area_mouse_keyboard_key);
        isSaveData = 1; // 一段时间后保存数据到Flash
    }
}

// 新增：点击/长按模式选择复选框的事件回调
void lv_event_cb_screen_script_mouse_keyboard_CheckBox_3(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        /* LVGL 8.x 的正确状态检查方式 */
        state.chk3 = lv_obj_get_state(target) & LV_STATE_CHECKED;

        if (state.chk3)
        {
            Serial.println("切换到长按模式");
        }
        else
        {
            Serial.println("切换到点击模式");
        }
    }
}

// 写入要修改的数据
void __Save_data_flash()
{
    // sf_table.write(1, state.time); // time
    // sf_table.write(2, state.key);  // key
    // sf_table.write(3, state.chk1); // 左键
    // sf_table.write(4, state.chk2); // 右键
}
// 初始化
void dev_ctrl_mouse_keyboard_init()
{
    // 上
    lv_obj_add_event_cb(objects.ui_btn_auto_clicker_1, lv_event_cb_ui_btn_auto_clicker_1, LV_EVENT_ALL, NULL);
    // 下
    lv_obj_add_event_cb(objects.ui_btn_auto_clicker_2, lv_event_cb_ui_btn_auto_clicker_2, LV_EVENT_ALL, NULL);
    // 左
    lv_obj_add_event_cb(objects.ui_btn_auto_clicker_3, lv_event_cb_ui_btn_auto_clicker_3, LV_EVENT_ALL, NULL);
    // 右
    lv_obj_add_event_cb(objects.ui_btn_auto_clicker_4, lv_event_cb_ui_btn_auto_clicker_4, LV_EVENT_ALL, NULL);

    // 开启和关闭
    lv_obj_add_event_cb(objects.ui_btn_auto_clicker_5, lv_event_cb_ui_btn_auto_clicker_5, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_btn_auto_clicker_6, lv_event_cb_ui_btn_auto_clicker_6, LV_EVENT_ALL, NULL);
    // 点击/长按模式选择
    lv_obj_add_event_cb(objects.ui_cheakbox_mouse_keyboard_1, lv_event_cb_screen_script_mouse_keyboard_CheckBox_3, LV_EVENT_ALL, NULL);

    // 选择左右鼠标按键
    lv_obj_add_event_cb(objects.ui_cheakbox_mouse_keyboard_left, lv_event_cb_screen_script_mouse_keyboard_CheckBox_1, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_cheakbox_mouse_keyboard_right, lv_event_cb_screen_script_mouse_keyboard_CheckBox_2, LV_EVENT_ALL, NULL);

    // 恢复点击/长按模式
    state.chk3 = CLICK_MODE_DEFAULT;
    if (state.chk3)
    {
        lv_obj_add_state(objects.ui_cheakbox_mouse_keyboard_1, LV_STATE_CHECKED);
    }
    else
    {
        lv_obj_clear_state(objects.ui_cheakbox_mouse_keyboard_1, LV_STATE_CHECKED);
    }
}

// 循环 1mstask
void dev_ctrl_mouse_keyboard_loop()
{
    static uint32_t time_x;
    static uint32_t time_display = 0; // 显示更新定时器

    if (state.btn5)
    {
        if (state.time != 0)
        {
            if ((uint32_t)(millis() - time_x) >= state.time)
            {
                time_x = millis();
                if (dev_ctrl_BleMouse_get_status())
                {
                    if (state.chk1)
                    {
                        if (state.chk3) // 长按模式
                        {
                            // 左键长按
                            dev_ctrl_BleMouse_press(BLE_MOUSE_BUTTON_LEFT);
                            vTaskDelay(pdMS_TO_TICKS(100));
                            dev_ctrl_BleMouse_release(BLE_MOUSE_BUTTON_LEFT);
                        }
                        else // 点击模式
                        {
                            // 左键单击
                            dev_ctrl_BleMouse_click(BLE_MOUSE_BUTTON_LEFT);
                        }
                    }

                    if (state.chk2)
                    {
                        if (state.chk3) // 长按模式
                        {
                            // 右键长按
                            dev_ctrl_BleMouse_press(BLE_MOUSE_BUTTON_RIGHT);
                            vTaskDelay(pdMS_TO_TICKS(100));
                            dev_ctrl_BleMouse_release(BLE_MOUSE_BUTTON_RIGHT);
                        }
                        else // 点击模式
                        {
                            // 右键单击
                            dev_ctrl_BleMouse_click(BLE_MOUSE_BUTTON_RIGHT);
                        }
                    }
                }
            }

            // ===== 倒计时显示（100ms更新一次） =====
            if ((uint32_t)(millis() - time_display) >= 100) // 100ms定时器
            {
                time_display = millis();

                uint32_t remaining = state.time - (millis() - time_x);
                char buf[32];

                // 统一显示为秒，保留一位小数
                snprintf(buf, sizeof(buf), "下次触发:%.1fs", remaining / 1000.0);
                lv_label_set_text(objects.ui_label_auto_clicker_1, buf);
            }
            // =====================================
        }
    }
    else
    {
        // ===== 未启动时显示0 =====
        lv_label_set_text(objects.ui_label_auto_clicker_1, "已暂停");
        // ========================
    }

    move_mouse_direction();

    // // 按键被按下后持续触发1秒
    // static uint32_t time_1000;
    // static uint8_t stt;
    // if (state.btn1 == 1 || state.btn2 == 1 || state.btn3 == 1 || state.btn4 == 1)
    // {
    //     stt = 1;
    //     time_1000 = millis();
    //     // Serial.printf("按键被触发");
    // }

    // if (stt)
    // {
    //     if ((uint32_t)(millis() - time_1000) >= 500)
    //     {
    //         time_1000 = millis();
    //         stt = 0;
    //         Serial.printf("时间归零");
    //     }
    //     move_mouse_direction(0);
    // }

    // // 一段时间后保存数据到Flash
    // static uint32_t time_savedata;
    // if (isSaveData)
    // {
    //     if ((uint32_t)(millis() - time_savedata) >= SAVE_DATA_TIME)
    //     {
    //         isSaveData = 0;
    //         // __Save_data_flash(); // 修改数据，准备保存
    //         // sf_table.save();     // 保存数据到Flash
    //         // Serial.println("保存数据到Flash");
    //     }
    // }
    // else
    // {
    //     time_savedata = millis();
    // }
}
