#ifndef PERIPHERAL_API_H
#define PERIPHERAL_API_H

#define DEFAULT_PIN_STATE 0 // 开机默认引脚电平
#define PWM_MAX_VALUE 1023  // PWM最大值限制

// 按键引脚定义
#define BUTTON_PIN 0

// 通道引脚定义
#define CHANNEL1_PIN 4
#define CHANNEL2_PIN 5
#define CHANNEL3_PIN 6
#define CHANNEL4_PIN 7

// 全开和全关定义
#define CHANNELS_ALL_ON PWM_MAX_VALUE
#define CHANNELS_ALL_OFF 0

/**
 * @brief PWM通道状态结构体
 *
 * 用于存储四路PWM通道的当前输出值，便于统一管理和查询各通道状态。
 */
typedef struct
{
    uint16_t channel1; // 通道1的PWM值
    uint16_t channel2; // 通道2的PWM值
    uint16_t channel3; // 通道3的PWM值
    uint16_t channel4; // 通道4的PWM值
} PWM_Channels_t;
extern PWM_Channels_t pwmChannels;

/**
 * @brief 控制指定通道的PWM输出
 *
 * @param channel 通道号: 1~4
 * @param value PWM值: 0~1023 (0=全关, 1023=全开)
 */
extern void setChannelPWM(uint8_t channel, uint16_t value);

//==========|舵机相关接口|==========

#define SERVO_PIN 19         // 舵机控制引脚
#define SERVO_FREQ 50        // 50Hz频率
#define SERVO_RESOLUTION 14  // 14位分辨率
#define SERVO_PULSE_MIN 500  // 0.5ms - 0度
#define SERVO_PULSE_MAX 2500 // 2.5ms - 180度
#define SERVO_PERIOD 20000   // 20ms周期
#define SERVO_DELAY_MS 300   // 舵机动作延时时间(ms)，在开关灯操作之后会等待此时间再回中点

// 舵机角度范围定义
#define SERVO_MIN_ANGLE 0   // 最小角度
#define SERVO_MAX_ANGLE 180 // 最大角度

/**
 * @brief 舵机状态结构体
 */
typedef struct
{
    uint8_t invert_direction; // 方向反转：0=正常，1=反转
    uint16_t current_angle;   // 当前角度
    bool is_initialized;      // 是否已初始化
} servo_status_t;

extern servo_status_t g_servo_status;
extern bool servo_initialized; // 舵机初始化状态标志

/**
 * @brief 舵机角度枚举定义
 */
typedef enum
{
    SERVO_ANGLE_0 = 0,
    SERVO_ANGLE_45 = 45,
    SERVO_ANGLE_90 = 90,
    SERVO_ANGLE_135 = 135,
    SERVO_ANGLE_180 = 180,
    SERVO_OFF = -1
} servo_angle_t;

/**
 * @brief 设置舵机角度
 */
typedef enum
{
    LIGHT_CMD_TURN_ON = 0,
    LIGHT_CMD_TURN_OFF = 1
} light_control_cmd_t;

/**
 * @brief 控制舵机开关灯(模拟按压)
 * @param cmd 灯光控制命令
 * @note 需要确保 light_control_cmd_t 类型已在头文件中定义或包含相应的头文件
 */
extern void servo_control_light(light_control_cmd_t cmd);
/**
 * @brief 设置舵机角度
 * @param angle 目标角度枚举
 */
extern void servo_set_angle(servo_angle_t angle);

//==========|温湿度传感器相关接口|==========
/**
 * @brief 查询SHT40温度值
 * @param temperature 温度值指针，成功时写入温度值
 * @return sensor_status_t 错误枚举
 */
extern sensor_status_t sht40_get_temperature(float *temperature);
/**
 * @brief 查询SHT40湿度值
 * @param humidity 湿度值指针，成功时写入湿度值
 * @return sensor_status_t 错误枚举
 */
extern sensor_status_t sht40_get_humidity(float *humidity);
/**
 * @brief 更新SHT40传感器数据到结构体
 * @note 该函数可被外部主动调用以立即更新传感器数据，也可由内部定时器自动周期调用，确保温湿度数据保持最新。
 * @return sensor_status_t 错误枚举
 */
extern sensor_status_t sht40_update_data();

//==========|BH1750传感器相关接口|==========
/**
 * @brief 更新BH1750传感器数据到结构体
 * @note 该函数可被外部主动调用以立即更新传感器数据，也可由内部定时器自动周期调用，确保光照数据保持最新。
 * @return sensor_status_t 错误枚举
 */
extern sensor_status_t bh1750_update_data();
/**
 * @brief 查询BH1750光照强度
 * @param light_level 光照强度指针，成功时写入光照强度值
 * @return sensor_status_t 错误枚举
 */
extern sensor_status_t bh1750_get_light_level(float *light_level);




#endif // PERIPHERAL_API_H