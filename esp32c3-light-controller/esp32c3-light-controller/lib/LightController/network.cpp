#include "light_controller.h"
#include "peripheral_manager.h" // 外设控制头文件

//==--==|系统库|==--==//
#include <WiFi.h>
#include <WiFiMulti.h>  // 列表WiFi连接库
#include <ArduinoOTA.h> // OTA远程升级库
#include <Arduino_json.h>

//==--==|个人工具库|==--==//
#include "SF_HeartLink.h"  //网络心跳管理库
#include "SF_UDP_ESP32.h"  //UDP通讯库
#include "SF_FlashTable.h" //Flash储存库

#define DEFAULT_PIN_STATE LOW // 开机默认引脚电平
#define PWM_MAX_VALUE 1023    // PWM最大值限制

//====================|WiFi网络设置|====================//

// 点灯科技 默认设备密钥,可在app长按复制
const char *ssid1 = "ABCD";
const char *password1 = "123456789";

const char *ssid2 = "SmartDorm_Control";
const char *password2 = "123456789";

const char *ssid3 = "CMCC-ttzT——";
const char *password3 = "usue9745——";

uint16_t localPort = 54321;      // 定义端口
WiFiMulti smart_dorm_wifi_multi; // 智能宿舍WiFi连接管理器 WiFiMulti对象，用于管理多个WiFi连接
//====================|网络心跳管理设置|====================//

/**
 * @brief 构建并发送传感器数据回复
 */
void sendSensorDataResponse()
{
    // 实时读取光照数据
    float light_level;
    sensor_status_t status = bh1750_get_light_level(&light_level);
    if (status != SENSOR_OK)
    {
        Serial.println("光照传感器数据获取失败，结束发送");
        return;
    }
    Serial.printf("光照强度: %.0f lux\n", light_level);

    // 实时读取温度数据
    float temperature;
    status = sht40_get_temperature(&temperature);
    if (status != SENSOR_OK)
    {
        Serial.println("温度传感器数据获取失败，结束发送");
        return;
    }
    Serial.printf("温度: %.1f°C\n", temperature);

    // 实时读取湿度数据
    float humidity;
    status = sht40_get_humidity(&humidity);
    if (status != SENSOR_OK)
    {
        Serial.println("湿度传感器数据获取失败，结束发送");
        return;
    }
    Serial.printf("湿度: %.1f%%\n", humidity);

    // 构建JSON回复消息
    String response = "{";
    response += "\"light_control_data\":{";
    response += "\"sensors\":{";

    // 温度数据
    response += "\"temp\":" + String(temperature, 1) + ",";

    // 湿度数据
    response += "\"humi\":" + String(humidity, 1) + ",";

    // 光照数据
    response += "\"lux\":" + String(light_level, 0);

    response += "}";
    response += "}";
    response += "}";

    // 发送回复消息
    Serial.println("[回复] 发送传感器数据");
    Serial.println("[回复] JSON数据: " + response);

    // 使用heartLink发送回复到所有Im_host_box设备
    heartLink.sendToDeviceType("Im_host_box", response.c_str());
}

/**
 * @brief 解析和处理JSON控制指令
 * @param jsonString 要解析的JSON字符串
 * @return bool 解析和处理是否成功
 */
