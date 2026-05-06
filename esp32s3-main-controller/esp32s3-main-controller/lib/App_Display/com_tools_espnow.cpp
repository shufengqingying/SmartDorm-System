#include "display.h"            // 显示模块聚合头文件

// 全局环形缓冲区（用于显示）
static uint8_t espnow_display_ringbuf[ESPNOW_BUFFER_SIZE + 1] = {0}; // +1 确保有空间放 \0
// 写指针 指向下一个可写入的位置
static uint16_t espnow_display_write_pos = 0;
// 读指针 指向当前显示内容的起始位置
static uint16_t espnow_display_read_pos = 0;
// 缓冲区未满标志
static uint8_t espnow_display_buf_not_full = 1;

// 是否启用 ESP-NOW 数据监控
uint8_t state_espnow_monitor_enabled = 0; // 默认禁用
// 是否接收串口数据并显示
uint8_t state_uart_rx_enabled = 0;
// 是否允许通过 UI 发送数据到串口
uint8_t state_uart_tx_enabled = 0;
// 是否在发送消息时自动追加换行符 \n 默认开启
static bool state_auto_newline_enabled = true;
// 接收数据时是否自动追加换行符 默认关闭
static bool state_rx_auto_newline_enabled = false;
// 是否在接收消息中显示 MAC 地址 默认不显示 MAC
static bool state_show_mac_in_rx = false;

// 最新通讯设备的 MAC 字符串缓存（用于 label_5）
static char latest_comm_device_mac[18] = "暂无"; // "[FF:FF:FF:FF:FF:FF]" 最长 17 字符 + '\0'

/**
 * @brief 将一条格式化好的 ESP-NOW 消息追加到环形显示缓冲区
 * @param msg 以 '\0' 结尾的完整消息
 */
void espnow_display_append_message(const EspNowMsg_t *msg)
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
    if (!espnow_display_buf_not_full)
    {
        // 计算读取指针的位置
        if (msg_len < ESPNOW_BUFFER_SIZE)
        {
            // 读取指针的位置始终比写指针多一位,所以直接位移相同的距离
            espnow_display_read_pos = (espnow_display_read_pos + msg_len) % (ESPNOW_BUFFER_SIZE + 1);

            // Serial.print("短消息，调整读取指针到位置: ");
            // Serial.println(espnow_display_read_pos);
        }
        // 如果消息填满了队列，那么需要使读指针位置-1
        else if (msg_len == ESPNOW_BUFFER_SIZE)
        {
            espnow_display_read_pos = (espnow_display_read_pos + ESPNOW_BUFFER_SIZE) % (ESPNOW_BUFFER_SIZE + 1);

            // Serial.print("长消息，调整读取指针到位置: ");
            // Serial.println(espnow_display_read_pos);
        }
    }

    // 开始复制消息到环形缓冲区
    for (uint16_t i = 0; i < msg_len; i++)
    {
        // 写入数据
        espnow_display_ringbuf[espnow_display_write_pos] = (msg->data[i] == '\0') ? ' ' : msg->data[i]; // 避免写入 \0

        // Serial.printf("'%c' : %d \n", msg->data[i], espnow_display_write_pos);

        // 移动写入指针 自动闭环 自动移到数据末尾
        espnow_display_write_pos = (espnow_display_write_pos + 1) % (ESPNOW_BUFFER_SIZE + 1);

        if (espnow_display_buf_not_full)
        {
            // 如果写指针遇到了读指针，说明缓冲区满了
            if (((espnow_display_write_pos + 1) % (ESPNOW_BUFFER_SIZE + 1)) == (espnow_display_read_pos % (ESPNOW_BUFFER_SIZE + 1)))
            {
                espnow_display_buf_not_full = 0; // 标记缓冲区已满

                // Serial.print("缓冲区已满，开始覆盖旧数据");

                // 将读取指针移动剩余未写入的数据长度
                espnow_display_read_pos = (espnow_display_write_pos + (msg_len - i)) % (ESPNOW_BUFFER_SIZE + 1);

                // Serial.print("调整读取指针到位置: ");
                // Serial.println(espnow_display_read_pos);
            }
        }
    }

    // 向数据末尾写入 '\0'
    espnow_display_ringbuf[espnow_display_write_pos] = '\0';

    // Serial.print("调整写入指针到位置: ");
    // Serial.print(espnow_display_write_pos);
    // Serial.println(" 并写入终止符 \\0");
}

