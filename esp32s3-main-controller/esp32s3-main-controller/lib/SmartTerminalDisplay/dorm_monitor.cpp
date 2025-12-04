#include "LVGLBackendManager.h"
#include "SF_HeartLink.h" //网络心跳管理库

#include "WiFi.h"
#include <Arduino_JSON.h>

// 四路电源模块控制指令字符串
String contr_string_on = "{\"power\":{\"ch0\":\"1023\",\"ch1\":\"1023\",\"ch2\":\"1023\",\"ch3\":\"1023\"}}";
String contr_string_off = "{\"power\":{\"ch0\":\"0000\",\"ch1\":\"0000\",\"ch2\":\"0000\",\"ch3\":\"0000\"}}";

// 舵机灯光控制模块控制指令字符串
String contr_string_light_on = "{\"light_control_command\":{\"light\":\"on\"}}";
String contr_string_light_off = "{\"light_control_command\":{\"light\":\"off\"}}";

// 灯控模块传感器数据查询指令字符串
String query_light_box_sensor_data = "{\"light_control_command\":{\"query\":\"sensors\"}}";

// 户外模块传感器数据查询指令字符串
String query_outdoor_sensor_data = "{\"sensor_control_command\":{\"query\":\"sensors\"}}";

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
        SF_HeartLink_Error sendResult = heartLink.sendToDeviceType("light_box", contr_string_light_on);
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
        SF_HeartLink_Error sendResult = heartLink.sendToDeviceType("light_box", contr_string_light_off);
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
            SF_HeartLink_Error sendResult = heartLink.sendToDeviceType("quad_power_box", contr_string_on);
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
            SF_HeartLink_Error sendResult = heartLink.sendToDeviceType("quad_power_box", contr_string_off);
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

/**
 * @brief 请求灯控模块传感器数据
 */
