#include "display.h"     // 显示模块聚合头文件
#include "display_api.h" // 显示模块对外接口头文件

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

// 日志标签
#define LOG_TAG "ControlPanelTank"

#if ENABLE_LOG_INFO
#define LOG_INFO(fmt, ...) SF_Log_Info(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(fmt, ...) \
    do                     \
    {                      \
    } while (0)
#endif

#if ENABLE_LOG_WARN
#define LOG_WARN(fmt, ...) SF_Log_Warn(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(fmt, ...) \
    do                     \
    {                      \
    } while (0)
#endif

#if ENABLE_LOG_ERROR
#define LOG_ERROR(fmt, ...) SF_Log_Error(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_ERROR(fmt, ...) \
    do                      \
    {                       \
    } while (0)
#endif

#if ENABLE_LOG_DEBUG
#define LOG_DEBUG(fmt, ...) SF_Log_Debug(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(fmt, ...) \
    do                      \
    {                       \
    } while (0)
#endif

/*
坦克车Lora连接到串口1 4->TX 5->RX
控制协议
0 校验和 = (右方向 + 右速度 + 左方向 + 左速度) & 0xFF(整形提升时取低8位)
1 右电机速度 0-255
2 左电机方向 0-255
电机控制方向
储存在两个速度变量的最后一位
例如
0000 0001 最低位1代表前进
0000 0000 最低位0代表后退

*/

#define TANK_HANDLE_INTERVAL_MS 800 // Lora控制信息发送频率（毫秒）
#define TANK_PROTOCOL_LEN 3         // // 通讯协议长度: 校验和(1) + 右电机字节(1) + 左电机字节(1)
#define TANK_IDLE_TIMEOUT_MS 2000   // 无操作待机超时时间（毫秒），超时后停止发送

#define TANK_SLIDER_MIN -1000           // 滑块最小值（后退/左转最大）
#define TANK_SLIDER_MAX 1000            // 滑块最大值（前进/右转最大）
#define TANK_DEADZONE_LOW -150          // 死区下限，在此范围内视为0
#define TANK_DEADZONE_HIGH 150          // 死区上限，在此范围内视为0
#define TANK_STEERING_DEADZONE_LOW -150 // 转向死区下限
#define TANK_STEERING_DEADZONE_HIGH 150 // 转向死区上限

// 控制结构体
typedef struct
{
    uint8_t right_dir;        // 右电机方向 0后退 1前进
    uint8_t right_speed;      // 右电机速度 0-255
    uint8_t left_dir;         // 左电机方向 0后退 1前进
    uint8_t left_speed;       // 左电机速度 0-255
    bool control_updated;     // 控制信息更新标志（滑条值改变时置1）
    int16_t speed_slider_val; // 速度滑块值（范围 -1000 ~ 1000）
    int16_t dir_slider_val;   // 方向滑块值（范围 -1000 ~ 1000）
    bool keep_data;           // 保持数据标志（自锁模式 = true）
    bool speed_released;      // 速度滑块释放标志
    bool dir_released;        // 方向滑块释放标志
} TankControl_t;

// 全局控制变量
static TankControl_t gank_ctrl = {
    .right_dir = 0,
    .right_speed = 0,
    .left_dir = 0,
    .left_speed = 0,
    .control_updated = false,
    .speed_slider_val = 0,
    .dir_slider_val = 0,
    .keep_data = false //
};

/**
 * @brief 根据速度滑块和方向滑块的值，计算左右电机的最终控制量
 * @note 控制规则（基于死区设定）：
 *       1. 速度死区范围 [TANK_DEADZONE_LOW, TANK_DEADZONE_HIGH]，默认 -150 ~ 150
 *       2. 方向死区范围 [TANK_STEERING_DEADZONE_LOW, TANK_STEERING_DEADZONE_HIGH]，默认 -150 ~ 150
 *       3. 速度在死区内 + 方向在死区外 → 原地旋转（左轮=+方向值，右轮=-方向值）
 *       4. 速度在死区外 + 方向在死区内 → 直线行驶（左右轮速度相同）
 *       5. 速度在死区外 + 方向在死区外 → 差速转向（左轮=速度+方向，右轮=速度-方向）
 *       6. 转向时若某轮因方向值导致旋转方向与速度相反，则将该轮置0
 *       7. 最终映射到 0~255 速度值 + 方向位（最低位）
 */
