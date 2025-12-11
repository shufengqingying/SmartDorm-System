#include "LVGLBackendManager.h"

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
    String key;    // 输入框key
    uint32_t time; // 输入框time
} state;

uint8_t isSaveData = 0; // 是否保存数据到Flash

// 调用后移动鼠标 1 left 2 right 1-4 上下左右
void screen_script_mouse_keyboard_move_mose(uint8_t dire)
{
    static uint8_t old_dire;
    if (dire != 0)
    {
        old_dire = dire;
    }

    static int32_t time_dl;
    static uint32_t time;
    uint8_t j;
    if ((uint32_t)(millis() - time) >= 500)
    {
        time_dl = 300;
        // Serial.println("2秒");
    }
    time = millis();

    // 执行移动鼠标
    static uint32_t time_5;
    if ((uint32_t)(millis() - time_5) >= time_dl)
    {
        time_5 = millis();

        time_dl -= 30;
        if (time_dl < 5)
        {
            time_dl = 5;
        }
        Serial.println("正在移动鼠标");
        switch (old_dire)
        {
        case 1: // up
            // Mouse.move(0, -1);
            break;
        case 2: // down
            // Mouse.move(0, 1);
            break;
        case 3: // left
            // Mouse.move(-1, 0);
            break;
        case 4: // right
            // Mouse.move(1, 0);
            break;
        }
    }
}
// event cb
void lv_event_cb_screen_script_mouse_keyboard_btn_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        state.btn1 = 1;
        screen_script_mouse_keyboard_move_mose(1); //
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        state.btn1 = 0;
        Serial.println("上");
    }
} // 上下左右按钮
void lv_event_cb_screen_script_mouse_keyboard_btn_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        state.btn2 = 1;
        screen_script_mouse_keyboard_move_mose(2); //
        Serial.println("下");
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        state.btn2 = 0;
        Serial.println("下");
    }
} // 上下左右按钮
void lv_event_cb_screen_script_mouse_keyboard_btn_3(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        state.btn3 = 1;
        screen_script_mouse_keyboard_move_mose(3); //
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        state.btn3 = 0;
        Serial.println("左");
    }
} // 上下左右按钮
void lv_event_cb_screen_script_mouse_keyboard_btn_4(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 按下时
    if (event_code == LV_EVENT_PRESSED)
    {
        state.btn4 = 1;
        screen_script_mouse_keyboard_move_mose(4); //
    }
    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        state.btn4 = 0;
        Serial.println("右");
    }
} // 上下左右按钮
// 开始按钮
void lv_event_cb_screen_script_mouse_keyboard_btn_5(lv_event_t *e)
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
void lv_event_cb_screen_script_mouse_keyboard_btn_6(lv_event_t *e)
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