/**
 * @brief 从环形显示缓冲区读取当前全部有效内容，写入到 dst 缓冲区（以 \0 结尾）
 * @param dst 目标缓冲区，大小必须 >= (ESPNOW_BUFFER_SIZE + 1)
 * @return 返回有效字符数（不包括结尾的 '\0'）
 */
size_t espnow_display_read_to_buffer(char dst[ESPNOW_BUFFER_SIZE + 1])
{
    uint16_t read_pos = espnow_display_read_pos;
    size_t i = 0;
    const uint16_t N = ESPNOW_BUFFER_SIZE + 1;

    for (; i < N; i++)
    {
        dst[i] = espnow_display_ringbuf[read_pos];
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
void espnow_display_update_label(void)
{
    char temp_display_buf[ESPNOW_BUFFER_SIZE + 1];
    size_t current_display_length = espnow_display_read_to_buffer(temp_display_buf);

    // 更新主消息显示
    lv_label_set_text(objects.ui_monitor_label_1, temp_display_buf);

    // 更新状态显示 已用/总容量
    char status_buf[32];
    snprintf(status_buf, sizeof(status_buf), "%d/%d", (int)current_display_length, (int)ESPNOW_BUFFER_SIZE);
    lv_label_set_text(objects.ui_monitor_label_2, status_buf);
}

// 决定是否接收串口信息（即：是否将 UART 接收到的数据追加到显示日志）
void lv_event_ui_monitor_checkbox_4(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_VALUE_CHANGED)
    {
        lv_obj_t *checkbox = lv_event_get_target(e);
        state_uart_rx_enabled = lv_obj_has_state(checkbox, LV_STATE_CHECKED);
    }
}

/**
 * @brief 控制接收消息中是否显示 MAC 地址
 */
void lv_event_ui_monitor_checkbox_8(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_VALUE_CHANGED)
    {
        lv_obj_t *checkbox = lv_event_get_target(e);
        state_show_mac_in_rx = lv_obj_has_state(checkbox, LV_STATE_CHECKED);
    }
}

/**
 * @brief 控制接收数据时是否自动追加换行符 \n
 */
void lv_event_ui_monitor_checkbox_7(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_VALUE_CHANGED)
    {
        lv_obj_t *checkbox = lv_event_get_target(e);
        state_rx_auto_newline_enabled = lv_obj_has_state(checkbox, LV_STATE_CHECKED);
    }
}

/**
 * @brief 控制是否在发送消息时自动添加换行符 \n
 */
void lv_event_ui_monitor_checkbox_6(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_VALUE_CHANGED)
    {
        lv_obj_t *checkbox = lv_event_get_target(e);
        state_auto_newline_enabled = lv_obj_has_state(checkbox, LV_STATE_CHECKED);
    }
}
// 决定是否将信息发送到串口（即：点击“发送”按钮时是否发到 UART）
void lv_event_ui_monitor_checkbox_5(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_VALUE_CHANGED)
    {
        lv_obj_t *checkbox = lv_event_get_target(e);
        state_uart_tx_enabled = lv_obj_has_state(checkbox, LV_STATE_CHECKED);
    }
}

/**
 * @brief 控制是否启用 ESP-NOW 数据监控（接收并显示）
 */
void lv_event_ui_monitor_button_9(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_VALUE_CHANGED)
    {
        lv_obj_t *checkbox = lv_event_get_target(e);
        state_espnow_monitor_enabled = lv_obj_has_state(checkbox, LV_STATE_CHECKED);

        // 更新 ui_monitor_img_1 图标
        if (state_espnow_monitor_enabled)
        {
            lv_img_set_src(objects.ui_monitor_img_1, &img_status_on_30x30); // 设置为“开”图标
        }
        else
        {
            lv_img_set_src(objects.ui_monitor_img_1, &img_status_off_30x30); // 设置为“关”图标
        }
    }
}

// 清除输入框显示
void lv_event_ui_monitor_button_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_CLICKED)
    {
        lv_textarea_set_text(objects.ui_monitor_textarea_1, "");
        lv_textarea_set_text(objects.ui_monitor_textarea_2, "");
    }
}

