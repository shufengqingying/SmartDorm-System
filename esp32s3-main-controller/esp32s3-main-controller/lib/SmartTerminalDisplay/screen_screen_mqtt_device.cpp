// #include "LVGLBackendManager.h"


// // MQTT相关定义
// #define MQTT_SERVER "mqtts.heclouds.com"
// #define MQTT_PORT 1883
// #define MQTT_USERNAME "m65ORYazLr"
// #define MQTT_PASSWORD "version=2018-10-31&res=products%2Fm65ORYazLr&et=1792495282&method=md5&sign=1dTqLuVahHwpldchkIStXA%3D%3D"
// #define CLIENT_ID "ESP32S3_Box"

// // 主题定义
// #define SUBSCRIBE_TOPIC "$sys/m65ORYazLr/ESP32S3_Box/thing/property/post/reply"
// #define CONTROL_TOPIC "$sys/m65ORYazLr/ESP32S3_Box/thing/service/control_light/invoke"
// #define PUBLISH_TOPIC "$sys/m65ORYazLr/ESP32S3_Box/thing/property/post"

// // 设备状态结构体
// struct DeviceState
// {
//     float temp;
//     float humi;
//     int flammable;
//     bool human;
//     bool light;
//     bool open_state;
// };

// // 全局变量
// WiFiClient espClient;
// PubSubClient client(espClient);
// DeviceState deviceState = {99.0, 30.0, 0, false, false, false}; // 初始化状态

// // 状态标志
// bool mqttInitialized = false;
// bool mqttConnected = false;
// uint32_t startupTime = 0;
// // 添加倒计时相关变量
// int countdownSeconds = 20; // 倒计时秒数

// // 生成并发送状态JSON
// void publishDeviceState()
// {

//     // 在发送前主动获取所有UI组件的当前值
//     deviceState.temp = lv_slider_get_value(objects.ui_slider_device_temp);
//     deviceState.humi = lv_slider_get_value(objects.ui_slider_device_humi);
//     deviceState.flammable = lv_slider_get_value(objects.ui_slider_device_gas);
//     deviceState.human = lv_obj_has_state(objects.ui_switch_device_human, LV_STATE_CHECKED);
//     deviceState.open_state = lv_obj_has_state(objects.ui_switch_device_open, LV_STATE_CHECKED);

//     // 同时更新对应的标签显示，确保一致性
//     lv_label_set_text_fmt(objects.ui_label_device_temp_value, "%d°", (int)deviceState.temp);
//     lv_label_set_text_fmt(objects.ui_label_device_humi_value, "%d%%", (int)deviceState.humi);
//     lv_label_set_text_fmt(objects.ui_label_device_gas_value, "%d", deviceState.flammable);

//     // 创建JSON对象
//     JSONVar doc;

//     // 设置消息ID和版本
//     doc["id"] = "1233";
//     doc["version"] = "1.0";

//     // 创建params对象
//     JSONVar params;

//     // 创建各个参数的对象
//     JSONVar tempObj;
//     tempObj["value"] = deviceState.temp;

//     JSONVar humiObj;
//     humiObj["value"] = deviceState.humi;

//     JSONVar flammableObj;
//     flammableObj["value"] = deviceState.flammable;

//     JSONVar humanObj;
//     humanObj["value"] = deviceState.human;

//     JSONVar lightObj;
//     lightObj["value"] = deviceState.light;

//     JSONVar openStateObj;
//     openStateObj["value"] = deviceState.open_state;

//     // 将各个参数添加到params对象
//     params["temp"] = tempObj;
//     params["humi"] = humiObj;
//     params["flammable"] = flammableObj;
//     params["human"] = humanObj;
//     params["light"] = lightObj;
//     params["open_state"] = openStateObj;

//     // 将params添加到主文档
//     doc["params"] = params;

//     // 序列化JSON到字符串
//     String jsonStr = JSON.stringify(doc);

//     // 发布消息
//     Serial.print("Publishing device state: ");
//     Serial.println(jsonStr);
//     client.publish(PUBLISH_TOPIC, jsonStr.c_str());
// }

// // 更新灯光开关的LVGL显示状态
// void updateLightSwitchDisplay()
// {
//     if (deviceState.light)
//     {
//         lv_obj_add_state(objects.ui_switch_device_light, LV_STATE_CHECKED);
//     }
//     else
//     {
//         lv_obj_clear_state(objects.ui_switch_device_light, LV_STATE_CHECKED);
//     }

