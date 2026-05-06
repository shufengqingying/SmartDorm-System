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

#endif // PERIPHERAL_API_H