// 清除接收状态
void lv_event_ui_monitor_button_3(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_CLICKED)
    {
        // 重置读写指针
        espnow_display_read_pos = 0;
        espnow_display_write_pos = 0;
        // 清空整个环形缓冲区
        memset(espnow_display_ringbuf, 0, sizeof(espnow_display_ringbuf));
        // 重置缓冲区未满标志
        espnow_display_buf_not_full = 1;
        // 刷新显示
        espnow_display_update_label();
    }
}

// 发送输入框1 2内容
void lv_event_ui_monitor_button_4(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_CLICKED)
    {

        const char *input_text;
        // 判断是哪个按钮被点击，从而选择对应的输入框
        if (target == objects.ui_monitor_button_4)
        {
            // 发送按钮 4 → 输入框 1
            input_text = lv_textarea_get_text(objects.ui_monitor_textarea_1);
        }
        else if (target == objects.ui_monitor_button_1)
        {
            // 发送按钮 1 → 输入框 2
            input_text = lv_textarea_get_text(objects.ui_monitor_textarea_2);
        }

        size_t len = strlen(input_text);
        if (len == 0)
            return;

        // 构造 "sent-> ...\n" 消息
        char formatted_msg[ESPNOW_BUFFER_SIZE + 1]; // 足够容纳前缀+内容+'\n'+'\0'

        int written;

        if (state_auto_newline_enabled)
        {
            written = snprintf(formatted_msg, sizeof(formatted_msg), "%s\n", input_text);
        }
        else
        {
            written = snprintf(formatted_msg, sizeof(formatted_msg), "%s", input_text);
        }

        // 确保不会超限
        if (written <= 0 || written >= (int)sizeof(formatted_msg))
        {
            return;
        }

        // 发送到 ESP-NOW 发送队列
        EspNowTxMsg_t tx_msg;

        // 深度复制：确保不超过 ESPNOW_TX_BUFFER_SIZE
        size_t copy_len = (size_t)written;
        if (copy_len > ESPNOW_TX_BUFFER_SIZE)
        {
            copy_len = ESPNOW_TX_BUFFER_SIZE;
        }

        memcpy(tx_msg.data, formatted_msg, copy_len);
        tx_msg.data[copy_len] = '\0'; // 显式添加终止符

        // 非阻塞发送到队列（若队列满则丢弃）
        xQueueSend(espNowTxQueue, &tx_msg, 0);

        // 本地显示处理

        if (state_auto_newline_enabled)
        {
            written = snprintf(formatted_msg, sizeof(formatted_msg), "<< %s\n", input_text);
        }
        else
        {
            written = snprintf(formatted_msg, sizeof(formatted_msg), "<< %s", input_text);
        }

        // 安全检查
        if (written <= 0 || written >= (int)sizeof(formatted_msg))
        {
            return;
        }

        EspNowMsg_t local_msg;
        memcpy(local_msg.data, formatted_msg, written + 1); // 包含 '\0'

        // 直接追加到显示缓冲区
        espnow_display_append_message(&local_msg);
        espnow_display_update_label();

        // 发送到串口
        if (state_uart_tx_enabled)
        {
            if (state_auto_newline_enabled)
            {
                // 发送原文 + \r\n
                Serial.println(input_text);
            }
            else
            {
                // 仅发送原文
                Serial.write((const uint8_t *)input_text, len);
            }
        }
    }
}

