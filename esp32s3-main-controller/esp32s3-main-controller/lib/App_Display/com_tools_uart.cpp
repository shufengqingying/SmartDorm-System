#include "display.h"            // 显示模块聚合头文件

String uart_buffer_screen;           // 显示缓存
uint8_t state_udp_sent_recive;       // 判断是否启用UDP功能
uint8_t state_udp_sent_recive_gb;    // 判断是否启用UDP广播功能
uint8_t state_uart_message_n = true; // 判断是否添加换行

// 全局环形缓冲区（用于显示）
static uint8_t uart_display_ringbuf[ESPNOW_BUFFER_SIZE + 1] = {0}; // +1 确保有空间放 \0
// 写指针 指向下一个可写入的位置
static uint16_t uart_display_write_pos = 0;
// 读指针 指向当前显示内容的起始位置
static uint16_t uart_display_read_pos = 0;
// 缓冲区未满标志
static uint8_t uart_display_buf_not_full = 1;

/**
 * @brief 将一条格式化好的 ESP-NOW 消息追加到环形显示缓冲区
 * @param msg 以 '\0' 结尾的完整消息
 */
void uart_display_append_message(const EspNowMsg_t *msg)
{
    /**
     * 这是一种很特殊的环形缓冲区，用于LVGL的追加消息显示，自动抛弃旧消息
     * 所以环形缓冲区需要一种轮转机制，
     * 在写入的消息未填满消息缓冲区时，直接写入，并且读取指针的位置固定
     * 如果累计和即将写入的消息已经超过总数据长度，
     * 那么需要移动读取指针，确保读取指针总是指向最新数据的起始位置
     * 这个过程就自动实现了“抛弃旧消息”的功能
     * 而读取指针始终在写入完成后，向后移动一位写入0，保证每一次读取的数据都是完整的字符串
     * 这严格要求 写入的数据末尾没有 \0 是连续的字符串
     * 并且 ！ 缓冲区长度必须大于数据长度 1 否则缓冲区将会失效
     */

    // 如果为空消息
    if (msg == NULL)
    {
        return;
    }

    // 获取消息长度
    size_t msg_len = strlen(msg->data);
    // 如果消息长度为零
    if (msg_len == 0)
    {
        return;
    }

    // 截断超长消息
    if (msg_len > ESPNOW_BUFFER_SIZE)
    {
        msg_len = ESPNOW_BUFFER_SIZE;
    }

    // 第一次运行时，缓冲区未满，无需移动读取指针
    if (!uart_display_buf_not_full)
    {
        // 计算读取指针的位置
        if (msg_len < ESPNOW_BUFFER_SIZE)
        {
            // 读取指针的位置始终比写指针多一位,所以直接位移相同的距离
            uart_display_read_pos = (uart_display_read_pos + msg_len) % (ESPNOW_BUFFER_SIZE + 1);

            // Serial.print("短消息，调整读取指针到位置: ");
            // Serial.println(uart_display_read_pos);
        }
        // 如果消息填满了队列，那么需要使读指针位置-1
        else if (msg_len == ESPNOW_BUFFER_SIZE)
        {
            uart_display_read_pos = (uart_display_read_pos + ESPNOW_BUFFER_SIZE) % (ESPNOW_BUFFER_SIZE + 1);

            // Serial.print("长消息，调整读取指针到位置: ");
            // Serial.println(uart_display_read_pos);
        }
    }

    // 开始复制消息到环形缓冲区
    for (uint16_t i = 0; i < msg_len; i++)
    {
        // 写入数据
        uart_display_ringbuf[uart_display_write_pos] = (msg->data[i] == '\0') ? ' ' : msg->data[i]; // 避免写入 \0

        // Serial.printf("'%c' : %d \n", msg->data[i], uart_display_write_pos);

        // 移动写入指针 自动闭环 自动移到数据末尾
        uart_display_write_pos = (uart_display_write_pos + 1) % (ESPNOW_BUFFER_SIZE + 1);

        if (uart_display_buf_not_full)
        {
            // 如果写指针遇到了读指针，说明缓冲区满了
            if (((uart_display_write_pos + 1) % (ESPNOW_BUFFER_SIZE + 1)) == (uart_display_read_pos % (ESPNOW_BUFFER_SIZE + 1)))
            {
                uart_display_buf_not_full = 0; // 标记缓冲区已满

                // Serial.print("缓冲区已满，开始覆盖旧数据");

                // 将读取指针移动剩余未写入的数据长度
                uart_display_read_pos = (uart_display_write_pos + (msg_len - i)) % (ESPNOW_BUFFER_SIZE + 1);

                // Serial.print("调整读取指针到位置: ");
                // Serial.println(uart_display_read_pos);
            }
        }
    }

    // 向数据末尾写入 '\0'
    uart_display_ringbuf[uart_display_write_pos] = '\0';

    // Serial.print("调整写入指针到位置: ");
    // Serial.print(uart_display_write_pos);
    // Serial.println(" 并写入终止符 \\0");
}

