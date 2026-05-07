#include "display.h"     // 显示模块聚合头文件
#include "display_api.h" // 显示模块内部 API 头文件

#include "network_api.h" // 网络模块内部 API 头文件

// 四路电源模块控制指令字符串
const char *contr_string_on = "{\"power\":{\"ch0\":\"1023\",\"ch1\":\"1023\",\"ch2\":\"1023\",\"ch3\":\"1023\"}}";
const char *contr_string_off = "{\"power\":{\"ch0\":\"0000\",\"ch1\":\"0000\",\"ch2\":\"0000\",\"ch3\":\"0000\"}}";

// 舵机灯光控制模块控制指令字符串
const char *contr_string_light_on = "{\"light_control_command\":{\"light\":\"on\"}}";
const char *contr_string_light_off = "{\"light_control_command\":{\"light\":\"off\"}}";

// 灯控模块传感器数据查询指令字符串
const char *query_light_box_sensor_data = "{\"light_control_command\":{\"query\":\"sensors\"}}";

// 户外模块传感器数据查询指令字符串
const char *query_outdoor_sensor_data = "{\"sensor_control_command\":{\"query\":\"sensors\"}}";

// 定义湿度阈值
#define HUMIDITY_RAIN_THRESHOLD 85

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

// 舵机灯光控制按钮事件回调函数
void lv_event_cb_dorm_button_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    // 按下时触发一次
    if (event_code == LV_EVENT_PRESSED)
    {
        // 向舵机控制模块发送开启指令
        SF_HeartLink_Error sendResult = heartLink.sendToDeviceType(DEVICE_TYPE_LIGHT_BOX, contr_string_light_on);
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
        SF_HeartLink_Error sendResult = heartLink.sendToDeviceType(DEVICE_TYPE_LIGHT_BOX, contr_string_light_off);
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
            SF_HeartLink_Error sendResult = heartLink.sendToDeviceType(DEVICE_TYPE_QUAD_POWER_BOX, contr_string_on);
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
            SF_HeartLink_Error sendResult = heartLink.sendToDeviceType(DEVICE_TYPE_QUAD_POWER_BOX, contr_string_off);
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

        // Serial.printf("当前状态: 桌面灯=%s, CH0=%d, CH1=%d, CH2=%d, CH3=%d\n",
        //               current_state ? "开" : "关",
        //               dorm_power_states.ch0_pwm,
        //               dorm_power_states.ch1_pwm,
        //               dorm_power_states.ch2_pwm,
        //               dorm_power_states.ch3_pwm);
    }
}

uint8_t container_state = HIGH;
// 记录按键按下状态
uint8_t button_pressed_state = false;

/**
 * @brief 四路电源控制器总开关事件回调函数
 * @note  可以一键控制所有电源模块的开关
 */
void lv_event_cb_dorm_container_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    // 按下时触发一次
    if (event_code == LV_EVENT_PRESSED)
    {
        // 按下后为0 模拟上拉的按键按下
        container_state = LOW;

        char button_press_text[32];
        snprintf(button_press_text, sizeof(button_press_text), "状态:正在点击");
        lv_label_set_text(objects.ui_lable_dorm_overview_17, button_press_text);
    }
    // 放开时触发一次
    if (event_code == LV_EVENT_RELEASED)
    {
        // 放开后为1 模拟上拉的按键闲置
        container_state = HIGH;
    }
}

// 回调函数声明
uint8_t myReadPin_1(uint16_t gpio);
void handle_button1_events(SF_Button_Event event);
// 创建按键并且绑定到引脚 这里将LVGL作为虚拟按键 所以引脚号随便填
SF_Button btn1(0, myReadPin_1, handle_button1_events, NULL, true);
// 这个回调函数会返回按键的状态信息
void handle_button1_events(SF_Button_Event event)
{
    char button_press_text[32];
    switch (event)
    {
    case BUTTON_LONG_PRESS_START:
        if (btn1.getClicks() > 1)
        {
            Serial.print("长按前已经连击: ");
            Serial.print(btn1.getClicks());
            Serial.println(" 次");
        }
        Serial.println("按键正在长按");

        button_pressed_state = true; // 记录按键按下状态

        char button_press_text[32];
        snprintf(button_press_text, sizeof(button_press_text), "状态:长按中");
        lv_label_set_text(objects.ui_lable_dorm_overview_17, button_press_text);

        break;

    case BUTTON_LONG_PRESS_END:
        Serial.print("按键长按结束,时间为: ");
        Serial.print(btn1.currentPressTime()); // 返回按键被按下到放开的完整时间
        Serial.println(" ms");

        button_pressed_state = false; // 记录按键按下状态

        snprintf(button_press_text, sizeof(button_press_text), "状态:长按结束");
        lv_label_set_text(objects.ui_lable_dorm_overview_17, button_press_text);

        break;

    default:
        Serial.print("按键的点击次数为:");
        Serial.println((int16_t)event);

        // 双击
        if (btn1.getClicks() == 2)
        {
            // 切换到设备控制页面
            switch_screen_with_anim(&objects.dorm_monitor_devices,
                                    LV_SCR_LOAD_ANIM_FADE_IN,
                                    300,
                                    0,
                                    create_screen_dorm_monitor_devices,
                                    false);
        }

        snprintf(button_press_text, sizeof(button_press_text), "状态:点击结束");
        lv_label_set_text(objects.ui_lable_dorm_overview_17, button_press_text);
    }
    // Serial.print("当前按键记录状态为: ");  //每次单击后翻转 用一个变量记住翻转后的状态
    // Serial.println(btn1.getState());
}