//     // 更新显示文本
//     if (deviceState.light)
//     {
//         lv_label_set_text(objects.ui_label_device_light, "已开灯");
//     }
//     else
//     {
//         lv_label_set_text(objects.ui_label_device_light, "已关灯");
//     }
// }

// // 处理控制指令
// void handleControlCommand(byte *payload, unsigned int length)
// {
//     Serial.print("Received control command: ");

//     // 将payload转换为字符串
//     String message;
//     for (int i = 0; i < length; i++)
//     {
//         message += (char)payload[i];
//     }
//     Serial.println(message);

//     // 解析JSON
//     JSONVar doc = JSON.parse(message);

//     // 检查解析是否成功
//     if (JSON.typeof(doc) == "undefined")
//     {
//         Serial.println("JSON parsing failed!");
//         return;
//     }

//     // 提取控制参数
//     if (JSON.typeof(doc["params"]) == "object" && JSON.typeof(doc["params"]["light"]) == "boolean")
//     {
//         bool newLightState = (bool)doc["params"]["light"];

//         // 更新设备状态
//         deviceState.light = newLightState;

//         // 打印状态信息
//         if (newLightState)
//         {
//             Serial.println("已开灯");
//         }
//         else
//         {
//             Serial.println("已关灯");
//         }

//         // 更新LVGL界面显示
//         updateLightSwitchDisplay();

//         // 立即发送更新后的状态到云端
//         publishDeviceState();
//     }
// }

// // 处理属性上报回复
// void handlePropertyReply(byte *payload, unsigned int length)
// {
//     Serial.print("Received property reply: ");

//     // 将payload转换为字符串
//     String message;
//     for (int i = 0; i < length; i++)
//     {
//         message += (char)payload[i];
//     }
//     Serial.println(message);

//     // 解析JSON回复
//     JSONVar doc = JSON.parse(message);

//     // 检查解析是否成功
//     if (JSON.typeof(doc) == "undefined")
//     {
//         Serial.println("JSON parsing failed!");
//         return;
//     }

//     // 检查回复状态
//     if (JSON.typeof(doc["code"]) == "number")
//     {
//         int code = (int)doc["code"];
//         if (code == 200)
//         {
//             Serial.println("数据发送成功");
//         }
//         else
//         {
//             Serial.print("数据发送失败，错误码: ");
//             Serial.println(code);
//             if (JSON.typeof(doc["msg"]) == "string")
//             {
//                 Serial.print("错误信息: ");
//                 Serial.println((const char *)doc["msg"]);
//             }
//         }
//     }
// }

// void mqttCallback(char *topic, byte *payload, unsigned int length)
// {
//     Serial.print("Message arrived [");
//     Serial.print(topic);
//     Serial.print("] ");

//     // 打印原始消息
//     for (int i = 0; i < length; i++)
//     {
//         Serial.print((char)payload[i]);
//     }
//     Serial.println();

//     // 根据主题处理不同消息
//     String topicStr = String(topic);

//     if (topicStr == CONTROL_TOPIC)
//     {
//         // 处理控制指令
//         handleControlCommand(payload, length);
//     }
//     else if (topicStr == SUBSCRIBE_TOPIC)
//     {
//         // 处理属性上报回复
//         handlePropertyReply(payload, length);
//     }
// }

// void mqttReconnect()
// {
//     while (!client.connected())
//     {
//         Serial.print("Attempting MQTT connection...");
//         if (client.connect(CLIENT_ID, MQTT_USERNAME, MQTT_PASSWORD))
//         {
//             Serial.println("connected");
//             mqttConnected = true;
//             // 订阅多个主题
//             client.subscribe(SUBSCRIBE_TOPIC);
//             client.subscribe(CONTROL_TOPIC);
//             Serial.println("Subscribed to topics:");
//             Serial.println(" - " + String(SUBSCRIBE_TOPIC));
//             Serial.println(" - " + String(CONTROL_TOPIC));

//             // 连接成功后立即发送一次状态
//             publishDeviceState();
//         }
//         else
//         {
//             Serial.print("failed, rc=");
//             Serial.print(client.state());
//             Serial.println(" try again in 5 seconds");
//             delay(5000);
//         }
//     }
// }

// // 温度滑块
// void lv_event_cb_screen_devicen_slider_1(lv_event_t *e)
// {
//     lv_event_code_t event_code = lv_event_get_code(e);
//     lv_obj_t *target = lv_event_get_target(e);

