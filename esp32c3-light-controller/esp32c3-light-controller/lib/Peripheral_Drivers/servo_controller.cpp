#include "peripheral_manager.h"

//====================|舵机控制定义|====================//
#define SERVO_PIN 19         // 舵机控制引脚
#define SERVO_CHANNEL 0      // LEDC通道0
#define SERVO_FREQ 50        // 50Hz频率
#define SERVO_RESOLUTION 14  // 14位分辨率
#define SERVO_PULSE_MIN 500  // 0.5ms - 0度
#define SERVO_PULSE_MAX 2500 // 2.5ms - 180度
#define SERVO_PERIOD 20000   // 20ms周期
#define SERVO_DELAY_MS 300   // 舵机动作延时时间(ms)，在开关灯操作之后会等待此时间再回中点

// 舵机角度范围定义
#define SERVO_MIN_ANGLE 0   // 最小角度
#define SERVO_MAX_ANGLE 180 // 最大角度

//====================|全局变量|====================//
bool servo_initialized = false;
servo_status_t g_servo_status = {0, 90, false}; // 默认不反转，当前角度90度，未初始化

//====================|舵机控制函数实现|====================//

/**
 * @brief 初始化舵机控制
 * @return bool 初始化是否成功
 */
bool servo_init()
{
    if (servo_initialized)
    {
        Serial.println("[舵机] 已经初始化过了");
        return true;
    }

    Serial.println("[舵机] 开始初始化...");

    // 配置LEDC PWM
    ledcSetup(SERVO_CHANNEL, SERVO_FREQ, SERVO_RESOLUTION);
    ledcAttachPin(SERVO_PIN, SERVO_CHANNEL);

    servo_initialized = true;
    g_servo_status.is_initialized = true;

    // 初始化为90度中点位置
    servo_set_angle(SERVO_ANGLE_90);
    Serial.println("[舵机] 舵机连接成功，初始化为90度中点");
    Serial.println("[舵机] 初始化完成");
    // 关闭舵机输出
    servo_set_angle(SERVO_OFF);

    return true;
}

/**
 * @brief 设置舵机角度
 * @param angle 目标角度枚举
 */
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
        ledcWrite(SERVO_CHANNEL, 0);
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
    ledcWrite(SERVO_CHANNEL, duty);
    g_servo_status.current_angle = target_angle;
    Serial.printf("[舵机] 设置角度: %d度, 脉冲宽度: %dμs\n", target_angle, pulse_width);
}

/**
 * @brief 控制舵机开关灯(模拟按压)
 * @param cmd 灯光控制命令
 */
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

    servo_set_angle(SERVO_OFF); // 关闭舵机输出

    Serial.println("[舵机] 开关灯操作完成");
}