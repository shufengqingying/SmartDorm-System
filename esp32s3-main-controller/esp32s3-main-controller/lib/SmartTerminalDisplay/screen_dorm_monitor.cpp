#include "LVGLBackendManager.h"
#include "SF_HeartLink.h" //网络心跳管理库

String contr_string_on = "{\"power\":{\"ch0\":\"1023\",\"ch1\":\"1023\",\"ch2\":\"1023\",\"ch3\":\"1023\"}}";
String contr_string_off = "{\"power\":{\"ch0\":\"0000\",\"ch1\":\"0000\",\"ch2\":\"0000\",\"ch3\":\"0000\"}}";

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
            heartLink.sendToDeviceType("quad_power_box", contr_string_on);
            dorm_power_states.ch0_pwm = 1023;
            dorm_power_states.ch1_pwm = 1023;
            dorm_power_states.ch2_pwm = 1023;
            dorm_power_states.ch3_pwm = 1023;
            Serial.printf("已经打开桌面灯，四路PWM设置为1023\n");
        }
        else
        {
            // 发送关闭指令并更新PWM状态
            heartLink.sendToDeviceType("quad_power_box", contr_string_off);
            dorm_power_states.ch0_pwm = 0;
            dorm_power_states.ch1_pwm = 0;
            dorm_power_states.ch2_pwm = 0;
            dorm_power_states.ch3_pwm = 0;
            Serial.printf("已经关闭桌面灯，四路PWM设置为0\n");
        }

        Serial.printf("当前状态: 桌面灯=%s, CH0=%d, CH1=%d, CH2=%d, CH3=%d\n",
                      current_state ? "开" : "关",
                      dorm_power_states.ch0_pwm,
                      dorm_power_states.ch1_pwm,
                      dorm_power_states.ch2_pwm,
                      dorm_power_states.ch3_pwm);
    }
}

void dorm_manager_dashboard_setup()
{
    lv_obj_add_event_cb(objects.ui_switch_dorm_overview_1, lv_event_cb_dorm_chakeable_1, LV_EVENT_ALL, NULL);
}

void dorm_manager_dashboard_update()
{
    // 可以在这里添加状态同步逻辑
}