//     // 放开时
//     if (event_code == LV_EVENT_VALUE_CHANGED)
//     {
//         // 设置温度到lable
//         deviceState.temp = lv_slider_get_value(objects.ui_slider_device_temp);
//         lv_label_set_text_fmt(objects.ui_label_device_temp_value, "%d°", (int)deviceState.temp);
//         Serial.println("当前温度值: " + String(deviceState.temp));
//     }
// }

// // 湿度滑块
// void lv_event_cb_screen_devicen_slider_2(lv_event_t *e)
// {
//     lv_event_code_t event_code = lv_event_get_code(e);
//     lv_obj_t *target = lv_event_get_target(e);

//     // 放开时
//     if (event_code == LV_EVENT_VALUE_CHANGED)
//     {
//         // 设置湿度到lable
//         deviceState.humi = lv_slider_get_value(objects.ui_slider_device_humi);
//         lv_label_set_text_fmt(objects.ui_label_device_humi_value, "%d%%", (int)deviceState.humi);
//         Serial.println("当前湿度值: " + String(deviceState.humi));
//     }
// }

// // 可燃气体滑块
// void lv_event_cb_screen_devicen_slider_3(lv_event_t *e)
// {
//     lv_event_code_t event_code = lv_event_get_code(e);
//     lv_obj_t *target = lv_event_get_target(e);

//     // 放开时
//     if (event_code == LV_EVENT_VALUE_CHANGED)
//     {
//         // 设置可燃气体到lable
//         deviceState.flammable = lv_slider_get_value(objects.ui_slider_device_gas);
//         lv_label_set_text_fmt(objects.ui_label_device_gas_value, "%d", deviceState.flammable);
//         Serial.println("当前可燃气体值: " + String(deviceState.flammable));
//     }
// }

// // 发送MQTT消息的按钮
// void lv_event_cb_screen_device_btn_1(lv_event_t *e)
// {
//     lv_event_code_t event_code = lv_event_get_code(e);
//     lv_obj_t *target = lv_event_get_target(e);

//     // 放开时
//     if (event_code == LV_EVENT_RELEASED)
//     {
//         Serial.println("手动发送设备状态");
//         if (client.connected()) {
//             // 手动发送时也重置倒计时显示为20
//             lv_label_set_text(objects.ui_label_device_time_1, "20");
//             publishDeviceState();
//         } else {
//             Serial.println("MQTT未连接，无法发送");
//         }
//     }
// }
// // 有无人状态，以开关值表示
// void lv_event_device_human_switch(lv_event_t *e)
// {
//     lv_event_code_t event_code = lv_event_get_code(e);
//     lv_obj_t *target = lv_event_get_target(e);

//     if (event_code == LV_EVENT_VALUE_CHANGED)
//     {
//         // 返回 bool 类型， 开-1 ； 关-2
//         bool i = lv_obj_has_state(objects.ui_switch_device_human, LV_STATE_CHECKED);
//         deviceState.human = i;
//         Serial.println("人体感应功能: " + String(i ? "开" : "关"));
//     }
// }

// // 开门状态获取
// void lv_event_device_door_switch(lv_event_t *e)
// {
//     lv_event_code_t event_code = lv_event_get_code(e);
//     lv_obj_t *target = lv_event_get_target(e);

//     if (event_code == LV_EVENT_VALUE_CHANGED)
//     {
//         // 返回 bool 类型， 开-1 ； 关-2
//         bool i = lv_obj_has_state(objects.ui_switch_device_open, LV_STATE_CHECKED);
//         deviceState.open_state = i;
//         Serial.println("门状态: " + String(i ? "开" : "关"));
//     }
// }

// // 灯光开关回调函数 - 禁用用户操作，只用于显示
// void lv_event_device_light_switch(lv_event_t *e)
// {
//     lv_event_code_t event_code = lv_event_get_code(e);
//     lv_obj_t *target = lv_event_get_target(e);

//     if (event_code == LV_EVENT_VALUE_CHANGED)
//     {
//         // 阻止用户操作，恢复为设备状态的值
//         updateLightSwitchDisplay();
//         Serial.println("灯光开关只能通过云端控制");
//     }
// }