void calculate_tank_control(void)
{
    int32_t left_raw, right_raw;              // 左右速度
    int16_t spd = gank_ctrl.speed_slider_val; // 速度滑块值
    int16_t dir = gank_ctrl.dir_slider_val;   // 方向滑块值

    // 速度在死区范围内（视为0）且方向不在死区范围内，原地旋转
    if (spd >= TANK_DEADZONE_LOW && spd <= TANK_DEADZONE_HIGH &&
        (dir < TANK_STEERING_DEADZONE_LOW || dir > TANK_STEERING_DEADZONE_HIGH))
    {
        // 原地旋转：方向值超出死区部分进行平方映射，使小角度旋转更平缓
        int16_t dir_abs = abs(dir);
        // 超出死区的量（范围 0 ~ TANK_SLIDER_MAX - TANK_STEERING_DEADZONE_HIGH）
        int16_t exceed = dir_abs - TANK_STEERING_DEADZONE_HIGH;
        if (exceed < 0)
            exceed = 0;

        // 平方映射：exceed^2 / (TANK_SLIDER_MAX - TANK_STEERING_DEADZONE_HIGH) 得到 0~范围，再乘以系数使最大值达到 TANK_SLIDER_MAX
        // 最终映射范围 0 ~ TANK_SLIDER_MAX
        int32_t max_exceed = TANK_SLIDER_MAX - TANK_STEERING_DEADZONE_HIGH;
        int32_t mapped_abs = (int32_t)exceed * exceed * TANK_SLIDER_MAX / (max_exceed * max_exceed);
        if (mapped_abs > TANK_SLIDER_MAX)
            mapped_abs = TANK_SLIDER_MAX;

        // 还原符号
        int16_t mapped_dir = (dir > 0) ? (int16_t)mapped_abs : -(int16_t)mapped_abs;

        left_raw = mapped_dir;
        right_raw = -mapped_dir;
    }
    // 速度不在死区范围内，方向在死区范围内，视为直行（速度进行平方映射）
    else if ((spd < TANK_DEADZONE_LOW || spd > TANK_DEADZONE_HIGH) &&
             (dir >= TANK_STEERING_DEADZONE_LOW && dir <= TANK_STEERING_DEADZONE_HIGH))
    {
        // 速度绝对值
        int16_t spd_abs = abs(spd);
        // 超出死区的量（范围 0 ~ TANK_SLIDER_MAX - TANK_DEADZONE_HIGH）
        int16_t exceed = spd_abs - TANK_DEADZONE_HIGH;
        if (exceed < 0)
            exceed = 0;

        // 平方映射：exceed^2 * TANK_SLIDER_MAX / (max_exceed^2)
        int32_t max_exceed = TANK_SLIDER_MAX - TANK_DEADZONE_HIGH;
        int32_t mapped_abs = (int32_t)exceed * exceed * TANK_SLIDER_MAX / (max_exceed * max_exceed);
        if (mapped_abs > TANK_SLIDER_MAX)
            mapped_abs = TANK_SLIDER_MAX;

        // 还原符号
        int16_t mapped_spd = (spd > 0) ? (int16_t)mapped_abs : -(int16_t)mapped_abs;

        left_raw = mapped_spd;
        right_raw = mapped_spd;
    }
    // 速度不在死区，方向也不在死区 → 差速转向（百分比衰减模式 + 速度指数映射）
    else if ((spd < TANK_DEADZONE_LOW || spd > TANK_DEADZONE_HIGH) &&
             (dir < TANK_STEERING_DEADZONE_LOW || dir > TANK_STEERING_DEADZONE_HIGH))
    {
        // ===== 速度指数映射（平方映射，先慢后快）=====
        int16_t spd_abs = abs(spd);
        int16_t exceed_spd = spd_abs - TANK_DEADZONE_HIGH;
        if (exceed_spd < 0)
            exceed_spd = 0;
        int32_t max_exceed_spd = TANK_SLIDER_MAX - TANK_DEADZONE_HIGH; // 850
        int32_t mapped_abs_spd = (int32_t)exceed_spd * exceed_spd * TANK_SLIDER_MAX / (max_exceed_spd * max_exceed_spd);
        if (mapped_abs_spd > TANK_SLIDER_MAX)
            mapped_abs_spd = TANK_SLIDER_MAX;
        int16_t mapped_spd = (spd > 0) ? (int16_t)mapped_abs_spd : -(int16_t)mapped_abs_spd;
        // ============================================

        // 计算转向百分比：方向绝对值从死区边界(150)到1000映射为0~1（可保持线性或也做平方）
        float percent = (float)(abs(dir) - TANK_STEERING_DEADZONE_HIGH) / (TANK_SLIDER_MAX - TANK_STEERING_DEADZONE_HIGH);
        if (percent < 0.0f)
            percent = 0.0f;
        if (percent > 1.0f)
            percent = 1.0f;

        if (dir > 0) // 右转：右侧为内侧（减速），左侧不变
        {
            left_raw = mapped_spd;
            right_raw = (int32_t)(mapped_spd * (1.0f - percent));
        }
        else // 左转：左侧为内侧（减速），右侧不变
        {
            left_raw = (int32_t)(mapped_spd * (1.0f - percent));
            right_raw = mapped_spd;
        }
    }
    // 速度与方向均在死区内，坦克停止
    else
    {
        left_raw = 0;
        right_raw = 0;
    }

    // 限制范围 -1000 ~ 1000（避免溢出）
    if (left_raw > 1000)
        left_raw = 1000;
    if (left_raw < -1000)
        left_raw = -1000;
    if (right_raw > 1000)
        right_raw = 1000;
    if (right_raw < -1000)
        right_raw = -1000;

    // 映射到 0~255 速度值和方向
    uint8_t left_speed_abs = (uint8_t)map(abs(left_raw), 0, 1000, 0, 255);
    uint8_t right_speed_abs = (uint8_t)map(abs(right_raw), 0, 1000, 0, 255);

    gank_ctrl.left_dir = (left_raw > 0) ? 1 : 0;
    gank_ctrl.left_speed = left_speed_abs;
    gank_ctrl.right_dir = (right_raw > 0) ? 1 : 0;
    gank_ctrl.right_speed = right_speed_abs;
}