void requestLightBoxSensorData()
{
    Serial.println("[请求] 发送灯控模块传感器数据查询指令");

    // 向灯控模块发送传感器数据查询指令
    SF_HeartLink_Error sendResult = heartLink.sendToDeviceType("light_box", query_light_box_sensor_data.c_str());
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
    SF_HeartLink_Error sendResult = heartLink.sendToDeviceType("outdoor_sensor_box", query_outdoor_sensor_data.c_str());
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

            // 输出到串口
            Serial.printf("[处理] 室内传感器 - 温度: %.1f°C, 湿度: %.1f%%, 光照: %.0flux\n",
                          temperature, humidity, lux);

            // 更新UI显示 - 室内数据
            char displayText[50];

            // 更新室内温度显示
            snprintf(displayText, sizeof(displayText), "室内温度: %.1f°C", temperature);
            lv_label_set_text(objects.ui_lable_dorm_overview_5, displayText);

            // 更新室内湿度显示
            snprintf(displayText, sizeof(displayText), "室内湿度: %.1f%%", humidity);
            lv_label_set_text(objects.ui_lable_dorm_overview_6, displayText);

            // 更新室内光照度显示
            snprintf(displayText, sizeof(displayText), "室内光照度: %.0flux", lux);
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
            snprintf(displayText, sizeof(displayText), "室外温度: %.1f°C", temperature);
            lv_label_set_text(objects.ui_lable_dorm_overview_3, displayText);

            // 更新室外湿度显示
            snprintf(displayText, sizeof(displayText), "室外湿度: %.1f%%", humidity);
            lv_label_set_text(objects.ui_lable_dorm_overview_4, displayText);

            // 更新室外光照度显示
            snprintf(displayText, sizeof(displayText), "室外光照度: %.0flux", lux);
            lv_label_set_text(objects.ui_lable_dorm_overview_14, displayText);

            // 更新下雨提示
            if (humidity > HUMIDITY_RAIN_THRESHOLD)
            {
                lv_label_set_text(objects.ui_lable_dorm_overview_7, "外面可能在下雨");
            }
            else
            {
                lv_label_set_text(objects.ui_lable_dorm_overview_7, "");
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

// /**
//  * @brief 处理接收到的传感器数据
//  */
// void processSensorData()
// {

//     // 检查队列是否有效
//     if (sensorDataQueue == NULL)
//     {
//         Serial.println("[处理] 错误：队列未初始化");
//         return;
//     }

//     char sensorData[520];

//     // 检查队列中是否有传感器数据
//     if (xQueueReceive(sensorDataQueue, &sensorData, 0) == pdTRUE)
//     {
//         Serial.println("[处理] 收到传感器数据:");
//         Serial.println(sensorData);

//         // 解析JSON数据
//         JSONVar jsonData = JSON.parse(sensorData);

//         // 检查JSON解析是否成功
//         if (JSON.typeof(jsonData) == "undefined")
//         {
//             Serial.println("[处理] JSON解析失败");
//             return;
//         }

//         // 检查是否存在light_control_data对象
//         if (jsonData.hasOwnProperty("light_control_data"))
//         {
//             JSONVar controlData = jsonData["light_control_data"];

//             // 检查是否存在sensors对象
//             if (controlData.hasOwnProperty("sensors"))
//             {
//                 JSONVar sensors = controlData["sensors"];
//                 float temperature = 0.0;
//                 float humidity = 0.0;
//                 float lux = 0.0;

//                 // 解析温度
//                 if (sensors.hasOwnProperty("temp") && JSON.typeof(sensors["temp"]) == "number")
//                 {
//                     temperature = (double)sensors["temp"];
//                 }
//                 else if (sensors.hasOwnProperty("temp") && (const char *)sensors["temp"] != "null")
//                 {
//                     temperature = atof((const char *)sensors["temp"]);
//                 }

//                 // 解析湿度
//                 if (sensors.hasOwnProperty("humi") && JSON.typeof(sensors["humi"]) == "number")
//                 {
//                     humidity = (double)sensors["humi"];
//                 }
//                 else if (sensors.hasOwnProperty("humi") && (const char *)sensors["humi"] != "null")
//                 {
//                     humidity = atof((const char *)sensors["humi"]);
//                 }

//                 // 解析光照强度
//                 if (sensors.hasOwnProperty("lux") && JSON.typeof(sensors["lux"]) == "number")
//                 {
//                     lux = (double)sensors["lux"];
//                 }
//                 else if (sensors.hasOwnProperty("lux") && (const char *)sensors["lux"] != "null")
//                 {
//                     lux = atof((const char *)sensors["lux"]);
//                 }

//                 // 输出到串口
//                 Serial.printf("[处理] 解析结果 - 温度: %.1f°C, 湿度: %.1f%%, 光照: %.0flux\n",
//                               temperature, humidity, lux);

//                 // 更新UI显示
//                 char displayText[50];

//                 // 更新室内温度显示
//                 snprintf(displayText, sizeof(displayText), "室内温度: %.1f°C", temperature);
//                 lv_label_set_text(objects.ui_lable_dorm_overview_5, displayText);

//                 // 更新室内湿度显示
//                 snprintf(displayText, sizeof(displayText), "室内湿度: %.1f%%", humidity);
//                 lv_label_set_text(objects.ui_lable_dorm_overview_6, displayText);

//                 // 更新室内光照度显示
//                 snprintf(displayText, sizeof(displayText), "室内光照度: %.0flux", lux);
//                 lv_label_set_text(objects.ui_lable_dorm_overview_13, displayText);

//                 Serial.println("[处理] UI显示已更新");
//             }
//             else
//             {
//                 Serial.println("[处理] JSON中未找到sensors对象");
//             }
//         }
//         else
//         {
//             Serial.println("[处理] JSON中未找到light_control_data对象");
//         }
//     }
// }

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
    if ((uint32_t)(millis() - last_update_time) >= 1000) // 每500ms更新一次
    {
        last_update_time = millis();

        // 显示可控制的设备数量
        uint8_t stationCount = WiFi.softAPgetStationNum();
        char ap_conn_text[25];
        snprintf(ap_conn_text, sizeof(ap_conn_text), "可控制设备: %d个", stationCount);
        lv_label_set_text(objects.ui_lable_dorm_overview_11, ap_conn_text);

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
}