void com_tools_espnow_init()
{
    // 使用全字库
    lv_obj_set_style_text_font(objects.ui_monitor_label_1, &ui_font_ui_font_16_chinese_all, LV_PART_MAIN | LV_STATE_DEFAULT);

    // 清除输入框显示
    lv_obj_add_event_cb(objects.ui_monitor_button_2, lv_event_ui_monitor_button_2, LV_EVENT_ALL, NULL);
    // 发送输入框1内容
    lv_obj_add_event_cb(objects.ui_monitor_button_4, lv_event_ui_monitor_button_4, LV_EVENT_ALL, NULL);
    // 发送输入框2内容
    lv_obj_add_event_cb(objects.ui_monitor_button_1, lv_event_ui_monitor_button_4, LV_EVENT_ALL, NULL);
    // 清除接收 label 内容
    lv_obj_add_event_cb(objects.ui_monitor_button_3, lv_event_ui_monitor_button_3, LV_EVENT_ALL, NULL);

    // 是否接收串口信息复选框
    lv_obj_add_event_cb(objects.ui_monitor_checkbox_4, lv_event_ui_monitor_checkbox_4, LV_EVENT_VALUE_CHANGED, NULL);

    // 是否发送到串口复选框
    lv_obj_add_event_cb(objects.ui_monitor_checkbox_5, lv_event_ui_monitor_checkbox_5, LV_EVENT_VALUE_CHANGED, NULL);

    // ESP-NOW 监控开关
    lv_obj_add_event_cb(objects.ui_monitor_button_9, lv_event_ui_monitor_button_9, LV_EVENT_VALUE_CHANGED, NULL);

    // 自动添加换行复选框
    lv_obj_add_event_cb(objects.ui_monitor_checkbox_6, lv_event_ui_monitor_checkbox_6, LV_EVENT_VALUE_CHANGED, NULL);
    // 默认选中
    lv_obj_add_state(objects.ui_monitor_checkbox_6, LV_STATE_CHECKED);

    // 接收数据时自动添加换行复选框
    lv_obj_add_event_cb(objects.ui_monitor_checkbox_7, lv_event_ui_monitor_checkbox_7, LV_EVENT_VALUE_CHANGED, NULL);

    // 显示 MAC 地址复选框
    lv_obj_add_event_cb(objects.ui_monitor_checkbox_8, lv_event_ui_monitor_checkbox_8, LV_EVENT_VALUE_CHANGED, NULL);
    // 初始化显示内容
    espnow_display_update_label();
}

void com_tools_espnow_loop()
{
    // 处理接收队列中的 ESP-NOW 消息
    EspNowMsg_t msg;
    if (xQueueReceive(espNowRxQueue, &msg, 0) == pdTRUE)
    {
        const char *raw_data = msg.data;
        uint16_t raw_len = strlen(raw_data);


        // ==============================
        // 1. 无论是否启用监控，都更新“最新通讯设备”标签
        // ==============================
        uint8_t has_mac = false;
        char mac_without_brackets[18] = "暂无"; // 默认显示的字符

        if (raw_len >= 18 && raw_data[0] == '[')
        {
            const char *bracket_end = strchr(raw_data, ']');
            if (bracket_end != NULL)
            {
                uint32_t mac_part_len = bracket_end - raw_data - 1; // 找出[]中间的字符长度，长度为17
                if (mac_part_len <= 17 && mac_part_len > 0)
                {
                    // 安全复制中间部分，如 "A1:B2:C3:D4:E5:F6"
                    memcpy(mac_without_brackets, raw_data + 1, mac_part_len);
                    mac_without_brackets[mac_part_len] = '\0';
                    has_mac = true;
                }
            }
        }

        // 更新 label_5
        char label_text[64];
        snprintf(label_text, sizeof(label_text), "最新通讯设备: %s", mac_without_brackets);
        lv_label_set_text(objects.ui_monitor_label_5, label_text);

        // 如果未启用监控，不再处理日志显示
        if (!state_espnow_monitor_enabled)
        {
            return;
        }

        // 构造显示消息
        const char *payload_start = raw_data;
        uint16_t payload_len = raw_len;

        // 仅当存在 MAC 且用户选择隐藏时，才跳过 [MAC] 部分
        if (has_mac && !state_show_mac_in_rx)
        {
            payload_start = strchr(raw_data, ']') + 1; // 从 ] 后面开始
            payload_len = raw_len - (payload_start - raw_data);
            if (payload_len > raw_len)
                payload_len = 0; // 安全兜底（理论上不会触发）
        }

        // 构造最终显示消息：">> " + payload + (可选 \n)
        char display_msg[ESPNOW_BUFFER_SIZE + 1];
        int written;

        if (state_rx_auto_newline_enabled)
        {
            written = snprintf(display_msg, sizeof(display_msg), ">> %.*s\n",
                               (int)payload_len, payload_start);
        }
        else
        {
            written = snprintf(display_msg, sizeof(display_msg), ">> %.*s",
                               (int)payload_len, payload_start);
        }

        if (written <= 0 || written >= (int)sizeof(display_msg))
        {
            return;
        }

        EspNowMsg_t formatted_msg;
        memcpy(formatted_msg.data, display_msg, written + 1); // 包含 '\0'
        espnow_display_append_message(&formatted_msg);
        espnow_display_update_label();
    }
}