/**
 * @brief 执行坦克停止操作（将两个滑块置0，但不设置control_updated标志）
 * @note 只负责清零结构体滑块值和UI滑块位置，不修改control_updated标志
 */
void stop_tank(void)
{
    // 将结构体中的滑块值归零
    gank_ctrl.speed_slider_val = 0;
    gank_ctrl.dir_slider_val = 0;

    // 将UI上的两个滑块位置也归零（会触发 VALUE_CHANGED 事件，进而调用 calculate_tank_control）
    lv_slider_set_value(objects.ui_slider_tank_1, 0, LV_ANIM_OFF);
    lv_slider_set_value(objects.ui_slider_tank_2, 0, LV_ANIM_OFF);
}

/**
 * @brief 发送坦克控制命令到Lora模块（3字节紧凑协议）
 * @param ctrl 坦克控制结构体指针
 * @param len 协议长度(必须等于TANK_PROTOCOL_LEN)
 * @note 协议格式:
 *       字节0: 校验和 = (右字节 + 左字节) & 0xFF
 *       字节1: 右电机字节 (bit7~bit1为速度，bit0为方向)
 *       字节2: 左电机字节 (bit7~bit1为速度，bit0为方向)
 */
void control_panel_tank_send(TankControl_t *ctrl, uint8_t len)
{
    // 校验协议长度
    if (len != TANK_PROTOCOL_LEN)
    {
        return;
    }

    uint8_t packet[TANK_PROTOCOL_LEN];

    // 将方向信息嵌入速度值的最低位
    uint8_t right_byte = (ctrl->right_speed & 0xFE) | (ctrl->right_dir & 0x01);
    uint8_t left_byte = (ctrl->left_speed & 0xFE) | (ctrl->left_dir & 0x01);

    // 计算校验和
    packet[0] = (right_byte + left_byte) & 0xFF;
    packet[1] = right_byte;
    packet[2] = left_byte;

    // 发送固定长度的数据到串口1
    Serial1.write(packet, TANK_PROTOCOL_LEN);
}
/**
 * @brief 读取两个滑条的当前值并赋值给结构体
 * @note 不触发计算和发送，仅更新结构体中的滑块值
 */
void read_sliders_value(void)
{
    // 读取速度滑块的值并赋值给结构体
    int16_t speed_val = lv_slider_get_value(objects.ui_slider_tank_1);
    gank_ctrl.speed_slider_val = speed_val;

    // 读取方向滑块的值并赋值给结构体
    int16_t dir_val = lv_slider_get_value(objects.ui_slider_tank_2);
    gank_ctrl.dir_slider_val = dir_val;
}
/**
 * @brief 控制面板坦克周期处理函数（10ms调用一次）
 * @note 负责检测控制信息更新并发送到Lora模块
 */