// 这个回调函数中传回GPIO状态，或是其他虚拟按键
uint8_t myReadPin_1(uint16_t gpio)
{
    // 读取LVGL状态作为按键输入
    return container_state;
}

void update_last_device_label(const uint8_t *src_mac)
{
    if (src_mac == NULL)
    {
        return;
    }

    char mac_str[48];
    snprintf(mac_str, sizeof(mac_str), "最新通讯设备: %02X:%02X:%02X:%02X:%02X:%02X",
             src_mac[0], src_mac[1], src_mac[2],
             src_mac[3], src_mac[4], src_mac[5]);
    lv_label_set_text(objects.ui_monitor_label_5, mac_str);
}

void update_sensor_labels(const char *temperature, const char *humidity, const char *light_level)
{
    if (temperature != NULL)
    {
        lv_label_set_text(objects.ui_lable_dorm_overview_3, temperature);
    }
    if (humidity != NULL)
    {
        lv_label_set_text(objects.ui_lable_dorm_overview_4, humidity);
    }
    if (light_level != NULL)
    {
        lv_label_set_text(objects.ui_lable_dorm_overview_14, light_level);
    }
}

/**
 * @brief 请求灯控模块传感器数据
 */
void requestLightBoxSensorData()
{
    Serial.println("[请求] 发送灯控模块传感器数据查询指令");

    // 向灯控模块发送传感器数据查询指令
    SF_HeartLink_Error sendResult = heartLink.sendToDeviceType(DEVICE_TYPE_LIGHT_BOX, query_light_box_sensor_data);
    switch (sendResult)
    {
    case SF_HEARTLINK_ERROR_SEND_SUCCESS:
        Serial.println("[请求] 灯控模块传感器数据查询指令发送成功");
        break;
    case SF_HEARTLINK_ERROR_SEND_FAIL:
        Serial.println("[请求] 灯控模块传感器数据查询指令发送失败");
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
 * @brief 请求户外模块传感器数据
 */
void requestOutdoorSensorData()
{
    Serial.println("[请求] 发送户外模块传感器数据查询指令");

    // 向户外传感器模块发送传感器数据查询指令
    SF_HeartLink_Error sendResult = heartLink.sendToDeviceType(DEVICE_TYPE_OUTDOOR_SENSOR, query_outdoor_sensor_data);
    switch (sendResult)
    {
    case SF_HEARTLINK_ERROR_SEND_SUCCESS:
        Serial.println("[请求] 户外模块传感器数据查询指令发送成功");
        break;
    case SF_HEARTLINK_ERROR_SEND_FAIL:
        Serial.println("[请求] 户外模块传感器数据查询指令发送失败");
        break;
    case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
        Serial.println("[请求] 未找到outdoor_sensor设备");
        break;
    case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
        Serial.println("[请求] outdoor_sensor设备不活跃");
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
 * @brief 请求所有传感器数据
 */
void requestAllSensorData()
{
    Serial.println("[请求] 发送所有传感器数据查询指令");
    requestLightBoxSensorData();
    // requestOutdoorSensorData();
}

/**
 * @brief 处理室内传感器数据
 */
void processIndoorSensorData(char *sensorData)
{
    // 解析JSON数据
    JSONVar jsonData = JSON.parse(sensorData);

    // 检查JSON解析是否成功
    if (JSON.typeof(jsonData) == "undefined")
    {
        Serial.println("[处理] 室内数据JSON解析失败");
        return;
    }

    // 检查是否存在light_control_data对象
    if (jsonData.hasOwnProperty("light_control_data"))
    {
        JSONVar controlData = jsonData["light_control_data"];

        // 检查是否存在sensors对象
        if (controlData.hasOwnProperty("sensors"))
        {
            JSONVar sensors = controlData["sensors"];
            float temperature = 0.0;
            float humidity = 0.0;
            float lux = 0.0;

            // 解析温度
            if (sensors.hasOwnProperty("temp") && JSON.typeof(sensors["temp"]) == "number")
            {
                temperature = (double)sensors["temp"];
            }
            else if (sensors.hasOwnProperty("temp") && (const char *)sensors["temp"] != "null")
            {
                temperature = atof((const char *)sensors["temp"]);
            }

            // 解析湿度
            if (sensors.hasOwnProperty("humi") && JSON.typeof(sensors["humi"]) == "number")
            {
                humidity = (double)sensors["humi"];
            }
            else if (sensors.hasOwnProperty("humi") && (const char *)sensors["humi"] != "null")
            {
                humidity = atof((const char *)sensors["humi"]);
            }

            // 解析光照强度
            if (sensors.hasOwnProperty("lux") && JSON.typeof(sensors["lux"]) == "number")
            {
                lux = (double)sensors["lux"];
            }
            else if (sensors.hasOwnProperty("lux") && (const char *)sensors["lux"] != "null")
            {
                lux = atof((const char *)sensors["lux"]);
            }

            // ========== 存入全局传感器数据结构体 ==========
            deviceState.indoor_temp = temperature;
            deviceState.indoor_humi = humidity;
            deviceState.indoor_light = lux;

            // 输出到串口
            Serial.printf("[处理] 室内传感器 - 温度: %.1f°C, 湿度: %.1f%%, 光照: %.0flux\n",
                          temperature, humidity, lux);
            Serial.printf("[存储] 已更新 deviceState: indoor_temp=%.1f, indoor_humi=%.1f, indoor_light=%.1f\n",
                          deviceState.indoor_temp, deviceState.indoor_humi, deviceState.indoor_light);

            // 更新UI显示 - 室内数据
            char displayText[50];

            // 更新室内温度显示
            snprintf(displayText, sizeof(displayText), "%.1f°", temperature);
            lv_label_set_text(objects.ui_lable_dorm_overview_5, displayText);

            // 更新室内湿度显示
            snprintf(displayText, sizeof(displayText), "%.1f%%", humidity);
            lv_label_set_text(objects.ui_lable_dorm_overview_6, displayText);

            // 更新室内光照度显示
            snprintf(displayText, sizeof(displayText), "%.0flux", lux);
            lv_label_set_text(objects.ui_lable_dorm_overview_13, displayText);

            Serial.println("[处理] 室内传感器UI显示已更新");
        }
    }
}

/**
 * @brief 处理户外传感器数据
 */
void processOutdoorSensorData(char *sensorData)
{
    // 解析JSON数据
    JSONVar jsonData = JSON.parse(sensorData);

    // 检查JSON解析是否成功
    if (JSON.typeof(jsonData) == "undefined")
    {
        Serial.println("[处理] 户外数据JSON解析失败");
        return;
    }

    // 检查是否存在sensor_data对象
    if (jsonData.hasOwnProperty("sensor_data"))
    {
        JSONVar sensorDataObj = jsonData["sensor_data"];

        // 检查是否存在sensors对象
        if (sensorDataObj.hasOwnProperty("sensors"))
        {
            JSONVar sensors = sensorDataObj["sensors"];
            float temperature = 0.0;
            float humidity = 0.0;
            float lux = 0.0;

            // 解析温度
            if (sensors.hasOwnProperty("temp") && JSON.typeof(sensors["temp"]) == "number")
            {
                temperature = (double)sensors["temp"];
            }

            // 解析湿度
            if (sensors.hasOwnProperty("humi") && JSON.typeof(sensors["humi"]) == "number")
            {
                humidity = (double)sensors["humi"];
            }

            // 解析光照强度
            if (sensors.hasOwnProperty("lux") && JSON.typeof(sensors["lux"]) == "number")
            {
                lux = (double)sensors["lux"];
            }

            // 输出到串口
            Serial.printf("[处理] 户外传感器 - 温度: %.1f°C, 湿度: %.1f%%, 光照: %.0flux\n",
                          temperature, humidity, lux);

            // 更新UI显示 - 户外数据
            char displayText[50];

            // 更新室外温度显示
            snprintf(displayText, sizeof(displayText), "%.1f°", temperature);
            lv_label_set_text(objects.ui_lable_dorm_overview_3, displayText);

            // 更新室外湿度显示
            snprintf(displayText, sizeof(displayText), "%.1f%%", humidity);
            lv_label_set_text(objects.ui_lable_dorm_overview_4, displayText);

            // 更新室外光照度显示
            snprintf(displayText, sizeof(displayText), "%.0flux", lux);
            lv_label_set_text(objects.ui_lable_dorm_overview_14, displayText);

            // 更新下雨提示
            if (humidity > HUMIDITY_RAIN_THRESHOLD)
            {
                lv_label_set_text(objects.ui_lable_dorm_overview_7, "外面可能在下雨");
            }
            else
            {
                lv_label_set_text(objects.ui_lable_dorm_overview_7, "天气晴朗空气清新");
            }

            Serial.println("[处理] 户外传感器UI显示已更新");
        }
    }
}

/**
 * @brief 处理接收到的传感器数据
 */
void processSensorData()
{
    // 处理室内传感器数据
    if (sensorDataQueue != NULL)
    {
        char sensorData[256];
        if (xQueueReceive(sensorDataQueue, &sensorData, 0) == pdTRUE)
        {
            Serial.println("[处理] 收到室内传感器数据:");
            Serial.println(sensorData);
            processIndoorSensorData(sensorData);
        }
    }

    // 处理户外传感器数据
    if (outdoorSensorDataQueue != NULL)
    {
        char outdoorData[256];
        if (xQueueReceive(outdoorSensorDataQueue, &outdoorData, 0) == pdTRUE)
        {
            Serial.println("[处理] 收到户外传感器数据:");
            Serial.println(outdoorData);
            processOutdoorSensorData(outdoorData);
        }
    }
}

// 初始化队列
void initSensorDataQueue()
{
    // 初始化室内传感器队列
    sensorDataQueue = xQueueCreate(1, sizeof(char[256]));
    if (sensorDataQueue == NULL)
    {
        Serial.println("[错误] 室内传感器数据队列创建失败 - 内存不足");
    }
    else
    {
        Serial.println("[初始化] 室内传感器数据队列创建成功");
    }

    // 初始化户外传感器队列
    outdoorSensorDataQueue = xQueueCreate(1, sizeof(char[256]));
    if (outdoorSensorDataQueue == NULL)
    {
        Serial.println("[错误] 户外传感器数据队列创建失败 - 内存不足");
    }
    else
    {
        Serial.println("[初始化] 户外传感器数据队列创建成功");
    }
}

void dorm_monitor_setup()
{
    // 初始化传感器数据队列
    initSensorDataQueue();
    // 四路电源关事件绑定
    lv_obj_add_event_cb(objects.ui_switch_dorm_overview_1, lv_event_cb_dorm_chakeable_1, LV_EVENT_ALL, NULL);
    // 舵机灯光控制按钮事件绑定
    lv_obj_add_event_cb(objects.ui_btn_dorm_overview_1, lv_event_cb_dorm_button_1, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_btn_dorm_overview_2, lv_event_cb_dorm_button_2, LV_EVENT_ALL, NULL);

    // 绑定容器事件回调函数
    lv_obj_add_event_cb(objects.ui_container_dorm_overview_1, lv_event_cb_dorm_container_1, LV_EVENT_ALL, NULL);
}

void dorm_monitor_loop()
{
    btn1.run(); // 按键状态轮询

    static uint32_t last_update_time = 0;
    if ((uint32_t)(millis() - last_update_time) >= 1000)
    {
        last_update_time = millis();

        // 其他定时更新任务可以添加在这里
        // 处理传感器数据（检查队列）
        processSensorData();
    }

    // 获取舵机灯控模块的传感器数据(10秒一次)
    static uint32_t last_sensor_request_time = 0;
    if ((uint32_t)(millis() - last_sensor_request_time) >= 10000) // 每10秒请求一次
    {
        last_sensor_request_time = millis();

        requestAllSensorData();
    }

    // 更新UI显示的按键参数 300ms
    static uint32_t last_ui_update_time = 0;
    if ((uint32_t)(millis() - last_ui_update_time) >= 300) // 每300ms更新一次
    {
        last_ui_update_time = millis();

        // ui_lable_dorm_overview_15 显示按键按下的次数
        char button_press_text[30];
        snprintf(button_press_text, sizeof(button_press_text), "次数:%d", btn1.getClicks());
        lv_label_set_text(objects.ui_lable_dorm_overview_15, button_press_text);

        // ui_lable_dorm_overview_16 显示按下的时间 S
        if (button_pressed_state)
        {
            snprintf(button_press_text, sizeof(button_press_text), "时间:%dS", btn1.currentPressTime() / 1000);
            lv_label_set_text(objects.ui_lable_dorm_overview_16, button_press_text);
        }
        else
        {
            lv_label_set_text(objects.ui_lable_dorm_overview_16, "时间:0S");
        }
    }
}