bool parseAndHandleControlCommand(String jsonString)
{
    // 尝试解析JSON控制指令
    JSONVar jsonData = JSON.parse(jsonString);

    // 检查JSON解析是否成功
    if (JSON.typeof(jsonData) == "undefined")
    {
        Serial.println("JSON解析失败,忽略此消息");
        return false;
    }

    // 检查是否存在light_control_command对象
    if (jsonData.hasOwnProperty("light_control_command"))
    {
        JSONVar commandObj = jsonData["light_control_command"];
        bool hasControl = false;
        bool hasQuery = false;

        // 检查是否存在light控制指令
        if (commandObj.hasOwnProperty("light"))
        {
            String state = (const char *)commandObj["light"];

            if (state == "on")
            {
                Serial.println("[舵机控制] 接收到开灯指令");
                servo_control_light(LIGHT_CMD_TURN_ON);
                Serial.println("[舵机控制] 开灯操作完成");
                hasControl = true;
            }
            else if (state == "off")
            {
                Serial.println("[舵机控制] 接收到关灯指令");
                servo_control_light(LIGHT_CMD_TURN_OFF);
                Serial.println("[舵机控制] 关灯操作完成");
                hasControl = true;
            }
            else
            {
                Serial.printf("[舵机控制] 错误: state值 '%s' 无效，应为 'on' 或 'off'\n", state.c_str());
            }
        }

        // 检查是否存在query查询指令
        if (commandObj.hasOwnProperty("query"))
        {
            String queryType = (const char *)commandObj["query"];

            if (queryType == "sensors")
            {
                Serial.println("[查询] 接收到传感器数据查询指令");
                sendSensorDataResponse();
                hasQuery = true;
            }
            else
            {
                Serial.printf("[查询] 错误: 未知的查询类型 '%s'\n", queryType.c_str());
            }
        }

        // 如果没有任何有效指令
        if (!hasControl && !hasQuery)
        {
            Serial.println("[控制] 消息中未找到有效的控制或查询指令");
            return false;
        }

        return true;
    }
    else
    {
        Serial.println("JSON中未找到light_control_command对象，忽略此消息");
        return false;
    }
}