/**
 * @brief 从环形显示缓冲区读取当前全部有效内容，写入到 dst 缓冲区（以 \0 结尾）
 * @param dst 目标缓冲区，大小必须 >= (ESPNOW_BUFFER_SIZE + 1)
 * @return 返回有效字符数（不包括结尾的 '\0'）
 */
size_t uart_display_read_to_buffer(char dst[ESPNOW_BUFFER_SIZE + 1])
{
    uint16_t read_pos = uart_display_read_pos;
    size_t i = 0;
    const uint16_t N = ESPNOW_BUFFER_SIZE + 1;

    for (; i < N; i++)
    {
        dst[i] = uart_display_ringbuf[read_pos];
        if (dst[i] == '\0')
        {
            break;
        }
        read_pos = (read_pos + 1) % N;
    }
    return i; // i 是 '\0' 的索引，即不含 \0 的字符串长度
}

/**
 * @brief 更新接收页面的显示内容和占用状态
 */
void uart_display_update_label(void)
{
    char temp_display_buf[ESPNOW_BUFFER_SIZE + 1];
    size_t current_display_length = uart_display_read_to_buffer(temp_display_buf);

    // 更新主消息显示
    lv_label_set_text(objects.ui_monitor_label_1, temp_display_buf);

    // 更新状态显示 已用/总容量
    char status_buf[32];
    snprintf(status_buf, sizeof(status_buf), "%d/%d", (int)current_display_length, (int)ESPNOW_BUFFER_SIZE);
    lv_label_set_text(objects.ui_monitor_label_2, status_buf);
}

// 发送输入框1内容
void lv_event_ui_monitor_button_6(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_CLICKED)
    {
        const char *input_text = lv_textarea_get_text(objects.ui_monitor_textarea_3);
        size_t len = strlen(input_text);
        if (len == 0)
            return;

        // 构造 "sent-> ...\n" 消息
        char formatted_msg[ESPNOW_BUFFER_SIZE + 1]; // 足够容纳前缀+内容+'\n'+'\0'
        int written = snprintf(formatted_msg, sizeof(formatted_msg), ">> %s\n", input_text);

        // 确保不会超限
        if (written <= 0 || written >= (int)sizeof(formatted_msg))
        {
            return;
        }

        EspNowMsg_t local_msg;
        memcpy(local_msg.data, formatted_msg, written + 1); // 包含 '\0'

        // 直接追加到显示缓冲区
        uart_display_append_message(&local_msg);
        uart_display_update_label();

        // // 深度复制前 len 字节
        // memcpy(send_msg.data, input_text, len);
        // // 显式添加终止符（放在第 len 位，即 data[len]）
        // send_msg.data[len] = '\0';

        // // 发送到接收队列（用于本地回显测试）
        // xQueueSend(espNowRxQueue, &send_msg, 0);
        // Serial.print("发送 ESP-NOW 消息: ");
        // Serial.println(send_msg.data);
    }
}

