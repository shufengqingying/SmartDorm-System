#include "LVGLBackendManager.h"


String uart_buffer_screen;           // 显示缓存
uint8_t state_udp_sent_recive;       // 判断是否启用UDP功能
uint8_t state_udp_sent_recive_gb;    // 判断是否启用UDP广播功能
uint8_t state_uart_message_n = true; // 判断是否添加换行


// 发送输入框内容
void lv_event_sent_arc_text(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_CLICKED)
    {
        // 发送文字到串口
        String data = (String)lv_textarea_get_text(objects.ui_uart_textarea);

        if (data == "ip")
        {
            // uart_buffer_screen += WiFi.localIP().toString();//STA模式IP地址
            uart_buffer_screen += WiFi.softAPIP().toString();                         // AP模式IP地址
            lv_label_set_text(objects.ui_uart_textlable, uart_buffer_screen.c_str()); // 显示文字到页面
            return;
        }

        // 发送串口数据
        state_uart_message_n > 0 ? Serial.println(data) : Serial.print(data);

        // 向已经连接的串口设备发送
        if (state_udp_sent_recive && !state_udp_sent_recive_gb)
        {
            // for (uint8_t i = 0; i < HeartLinkNumber; i++)
            // { // 如果处于活跃状态
            //     if (heartLink.getActive(i))
            //     { // 发送请求
            //         if (state_uart_message_n)
            //         {
            //             data += "\n";
            //         }
            //         if (heartLink.getType(i) == "serial_port_device")
            //         {
            //             sf_udp.sent(localPort, data.c_str(), heartLink.getIP(i).toString());
            //         }
            //     } // end act
            // } // end for
        }
        // 发送广播
        else if (!state_udp_sent_recive && state_udp_sent_recive_gb)
        {
            // sf_udp.sent(localPort, data.c_str());
        }
    }
}
// 清除输入框显示
void lv_event_clear_arc_text(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_CLICKED)
    {
        lv_textarea_set_text(objects.ui_uart_textarea, "");
    }
}
// 清除文字lable显示
void lv_event_clear_lable_text(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_CLICKED)
    {
        lv_label_set_text(objects.ui_uart_textlable, "暂无消息\n"); // 显示文字到页面
        uart_buffer_screen = "";
    }
}

//===---===|开关|===---===//

// 决定是否启用UDP功能
void lv_event_UDP_switch(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        // 返回 bool 类型， 开-1 ； 关-2
        bool i = lv_obj_has_state(objects.ui_uart_udp_switch, LV_STATE_CHECKED);
        state_udp_sent_recive = i;
    }
}

void lv_event_UDP_switch_gb(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        // 返回 bool 类型， 开-1 ； 关-2
        bool i = lv_obj_has_state(objects.ui_switch_guang_bo, LV_STATE_CHECKED);
        state_udp_sent_recive_gb = i;
    }
}
// 决定是否启用数据自动换行功能
void lv_event_switch_message_add_n(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        // 返回 bool 类型， 开-1 ； 关-2
        bool i = lv_obj_has_state(objects.ui_message_add_n, LV_STATE_CHECKED);
        state_uart_message_n = i;
    }
}


// 初始化
void com_tools_uart_init()
{
    // 清除输入框显示
    lv_obj_add_event_cb(objects.ui_uart_outputclear, lv_event_clear_arc_text, LV_EVENT_ALL, NULL);
    // 发送输入框内容
    lv_obj_add_event_cb(objects.ui_uart_oututsent, lv_event_sent_arc_text, LV_EVENT_ALL, NULL);
    // 清除接收lable内容
    lv_obj_add_event_cb(objects.ui_uart_inputclear, lv_event_clear_lable_text, LV_EVENT_ALL, NULL);
    // 决定是否启用UDP功能
    lv_obj_add_event_cb(objects.ui_uart_udp_switch, lv_event_UDP_switch, LV_EVENT_ALL, NULL);
    // 决定是否启用UDP广播功能
    lv_obj_add_event_cb(objects.ui_switch_guang_bo, lv_event_UDP_switch_gb, LV_EVENT_ALL, NULL);
    // 发送串口数据是否添加换行
    lv_obj_add_event_cb(objects.ui_message_add_n, lv_event_switch_message_add_n, LV_EVENT_ALL, NULL);

    // 使用全字库
    //  lv_obj_set_style_text_font(objects.ui_uart_textlable, &ui_font_ui_font_16_chinese_all, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// 运行
void com_tools_uart_loop()
{
}