/*
所有模块ALL_DEVICES
未知模块UNKNOWN
主机Im_host_box
无线串口模块serial_port_device
单路灯光控制模块light_box
四路开关模块light_box
四路开关主机Im_light_box_host
*/
// 数据传输回调函数，用于发送心跳包和数据包
// 当库自动发送心跳包时，type为"ALL_DEVICES"，此时需要实现广播发送，不需要广播时可以删除并且忽略
// 当用户调用sendToDeviceType发送数据时，type为设备类型字符串，此时可能被多次调用（同一类型多个设备）
SF_HeartLink_Error onTransmit(String data, int16_t number, String type, IPAddress ip, String mac)
{
    // 设备类型为ALL_DEVICES时，表示库定时自动调用的广播心跳包，需要自己实现广播功能，默认广播地址可在cpp文件中查看和修改
    // 默认广播地址定义
    // BROADCAST_IP(255, 255, 255, 255);
    // BROADCAST_MAC = "FF:FF:FF:FF:FF:FF";
    if (type == "ALL_DEVICES")
    {
        // 在此实现广播数据包发送逻辑，例如使用UDP向广播地址发送数据
        // Serial.printf("广播数据包:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
        return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者发送失败SF_HEARTLINK_ERROR_SEND_FAIL
    }

    // 其他情况直接向指定IP和MAC地址发送数据包,对于向多个同类型设备发送信息，回调函数会无延时调用多次，请自行处理发送间隔
    else
    {
        // 向STA主机发送数据包
        sf_udp.sendData(localPort, data.c_str(), TCPIP_ADAPTER_IF_STA, ip.toString());

        Serial.printf("发送数据包->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
        return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者SF_HEARTLINK_ERROR_SEND_FAIL
    }

    // 回调函数被调用时，请确保在任何情况下都有返回值，否则会导致程序崩溃。
    return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者发送失败SF_HEARTLINK_ERROR_SEND_FAIL
}

//====================|UDP通讯设置|====================//
// UDP接收到数据后的回调函数
void udpDataCallback(String data, String remoteIp, String localIp)
{
    Serial.print("Recive UDP message Success: ");
    Serial.print("From IP: " + remoteIp + " To Local IP: " + localIp + " Data: ");
    Serial.println(data);

    IPAddress ip_;
    ip_.fromString(remoteIp);
    String mac = "0"; // UDP信息不包含MAC地址，置0

    // 如果收到主机设备的广播地址255.255.255.255心跳请求
    // 检查当前列表是否有活跃的Im_host_box设备
    // 如果有活跃设备，忽略此次请求
    // 如果没有活跃设备，随机延时后响应请求，进行双向注册
    IPAddress broadcastIp(255, 255, 255, 255);
    if (data == "Im_host_box" && localIp == broadcastIp.toString())
    {
        bool isActive = false;
        SF_HeartLink_Error status = heartLink.isDeviceTypeActive("Im_host_box");
        switch (status)
        {
        case SF_HEARTLINK_ERROR_DEVICE_ACTIVE:
            isActive = true;
            Serial.println("设备状态: 类型'Im_host_box'的设备中有活跃设备");
            break;
        case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
            Serial.println("设备状态: 找到类型'Im_host_box'的设备但都不活跃");
            break;
        case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
            Serial.println("设备状态: 未找到类型'Im_host_box'的任何设备");
            break;
        default:
            Serial.printf("查询状态: 未知错误码 %d\r\n", status);
            break;
        }

        if (isActive)
        {
            Serial.println("已有主机设备活跃，忽略此次广播请求");
            return; // 已有主机设备活跃，忽略此次广播请求
        }

        // 随机延时100-3000ms，防止多个设备同时回复时UDP数据包冲突
        delay(random(100, 3000));
        // 双向注册
        heartLink.inspectDevice(data, ip_, mac);                // 添加或者更新设备列表
        heartLink.sendToDeviceType("Im_host_box", "light_box"); // 向列表中的所有Im_host_box设备发送我是light_box设备的消息
        Serial.println("已响应Im_host_box的注册广播心跳请求");
        return;
    }

    // 如果收到设备的指定心跳请求
    else if (data == "Im_host_box" && localIp == WiFi.localIP().toString())
    {
        // 更新双方设备列表
        heartLink.inspectDevice(data, ip_, mac);                // 添加或者更新设备列表
        heartLink.sendToDeviceType("Im_host_box", "light_box"); // 向列表中的所有Im_host_box设备发送我是light_box设备的消息
        Serial.println("已响应Im_host_box的单向心跳请求");
        return;
    }
    else
    {
        // 调用独立的JSON解析函数
        parseAndHandleControlCommand(data);
    }
}

void ota_init()
{
    ArduinoOTA.setHostname("Light_box");
    // ArduinoOTA.setPassword("123");

    ArduinoOTA
        .onStart([]()
                 {
      String type;
      if (ArduinoOTA.getCommand() == U_FLASH)
        type = "sketch";
      else  // U_SPIFFS
        type = "filesystem";

      // NOTE: if updating SPIFFS this would be the place to unmount SPIFFS using SPIFFS.end()
      Serial.println("Start updating " + type); })
        .onEnd([]()
               { Serial.println("\nEnd"); })
        .onProgress([](unsigned int progress, unsigned int total)
                    { Serial.printf("Progress: %u%%\r", (progress / (total / 100))); })
        .onError([](ota_error_t error)
                 {
      Serial.printf("Error[%u]: ", error);
      if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
      else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
      else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
      else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
      else if (error == OTA_END_ERROR) Serial.println("End Failed"); });

    ArduinoOTA.begin();
}

/**
 * @brief 使能Blinker任务运行
 * @note 给出信号量，允许Blinker任务初始化并运行
 */
void enable_blinker_task()
{
    if (blinker_enable_semaphore != NULL)
    {
        BaseType_t result = xSemaphoreGive(blinker_enable_semaphore);
        if (result == pdTRUE)
        {
            Serial.println("[Blinker] 使能信号已发出，任务将开始运行");
        }
        else
        {
            Serial.println("[Blinker] 警告: 使能信号发出失败");
        }
    }
    else
    {
        Serial.println("[Blinker] 错误: 使能信号量未创建");
    }
}
// 内部变量，用于决定是否启用点灯科技
static uint8_t enable_blinker = false;
void network_setup()
{
    Serial.println("[WiFi网络服务] 开始初始化...");

    // 等待存储初始化完成事件
    if (system_events != NULL)
    {
        EventBits_t bits = xEventGroupWaitBits(
            system_events,
            EVENT_STORAGE_INIT_DONE,
            pdFALSE,        // 不清除事件位
            pdTRUE,         // 等待所有指定位置位
            portMAX_DELAY); // 无限期等待

        if (bits & EVENT_STORAGE_INIT_DONE)
        {
            Serial.println("[WiFi网络服务] 存储系统已就绪，开始初始化WiFi网络服务...");
        }
    }
    else
    {
        Serial.println("[WiFi网络服务] 事件组未创建，直接初始化...");
        // 原有的传感器初始化代码
    }

    //==--==|初始化WiFi|==--==//

    // 获取Flash储存的设置
    int blinker_enable_setting = sf_table.readInt(STORAGE_BLINKER_ENABLE);
    if (blinker_enable_setting == 1)
    {
        // 启用点灯科技
        enable_blinker = 1;
    }
    else
    {
        // 值为0或其他，不启用点灯科技
        // 点灯科技任务将保持阻塞状态

        smart_dorm_wifi_multi.addAP(ssid1, password1);
        smart_dorm_wifi_multi.addAP(ssid2, password2);
        smart_dorm_wifi_multi.addAP(ssid3, password3);
    }

    WiFi.mode(WIFI_STA);
    // WiFi.begin(ssid, password);//警告：由wifi_multi.run()负责连接WiFi和保持连接，所以不使用这句，不能共存

    if (enable_blinker)
    {
        // 启用点灯科技时，由点灯科技管理WiFi连接
        // 启用阻塞并且挂起点灯科技任务的信号量
        enable_blinker_task();
    }
    else
    {
        // 未启用点灯科技，则手动管理WiFi连接
        Serial.println("Connecting Wifi...");
        while (smart_dorm_wifi_multi.run() != WL_CONNECTED)
        {
            Serial.print(".");
            delay(500);
        }
    }

    Serial.println("");
    Serial.print("WiFi connected to:");
    Serial.println(WiFi.SSID());
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());

    //==--==|初始化工具库|==--==//
    heartLink.begin(onTransmit);
    sf_udp.begin(localPort, udpDataCallback); // UDP通讯库
    Serial.println("Ready");
    Serial.printf("   UDP服务在 %d 端口开启\n", localPort);

    // 初始化完成，设置事件标志
    if (system_events != NULL)
    {
        xEventGroupSetBits(system_events, EVENT_NETWORK_CONNECTED);
        Serial.println("[WiFi网络服务] 初始化完成，已通知系统");
    }
    else
    {
        Serial.println("[WiFi网络服务] 初始化完成，但事件组未创建");
    }
}

