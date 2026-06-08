#include "peripheral.h"
#include "peripheral_api.h"

#include "driver/ledc.h" // ESP-IDF LEDC 驱动头文件

bool servo_initialized = false; // 舵机初始化状态标志
servo_status_t g_servo_status = {
    .invert_direction = 0,
    .current_angle = 90,
    .is_initialized = false}; // 默认不反转，当前角度90度，未初始化

void servo_set_angle(servo_angle_t angle)
{
    if (!servo_initialized)
    {
        Serial.println("[舵机] 错误: 舵机未初始化，请先调用servo_init()");
        return;
    }

    // 检查是否为关闭命令
    if (angle == SERVO_OFF)
    {
        ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
        ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
        Serial.println("[舵机] 关闭舵机输出");
        return;
    }

    // 限制角度范围
    uint16_t target_angle;
    if (angle < SERVO_MIN_ANGLE)
    {
        target_angle = SERVO_MIN_ANGLE;
    }
    else if (angle > SERVO_MAX_ANGLE)
    {
        target_angle = SERVO_MAX_ANGLE;
    }
    else
    {
        target_angle = angle;
    }

    // 计算脉冲宽度和占空比
    uint32_t pulse_width = map(target_angle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE, SERVO_PULSE_MIN, SERVO_PULSE_MAX);
    uint32_t max_duty = (1 << SERVO_RESOLUTION) - 1;
    uint32_t duty = (pulse_width * max_duty) / SERVO_PERIOD;

    // 设置舵机角度
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);

    g_servo_status.current_angle = target_angle;
    Serial.printf("[舵机] 设置角度: %d度, 脉冲宽度: %luμs\n", target_angle, pulse_width);
}

void servo_control_light(light_control_cmd_t cmd)
{
    if (!servo_initialized)
    {
        Serial.println("[舵机] 错误: 舵机未初始化，请先调用servo_init()");
        return;
    }

    Serial.printf("[舵机] 执行开关灯操作，命令: %s\n", cmd == LIGHT_CMD_TURN_ON ? "开灯" : "关灯");

    // 根据反转设置确定目标角度
    servo_angle_t target_angle;
    if (g_servo_status.invert_direction == 0)
    {
        // 正常方向：开灯=180度，关灯=0度
        target_angle = (cmd == LIGHT_CMD_TURN_ON) ? SERVO_ANGLE_180 : SERVO_ANGLE_0;
    }
    else
    {
        // 反转方向：开灯=0度，关灯=180度
        target_angle = (cmd == LIGHT_CMD_TURN_ON) ? SERVO_ANGLE_0 : SERVO_ANGLE_180;
    }

    // 执行开关灯动作序列
    servo_set_angle(target_angle); // 转到目标角度
    delay(SERVO_DELAY_MS);         // 保持一段时间

    servo_set_angle(SERVO_ANGLE_90); // 转回中间位置
    delay(SERVO_DELAY_MS);           // 保持一段时间

    // 关闭舵机输出
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);

    Serial.println("[舵机] 开关灯操作完成");
}

bool servo_init()
{
    if (servo_initialized)
    {
        Serial.println("[舵机] 已经初始化过了");
        return true;
    }

    Serial.println("[舵机] 开始初始化...");

    // 配置LEDC定时器
    ledc_timer_config_t timer_conf = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = (ledc_timer_bit_t)SERVO_RESOLUTION,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = SERVO_FREQ,
        .clk_cfg = LEDC_AUTO_CLK};
    esp_err_t err = ledc_timer_config(&timer_conf);
    if (err != ESP_OK)
    {
        Serial.printf("[舵机] 定时器配置失败: %d\n", err);
        return false;
    }

    // 配置LEDC通道
    ledc_channel_config_t channel_conf = {
        .gpio_num = SERVO_PIN,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0};
    err = ledc_channel_config(&channel_conf);
    if (err != ESP_OK)
    {
        Serial.printf("[舵机] 通道配置失败: %d\n", err);
        return false;
    }

    servo_initialized = true;
    g_servo_status.is_initialized = true;

    // 初始化为90度中点位置
    servo_set_angle(SERVO_ANGLE_90);
    Serial.println("[舵机] 舵机连接成功，初始化为90度中点");
    Serial.println("[舵机] 初始化完成");

    // 关闭舵机输出
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);

    return true;
}