// void lvgl_init_scerrn_device()
// {
//     // 绑定发送按钮
//     lv_obj_add_event_cb(objects.ui_button_device_refresh, lv_event_cb_screen_device_btn_1, LV_EVENT_ALL, NULL);
//     // 绑定温度滑块
//     lv_obj_add_event_cb(objects.ui_slider_device_temp, lv_event_cb_screen_devicen_slider_1, LV_EVENT_ALL, NULL);
//     // 绑定湿度滑块
//     lv_obj_add_event_cb(objects.ui_slider_device_humi, lv_event_cb_screen_devicen_slider_2, LV_EVENT_ALL, NULL);
//     // 绑定可燃气体滑块
//     lv_obj_add_event_cb(objects.ui_slider_device_gas, lv_event_cb_screen_devicen_slider_3, LV_EVENT_ALL, NULL);
//     // 绑定人体感应开关
//     lv_obj_add_event_cb(objects.ui_switch_device_human, lv_event_device_human_switch, LV_EVENT_ALL, NULL);
//     // 绑定开门状态开关
//     lv_obj_add_event_cb(objects.ui_switch_device_open, lv_event_device_door_switch, LV_EVENT_ALL, NULL);
//     // 绑定灯光开关 - 设置为只读显示
//     lv_obj_add_event_cb(objects.ui_switch_device_light, lv_event_device_light_switch, LV_EVENT_ALL, NULL);

//     // 初始化灯光开关显示状态
//     updateLightSwitchDisplay();

//     // 可选：将灯光开关设置为不可点击，只用于显示
//     // lv_obj_clear_flag(objects.ui_switch_device_light, LV_OBJ_FLAG_CLICKABLE);
// }

// // setup中调用的初始化函数
// void screen_screen_mqtt_device_init()
// {
//     Serial.println("MQTT Device Initializing...");

//     // 记录启动时间
//     startupTime = millis();

//     // 初始化MQTT客户端
//     client.setServer(MQTT_SERVER, MQTT_PORT);
//     client.setCallback(mqttCallback);

//     // 初始化设备状态
//     deviceState.temp = 99.0;
//     deviceState.humi = 30.0;
//     deviceState.flammable = 0;
//     deviceState.human = false;
//     deviceState.light = false;
//     deviceState.open_state = false;

//     mqttInitialized = true;
//     Serial.println("MQTT Device initialized with default state");

//     lvgl_init_scerrn_device();

//     // 初始化倒计时显示为20
//     lv_label_set_text(objects.ui_label_device_time_1, "20");
// }

// // 放在LOOP的无延时非阻塞循环函数中
// void screen_screen_mqtt_device_loop()
// {
//     // 检查是否已初始化
//     if (!mqttInitialized)
//     {
//         return;
//     }

//     // 检查WiFi连接状态
//     if (WiFi.status() != WL_CONNECTED)
//     {
//         if (mqttConnected)
//         {
//             Serial.println("WiFi disconnected, MQTT connection lost");
//             mqttConnected = false;
//         }
//         return;
//     }

//     // 软件定时器1：等待10秒后再开始MQTT连接
//     static uint32_t init_timer = 0;
//     static bool startup_delay_passed = false;

//     if (!startup_delay_passed)
//     {
//         if ((uint32_t)(millis() - startupTime) > 10000)
//         {
//             startup_delay_passed = true;
//             Serial.println("Startup delay passed, starting MQTT connection...");
//         }
//         else
//         {
//             return; // 10秒等待期内不进行MQTT操作
//         }
//     }

//     // MQTT连接管理
//     if (!client.connected())
//     {
//         if (mqttConnected)
//         {
//             Serial.println("MQTT connection lost, attempting to reconnect...");
//             mqttConnected = false;
//         }
//         mqttReconnect();
//     }
//     else
//     {
//         client.loop();
//     }

//     // 软件定时器2：每隔20秒发送设备状态
//     static uint32_t publish_timer = 0;

//     // 更新倒计时显示
//     unsigned long currentTime = millis();
//     int remainingTime = 20000 - (currentTime - publish_timer);
//     if (remainingTime < 0)
//         remainingTime = 0;
//     int seconds = remainingTime / 1000;

//     // 只有当秒数变化时才更新显示，减少LVGL刷新频率
//     static int lastSeconds = -1;
//     if (seconds != lastSeconds)
//     {
//         lastSeconds = seconds;
//         lv_label_set_text_fmt(objects.ui_label_device_time_1, "%d", seconds);
//     }

//     if ((uint32_t)(currentTime - publish_timer) > 20000)
//     {
//         publish_timer = currentTime;
//         if (client.connected())
//         {
//             publishDeviceState();
//         }
//         // 重置倒计时显示为20
//         lv_label_set_text_fmt(objects.ui_label_device_time_1, "20");
//     }
// }