// 发送输入框2内容
void lv_event_ui_monitor_button_7(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_CLICKED)
    {
        const char *input_text = lv_textarea_get_text(objects.ui_monitor_textarea_4);
        size_t len = strlen(input_text);
        if (len == 0)
            return;

        // 构造 "sent-> ...\n" 消息
        char formatted_msg[ESPNOW_BUFFER_SIZE + 1]; // 足够容纳前缀+内容+'\n'+'\0'
        int written = snprintf(formatted_msg, sizeof(formatted_msg), ">> %s\n", input_text);

        // 确保不会超限
        if (written <= 0 || written >= (int)sizeof(formatted_msg))
        {
            return;
        }

        EspNowMsg_t local_msg;
        memcpy(local_msg.data, formatted_msg, written + 1); // 包含 '\0'

        // 直接追加到显示缓冲区
        uart_display_append_message(&local_msg);
        uart_display_update_label();
    }
}

// 清除输入框显示
void lv_event_ui_monitor_button_8(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_CLICKED)
    {
        lv_textarea_set_text(objects.ui_monitor_textarea_3, "");
        lv_textarea_set_text(objects.ui_monitor_textarea_4, "");
    }
}
// 清除接收状态
void lv_event_ui_monitor_button_5(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_CLICKED)
    {
        // 重置读写指针
        uart_display_read_pos = 0;
        uart_display_write_pos = 0;
        // 清空整个环形缓冲区
        memset(uart_display_ringbuf, 0, sizeof(uart_display_ringbuf));
        // 重置缓冲区未满标志
        uart_display_buf_not_full = 1;
        // 刷新显示
        uart_display_update_label();
    }
}

//===---===|开关|===---===//

// 决定是否启用UDP功能
void lv_event_ui_monitor_checkbox_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        // 返回 bool 类型， 开-1 ； 关-2
        // bool i = lv_obj_has_state(objects.ui_uart_udp_switch, LV_STATE_CHECKED);
        // state_udp_sent_recive = i;
    }
}

void lv_event_ui_monitor_checkbox_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        // 返回 bool 类型， 开-1 ； 关-2
        // bool i = lv_obj_has_state(objects.ui_switch_guang_bo, LV_STATE_CHECKED);
        // state_udp_sent_recive_gb = i;
    }
}
// 决定是否启用数据自动换行功能
void lv_event_ui_monitor_checkbox_3(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        // 返回 bool 类型， 开-1 ； 关-2
        // bool i = lv_obj_has_state(objects.ui_message_add_n, LV_STATE_CHECKED);
        // state_uart_message_n = i;
    }
}

// 初始化
void com_tools_uart_init()
{
    // 清除输入框显示
    lv_obj_add_event_cb(objects.ui_monitor_button_8, lv_event_ui_monitor_button_8, LV_EVENT_ALL, NULL);
    // 发送输入框1内容
    lv_obj_add_event_cb(objects.ui_monitor_button_6, lv_event_ui_monitor_button_6, LV_EVENT_ALL, NULL);
    // 发送输入框2内容
    lv_obj_add_event_cb(objects.ui_monitor_button_7, lv_event_ui_monitor_button_7, LV_EVENT_ALL, NULL);

    // 清除接收lable内容
    lv_obj_add_event_cb(objects.ui_monitor_button_5, lv_event_ui_monitor_button_5, LV_EVENT_ALL, NULL);

    // 决定是否启用UDP单播功能
    lv_obj_add_event_cb(objects.ui_monitor_checkbox_1, lv_event_ui_monitor_checkbox_1, LV_EVENT_ALL, NULL);
    // 决定是否启用UDP广播功能
    lv_obj_add_event_cb(objects.ui_monitor_checkbox_2, lv_event_ui_monitor_checkbox_2, LV_EVENT_ALL, NULL);
    // 发送串口数据是否添加换行
    lv_obj_add_event_cb(objects.ui_monitor_checkbox_3, lv_event_ui_monitor_checkbox_3, LV_EVENT_ALL, NULL);

    // 使用全字库
    //  lv_obj_set_style_text_font(objects.ui_uart_textlable, &ui_font_ui_font_16_chinese_all, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// 运行
void com_tools_uart_loop()
{
}
