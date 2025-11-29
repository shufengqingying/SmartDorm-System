#include "LVGLBackendManager.h"
#include "SF_HeartLink.h" //网络心跳管理库
#include "WiFi.h"
#include <Arduino.h>

// 四路电源模块控制指令字符串
String contr_string_on = "{\"power\":{\"ch0\":\"1023\",\"ch1\":\"1023\",\"ch2\":\"1023\",\"ch3\":\"1023\"}}";
String contr_string_off = "{\"power\":{\"ch0\":\"0000\",\"ch1\":\"0000\",\"ch2\":\"0000\",\"ch3\":\"0000\"}}";

// 舵机灯光控制模块控制指令字符串
String contr_string_light_on = "{\"light\":{\"state\":\"on\"}}";
String contr_string_light_off = "{\"light\":{\"state\":\"off\"}}";

// 传感器数据查询指令字符串
String query_sensor_data = "{\"light_control_command\":{\"query\":\"sensors\"}}";

// 四路PWM通道状态管理结构体
struct SmartDormPowerStates
{
    uint16_t ch0_pwm;         // 通道0 PWM值 (0-1023)
    uint16_t ch1_pwm;         // 通道1 PWM值 (0-1023)
    uint16_t ch2_pwm;         // 通道2 PWM值 (0-1023)
    uint16_t ch3_pwm;         // 通道3 PWM值 (0-1023)
    uint8_t desk_light_state; // 桌面灯开关状态
};

SmartDormPowerStates dorm_power_states = {0, 0, 0, 0, false};


/**
 * @brief 请求传感器数据
 */
void requestSensorData()
{
    Serial.println("[请求] 发送传感器数据查询指令");

    // 向舵机灯光控制模块发送传感器数据查询指令
    SF_HeartLink_Error sendResult = heartLink.sendToDeviceType("light_box", query_sensor_data.c_str());
    switch (sendResult)
    {
    case SF_HEARTLINK_ERROR_SEND_SUCCESS:
        Serial.println("[请求] 传感器数据查询指令发送成功");
        break;
    case SF_HEARTLINK_ERROR_SEND_FAIL:
        Serial.println("[请求] 传感器数据查询指令发送失败");
        break;
    case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
        Serial.println("[请求] 未找到light_box设备");
        break;
    case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
        Serial.println("[请求] light_box设备不活跃");
        break;
    case SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET:
        Serial.println("[请求] 传输回调函数未设置");
        break;
    default:
        Serial.printf("[请求] 未知错误码 %d\r\n", sendResult);
        break;
    }
}

/**
 * @brief 处理接收到的传感器数据
 */
void processSensorData()
{
    char sensorData[520];

    // 检查队列中是否有传感器数据
    if (xQueueReceive(sensorDataQueue, &sensorData, 0) == pdTRUE)
    {
        Serial.println("[处理] 收到传感器数据:");
        Serial.println(sensorData);

        // 这里可以添加解析JSON并更新UI的代码
        // 暂时只输出到串口
    }
}

/**
 * @brief 初始化传感器数据队列
 */
void initSensorDataQueue()
{
    sensorDataQueue = xQueueCreate(1, sizeof(char[520]));
    if (sensorDataQueue == NULL)
    {
        Serial.println("[错误] 传感器数据队列创建失败");
    }
    else
    {
        Serial.println("[初始化] 传感器数据队列创建成功");
    }
}

// 舵机灯光控制按钮事件回调函数
void lv_event_cb_dorm_button_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    // 按下时触发一次
    if (event_code == LV_EVENT_PRESSED)
    {
        // 向舵机控制模块发送开启指令
        SF_HeartLink_Error sendResult = heartLink.sendToDeviceType("light_box", contr_string_light_on.c_str());
        switch (sendResult)
        {
        case SF_HEARTLINK_ERROR_SEND_SUCCESS:
            // Serial.println("发送成功: 数据包已成功发送到目标设备");
            break;
        case SF_HEARTLINK_ERROR_SEND_FAIL:
            Serial.println("发送失败: 数据包发送过程中出现错误");
            break;
        case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
            Serial.println("发送失败: 未找到指定类型的设备");
            break;
        case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
            Serial.println("发送失败: 找到设备但设备不活跃");
            break;
        case SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET:
            Serial.println("发送失败: 传输回调函数未设置");
            break;
        default:
            Serial.printf("发送结果: 未知错误码 %d\r\n", sendResult);
            break;
        }
        Serial.println("已经按下舵机灯光控制按钮，发送开启指令");
    }
    // 放开时触发一次
    if (event_code == LV_EVENT_RELEASED)
    {
    }
}

void lv_event_cb_dorm_button_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    // 按下时触发一次
    if (event_code == LV_EVENT_PRESSED)
    {
        // 向舵机控制模块发送关闭指令
        SF_HeartLink_Error sendResult = heartLink.sendToDeviceType("light_box", contr_string_light_off.c_str());
        switch (sendResult)
        {
        case SF_HEARTLINK_ERROR_SEND_SUCCESS:
            // Serial.println("发送成功: 数据包已成功发送到目标设备");
            break;
        case SF_HEARTLINK_ERROR_SEND_FAIL:
            Serial.println("发送失败: 数据包发送过程中出现错误");
            break;
        case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
            Serial.println("发送失败: 未找到指定类型的设备");
            break;
        case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
            Serial.println("发送失败: 找到设备但设备不活跃");
            break;
        case SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET:
            Serial.println("发送失败: 传输回调函数未设置");
            break;
        default:
            Serial.printf("发送结果: 未知错误码 %d\r\n", sendResult);
            break;
        }
        Serial.println("已经按下舵机灯光控制按钮，发送关闭指令");
    }
    // 放开时触发一次
    if (event_code == LV_EVENT_RELEASED)
    {
    }
}