void network_update()
{
    ArduinoOTA.handle();

    // 如果点灯科技运行未启用，则自己维护WiFi连接
    if (!enable_blinker)
    {
        if (smart_dorm_wifi_multi.run() != WL_CONNECTED)
        {
            Serial.println("WiFi not connected!");
            delay(1000);
        }
    }

    // 心跳软件定时器，时间太长会导致更新不及时，太短会导致CPU占用过高
    static uint32_t errorPrintTimer;
    // 每隔1秒运行一次心跳管理系统,(uint32_t)(millis() - errorPrintTimer)作用为防止millis()溢出
    if ((uint32_t)(millis() - errorPrintTimer) >= 1000)
    {
        errorPrintTimer = millis();

        // 运行心跳管理系统
        SF_HeartLink_Error heartLinkResult = heartLink.run();

        // 处理心跳管理系统返回的错误码
        if (heartLinkResult == SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET)
        {
            Serial.println("心跳包传输回调函数未设置，无法发送定时心跳包");
        }
        else if (heartLinkResult == SF_HEARTLINK_ERROR_DEVICE_TIMEOUT)
        {
            Serial.println("有设备因心跳超时被移除");
        }
        else if (heartLinkResult == SF_HEARTLINK_ERROR_SEND_FAIL)
        {
            Serial.println("定时心跳包广播发送失败");
        }
    }
}