// 写入要修改的数据
void __Save_data_flash()
{
    // sf_table.write(1, state.time); // time
    // sf_table.write(2, state.key);  // key
    // sf_table.write(3, state.chk1); // 左键
    // sf_table.write(4, state.chk2); // 右键
}
// 初始化
void screen_script_mouse_keyboard_init()
{
    //     // 键鼠初始化
    //     Keyboard.begin();
    //     Mouse.begin();

    //     // 上下左右按钮
    //     lv_obj_add_event_cb(objects.ui_btn_mouse_keyboard_up, lv_event_cb_screen_script_mouse_keyboard_btn_1, LV_EVENT_ALL, NULL);
    //     lv_obj_add_event_cb(objects.ui_btn_mouse_keyboard_down, lv_event_cb_screen_script_mouse_keyboard_btn_2, LV_EVENT_ALL, NULL);
    //     lv_obj_add_event_cb(objects.ui_btn_mouse_keyboard_left, lv_event_cb_screen_script_mouse_keyboard_btn_3, LV_EVENT_ALL, NULL);
    //     lv_obj_add_event_cb(objects.ui_btn_mouse_keyboard_right, lv_event_cb_screen_script_mouse_keyboard_btn_4, LV_EVENT_ALL, NULL);
    //     // 开启和关闭
    //     lv_obj_add_event_cb(objects.ui_btn_mouse_keyboard_start, lv_event_cb_screen_script_mouse_keyboard_btn_5, LV_EVENT_ALL, NULL);
    //     lv_obj_add_event_cb(objects.ui_btn_mouse_keyboard_end, lv_event_cb_screen_script_mouse_keyboard_btn_6, LV_EVENT_ALL, NULL);
    //     // 选择左右鼠标按键
    //     lv_obj_add_event_cb(objects.ui_cheakbox_mouse_keyboard_left, lv_event_cb_screen_script_mouse_keyboard_CheckBox_1, LV_EVENT_ALL, NULL);
    //     lv_obj_add_event_cb(objects.ui_cheakbox_mouse_keyboard_right, lv_event_cb_screen_script_mouse_keyboard_CheckBox_2, LV_EVENT_ALL, NULL);
    //     // 输入框变化触发保存
    //     lv_obj_add_event_cb(objects.ui_text_area_mouse_keyboard_time, lv_event_cb_screen_script_mouse_keyboard_text_area_1, LV_EVENT_ALL, NULL);
    //     lv_obj_add_event_cb(objects.ui_text_area_mouse_keyboard_key, lv_event_cb_screen_script_mouse_keyboard_text_area_2, LV_EVENT_ALL, NULL);

    // #if 1 // 恢复保存在Flash的历史记录状态
    //     // 时间框恢复
    //     uint32_t ___t = sf_table.readInt(1);
    //     if (___t < 5)
    //     {
    //         lv_textarea_set_text(objects.ui_text_area_mouse_keyboard_time, "1000"); // time
    //     }
    //     else
    //     {
    //         lv_textarea_set_text(objects.ui_text_area_mouse_keyboard_time, sf_table.readString(1).c_str()); // time
    //     }
    //     // key框恢复
    //     lv_textarea_set_text(objects.ui_text_area_mouse_keyboard_key, sf_table.readString(2).c_str()); // key

    //     // 恢复复选框状态
    //     uint8_t i = sf_table.readInt(3);
    //     if (i)
    //     {
    //         state.chk1 = 1;
    //         lv_obj_add_state(objects.ui_cheakbox_mouse_keyboard_left, LV_STATE_CHECKED); /* 让复选框处于勾选 */
    //     }
    //     else
    //     {
    //         state.chk1 = 0;
    //         lv_obj_clear_state(objects.ui_cheakbox_mouse_keyboard_left, LV_STATE_CHECKED); // 取消勾选
    //     }
    //     i = sf_table.readInt(4);
    //     if (i)
    //     {
    //         state.chk2 = 1;
    //         lv_obj_add_state(objects.ui_cheakbox_mouse_keyboard_right, LV_STATE_CHECKED); /* 让复选框处于勾选 */
    //     }
    //     else
    //     {
    //         state.chk2 = 0;
    //         lv_obj_clear_state(objects.ui_cheakbox_mouse_keyboard_right, LV_STATE_CHECKED); // 取消勾选
    //     }
    // #endif
}

// 循环 1mstask
void screen_script_mouse_keyboard_loop()
{
    // static uint32_t time_x;
    // if (state.btn5)
    // {
    //     if (state.time != 0)
    //     {
    //         if ((uint32_t)(millis() - time_x) >= state.time)
    //         {
    //             time_x = millis();
    //             Serial.printf("节拍器时间为%d\n", state.time);
    //             if (Keyboard.isConnected())
    //             {
    //                 if (state.chk1)
    //                 {
    //                     Mouse.click(MOUSE_LEFT); // 左键
    //                 }
    //                 if (state.chk2)
    //                 {
    //                     Mouse.click(MOUSE_RIGHT); // 右键
    //                 }
    //                 if (state.key != "")
    //                 {
    //                     Keyboard.print(state.key); // 按键
    //                 }
    //             }
    //         }
    //     }
    // }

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
    //     screen_script_mouse_keyboard_move_mose(0);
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