// 主动请求和搜寻设备
void lv_event_cb_dorm_button_3(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    // 按下时触发一次
    if (event_code == LV_EVENT_PRESSED)
    {
        // 向舵机控制模块发送关闭指令
        heartLink.sendToDeviceType("ALL_DEVICES", "Im_host_box", 100); // 强制广播搜索
        Serial.println("已经按下搜寻设备按钮，发送搜寻指令");
    }
    // 放开时触发一次
    if (event_code == LV_EVENT_RELEASED)
    {
    }
}

// 桌面灯开关事件回调函数
void lv_event_cb_dorm_chakeable_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        bool current_state = lv_obj_has_state(target, LV_STATE_CHECKED);
        dorm_power_states.desk_light_state = current_state;

        if (current_state)
        {
            // 发送开启指令并更新PWM状态
            SF_HeartLink_Error sendResult = heartLink.sendToDeviceType("quad_power_box", contr_string_on.c_str());
            switch (sendResult)
            {
            case SF_HEARTLINK_ERROR_SEND_SUCCESS:
                // Serial.println("发送成功: 数据包已成功发送到目标设备");
                break;
            case SF_HEARTLINK_ERROR_SEND_FAIL:
                Serial.println("发送失败: 数据包发送过程中出现错误");
                break;
            case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
                Serial.println("发送失败: 未找到指定类型的设备");
                break;
            case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
                Serial.println("发送失败: 找到设备但设备不活跃");
                break;
            case SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET:
                Serial.println("发送失败: 传输回调函数未设置");
                break;
            default:
                Serial.printf("发送结果: 未知错误码 %d\r\n", sendResult);
                break;
            }

            dorm_power_states.ch0_pwm = 1023;
            dorm_power_states.ch1_pwm = 1023;
            dorm_power_states.ch2_pwm = 1023;
            dorm_power_states.ch3_pwm = 1023;
            Serial.printf("已经打开桌面灯，四路PWM设置为1023\n");
        }
        else
        {
            // 发送关闭指令并更新PWM状态
            SF_HeartLink_Error sendResult = heartLink.sendToDeviceType("quad_power_box", contr_string_off.c_str());
            switch (sendResult)
            {
            case SF_HEARTLINK_ERROR_SEND_SUCCESS:
                // Serial.println("发送成功: 数据包已成功发送到目标设备");
                break;
            case SF_HEARTLINK_ERROR_SEND_FAIL:
                Serial.println("发送失败: 数据包发送过程中出现错误");
                break;
            case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
                Serial.println("发送失败: 未找到指定类型的设备");
                break;
            case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
                Serial.println("发送失败: 找到设备但设备不活跃");
                break;
            case SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET:
                Serial.println("发送失败: 传输回调函数未设置");
                break;
            default:
                Serial.printf("发送结果: 未知错误码 %d\r\n", sendResult);
                break;
            }
            dorm_power_states.ch0_pwm = 0;
            dorm_power_states.ch1_pwm = 0;
            dorm_power_states.ch2_pwm = 0;
            dorm_power_states.ch3_pwm = 0;
            Serial.printf("已经关闭桌面灯，四路PWM设置为0\n");
        }
    }
}

void dorm_manager_dashboard_setup()
{
    // 初始化传感器数据队列
    initSensorDataQueue();

    // 四路电源关事件绑定
    lv_obj_add_event_cb(objects.ui_switch_dorm_overview_1, lv_event_cb_dorm_chakeable_1, LV_EVENT_ALL, NULL);
    // 舵机灯光控制按钮事件绑定
    lv_obj_add_event_cb(objects.ui_btn_dorm_overview_1, lv_event_cb_dorm_button_1, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_btn_dorm_overview_2, lv_event_cb_dorm_button_2, LV_EVENT_ALL, NULL);
    // 搜寻设备按钮事件绑定
    lv_obj_add_event_cb(objects.ui_btn_dorm_overview_3, lv_event_cb_dorm_button_3, LV_EVENT_ALL, NULL);
}

void dorm_manager_dashboard_update()
{
    static uint32_t last_update_time = 0;
    if ((uint32_t)(millis() - last_update_time) >= 1000) // 每1000ms更新一次
    {
        last_update_time = millis();

        // 显示可控制的设备数量
        uint8_t stationCount = WiFi.softAPgetStationNum();
        char ap_conn_text[25];
        snprintf(ap_conn_text, sizeof(ap_conn_text), "可控制设备: %d个", stationCount);
        lv_label_set_text(objects.ui_lable_dorm_overview_11, ap_conn_text);

        // 处理传感器数据（检查队列）
        processSensorData();
    }

    // 获取舵机灯控模块的传感器数据(10秒一次)
    static uint32_t last_sensor_request_time = 0;
    if ((uint32_t)(millis() - last_sensor_request_time) >= 10000) // 每10秒请求一次
    {
        last_sensor_request_time = millis();

        // 使用新的请求函数
        requestSensorData();
    }
}