void control_panel_tank_handle(void)
{
    static bool stop_sent = false; // 停止命令发送标记

    // 如果控制信息有更新，则立即发送
    if (gank_ctrl.control_updated)
    {
        read_sliders_value();                                   // 读取值
        calculate_tank_control();                               // 计算控制信息
        control_panel_tank_send(&gank_ctrl, TANK_PROTOCOL_LEN); // 发送控制信息

        LOG_INFO("坦克控制: 右轮方向=%d, 右轮速度=%d, 左轮方向=%d, 左轮速度=%d",
                 gank_ctrl.right_dir, gank_ctrl.right_speed,
                 gank_ctrl.left_dir, gank_ctrl.left_speed);

        gank_ctrl.control_updated = false; // 清除更新标志
    }

    // 只有当滑块释放时并且处在非自锁模式下，才将停止标记置1，并清除两个滑块的释放标记
    if (!gank_ctrl.keep_data && (gank_ctrl.speed_released || gank_ctrl.dir_released))
    {
        stop_sent = true;                 // 发送停止命令
        gank_ctrl.speed_released = false; // 清除速度滑块释放标记
        gank_ctrl.dir_released = false;   // 清除方向滑块释放标记
    }
    // 发送停止命令
    if (stop_sent)
    {
        stop_tank();                                            // 执行停止操作
        calculate_tank_control();                               // 计算控制信息（此时左右速度均为0）
        control_panel_tank_send(&gank_ctrl, TANK_PROTOCOL_LEN); // 发送停止命令

        LOG_INFO("无操作，发送停止命令");

        stop_sent = false;
    }
}

// ========== UI 事件回调函数 ==========

/**
 * @brief 速度滑块事件回调（处理值变化和释放事件）
 */
static void slider_speed_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *slider = lv_event_get_target(e);

    if (code == LV_EVENT_VALUE_CHANGED)
    {
        gank_ctrl.control_updated = true; // 标记有更新，启动循环发送
    }
    else if (code == LV_EVENT_RELEASED)
    {
        gank_ctrl.speed_released = true; // 标记速度滑块已释放
        LOG_INFO("速度滑块已释放");
    }
}

/**
 * @brief 方向滑块事件回调（处理值变化和释放事件）
 */
static void slider_dir_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *slider = lv_event_get_target(e);

    if (code == LV_EVENT_VALUE_CHANGED)
    {
        gank_ctrl.control_updated = true; // 标记有更新，启动循环发送
    }
    else if (code == LV_EVENT_RELEASED)
    {
        gank_ctrl.dir_released = true; // 标记方向滑块已释放
        LOG_INFO("方向滑块已释放");
    }
}

/**
 * @brief 开关按钮事件回调（自由/自锁切换）
 */
static void btn_lock_event_handler(lv_event_t *e)
{
    lv_obj_t *btn = lv_event_get_target(e);
    lv_obj_t *label = objects.ui_label_tank_2;

    bool state = lv_obj_has_state(btn, LV_STATE_CHECKED); // 假设按钮可切换
    gank_ctrl.keep_data = state;

    if (state)
    {
        lv_label_set_text(label, "自锁");
    }
    else
    {
        lv_label_set_text(label, "自由");
    }
}

/**
 * @brief 停止按钮事件回调（将两个滑块置0，并立即发送停止命令）
 */
static void btn_stop_event_handler(lv_event_t *e)
{
    stop_tank();                      // 执行停止操作
    gank_ctrl.control_updated = true; // 标记有更新，启动循环发送
    LOG_INFO("坦克停止");
}

void control_panel_tank_init()
{
    // 绑定速度滑块事件
    lv_obj_add_event_cb(objects.ui_slider_tank_1, slider_speed_event_handler, LV_EVENT_ALL, NULL);
    // 绑定方向滑块事件
    lv_obj_add_event_cb(objects.ui_slider_tank_2, slider_dir_event_handler, LV_EVENT_ALL, NULL);
    // 自锁切换按键
    lv_obj_add_event_cb(objects.ui_btn_tank_2, btn_lock_event_handler, LV_EVENT_VALUE_CHANGED, NULL);
    // 停止按钮
    lv_obj_add_event_cb(objects.ui_btn_tank_1, btn_stop_event_handler, LV_EVENT_CLICKED, NULL);
}

void control_panel_tank_loop(void)
{
    static uint32_t handleTimer = 0; // 处理定时器

    // 每隔TANK_HANDLE_INTERVAL_MS运行一次周期处理函数
    if ((uint32_t)(millis() - handleTimer) >= TANK_HANDLE_INTERVAL_MS)
    {
        handleTimer = millis();
        control_panel_tank_handle();
    }
}
