#include "network.h"     // 网络模块聚合头文件
#include "network_api.h" // 网络模块内部 API 头文件

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

// 日志标签
#define LOG_TAG "ControlSender"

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

// 灯控模块控制指令字符串
static const char *LIGHT_CONTROL_ON = "{\"light_control_command\":{\"light\":\"on\"}}";
static const char *LIGHT_CONTROL_OFF = "{\"light_control_command\":{\"light\":\"off\"}}";

/**
 * @brief 控制单路灯光开关模块
 * @param turn_on true=开灯, false=关灯
 * @return true 发送成功, false 发送失败
 */
bool control_light_box(bool turn_on)
{
    const char *command = turn_on ? LIGHT_CONTROL_ON : LIGHT_CONTROL_OFF;

    LOG_INFO("发送灯光控制指令: %s", turn_on ? "开灯" : "关灯");
    LOG_DEBUG("指令内容: %s", command);

    SF_HeartLink_Error sendResult = heartLink.sendToDeviceType(DEVICE_TYPE_LIGHT_BOX, command);

    switch (sendResult)
    {
    case SF_HEARTLINK_ERROR_SEND_SUCCESS:
        LOG_INFO("灯光控制指令发送成功");
        return true;

    case SF_HEARTLINK_ERROR_SEND_FAIL:
        LOG_ERROR("灯光控制指令发送失败");
        return false;

    case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
        LOG_WARN("未找到 light_box 设备");
        return false;

    case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
        LOG_WARN("light_box 设备不活跃");
        return false;

    case SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET:
        LOG_ERROR("传输回调函数未设置");
        return false;

    default:
        LOG_ERROR("未知错误码: %d", sendResult);
        return false;
    }
}

// 四路电源模块控制指令字符串
static const char *QUAD_POWER_ON = "{\"power\":{\"ch0\":\"1023\",\"ch1\":\"1023\",\"ch2\":\"1023\",\"ch3\":\"1023\"}}";
static const char *QUAD_POWER_OFF = "{\"power\":{\"ch0\":\"0000\",\"ch1\":\"0000\",\"ch2\":\"0000\",\"ch3\":\"0000\"}}";

bool control_quad_power(bool turn_on)
{
    const char *command = turn_on ? QUAD_POWER_ON : QUAD_POWER_OFF;

    LOG_INFO("发送四路电源控制指令: %s", turn_on ? "全开" : "全关");

    SF_HeartLink_Error sendResult = heartLink.sendToDeviceType(DEVICE_TYPE_QUAD_POWER_BOX, command);

    switch (sendResult)
    {
    case SF_HEARTLINK_ERROR_SEND_SUCCESS:
        LOG_INFO("四路电源控制指令发送成功");
        return true;

    case SF_HEARTLINK_ERROR_SEND_FAIL:
        LOG_ERROR("四路电源控制指令发送失败");
        return false;

    case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
        LOG_WARN("未找到 quad_power_box 设备");
        return false;

    case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
        LOG_WARN("quad_power_box 设备不活跃");
        return false;

    case SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET:
        LOG_ERROR("传输回调函数未设置");
        return false;

    default:
        LOG_ERROR("未知错误码: %d", sendResult);
        return false;
    }
}

/**
 * @brief 初始化控制发送模块
 */
void control_sender_init(void)
{
    LOG_INFO("ControlSender 模块初始化完成");
}

/**
 * @brief 控制发送模块循环处理
 */
void control_sender_loop(void)
{
    // 本模块无需周期性任务，保留接口供调度器调用
}