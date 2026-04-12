#include "SF_Log.h"
#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

// 日志标签
#define LOG_TAG "POWER-CONTROL"

#if ENABLE_LOG_INFO
#define LOG_INFO(fmt, ...) SF_Log_Info(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(fmt, ...) \
  do                       \
  {                        \
  } while (0)
#endif

#if ENABLE_LOG_WARN
#define LOG_WARN(fmt, ...) SF_Log_Warn(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(fmt, ...) \
  do                       \
  {                        \
  } while (0)
#endif

#if ENABLE_LOG_ERROR
#define LOG_ERROR(fmt, ...) SF_Log_Error(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_ERROR(fmt, ...) \
  do                        \
  {                         \
  } while (0)
#endif

#if ENABLE_LOG_DEBUG
#define LOG_DEBUG(fmt, ...) SF_Log_Debug(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(fmt, ...) \
  do                        \
  {                         \
  } while (0)
#endif

/*
本程序为SmartDorm智能宿舍项目的ESP32-C3四路开关模块
设备类型标识 quad_power_box
主机类型标识 Im_host_box

Im_host_box
{
  "power": {
    "ch0": "0",
    "ch1": "0",
    "ch2": "0",
    "ch3": "0"
  }
}
*/

#include <Arduino.h>

//==--==|系统库|==--==//
#include <WiFi.h>
#include <WiFiMulti.h>  // 列表WiFi连接库
#include <ArduinoOTA.h> // OTA远程升级库
#include <Arduino_json.h>

//==--==|个人工具库|==--==//
#include "SF_HeartLink.h" //网络心跳管理库
#include "SF_UDP_ESP32.h" //UDP通讯库
#include "SF_button.h"

#define DEFAULT_PIN_STATE 0 // 开机默认引脚电平
#define PWM_MAX_VALUE 1023  // PWM最大值限制

// 通道引脚定义
#define CHANNEL1_PIN 4
#define CHANNEL2_PIN 5
#define CHANNEL3_PIN 6
#define CHANNEL4_PIN 7

// 按键引脚定义
#define BUTTON_PIN 0

#define MAX_DEVICE_REGISTRY 1 // 设备注册表最大数量
struct SmartTerminalDevice
{
  uint8_t isActive;  // 注册标志
  String deviceType; // 设备类型
  String macAddress; // MAC地址
  String ipAddress;  // IP地址（实时更新）
};
SmartTerminalDevice deviceRegistry[MAX_DEVICE_REGISTRY]; // 设备注册表

/**
 * @brief 添加设备到注册表
 * @param deviceType 设备类型字符串
 * @param macAddress MAC地址字符串
 * @return true 添加成功，false 添加失败（注册表已满）
 */
bool device_registry_add(const String &deviceType, const String &macAddress)
{
  // 从0开始遍历注册表，寻找空闲位置
  for (int i = 0; i < MAX_DEVICE_REGISTRY; i++)
  {
    if (deviceRegistry[i].isActive == 0)
    {
      deviceRegistry[i].isActive = 1;
      deviceRegistry[i].deviceType = deviceType;
      deviceRegistry[i].macAddress = macAddress;
      return true;
    }
  }
  // 注册表已满
  return false;
}

/**
 * @brief 从注册表中删除设备
 * @param macAddress 要删除设备的MAC地址字符串
 */
void device_registry_remove(const String &macAddress)
{
  for (int i = 0; i < MAX_DEVICE_REGISTRY; i++)
  {
    if (deviceRegistry[i].isActive == 1 && deviceRegistry[i].macAddress == macAddress)
    {
      deviceRegistry[i].isActive = 0;
      deviceRegistry[i].deviceType = "";
      deviceRegistry[i].macAddress = "";
      return;
    }
  }
}

/**
 * @brief 查询设备是否在注册表中且处于活跃状态
 * @param macAddress 要查询设备的MAC地址字符串
 * @return true 设备存在且活跃，false 设备不存在或不活跃
 */
bool device_registry_is_active(const String &macAddress)
{
  for (int i = 0; i < MAX_DEVICE_REGISTRY; i++)
  {
    if (deviceRegistry[i].isActive == 1 && deviceRegistry[i].macAddress == macAddress)
    {
      return true;
    }
  }
  return false;
}

/**
 * @brief 根据MAC地址查询设备类型
 * @param macAddress 要查询设备的MAC地址字符串
 * @return 设备类型字符串，如果设备不存在或不活跃则返回 "UNKNOWN"
 */
String device_registry_get_type(const String &macAddress)
{
  for (int i = 0; i < MAX_DEVICE_REGISTRY; i++)
  {
    if (deviceRegistry[i].isActive == 1 && deviceRegistry[i].macAddress == macAddress)
    {
      if (deviceRegistry[i].deviceType != NULL && deviceRegistry[i].deviceType.length() > 0)
      {
        return deviceRegistry[i].deviceType;
      }
      else
      {
        return "UNKNOWN";
      }
    }
  }
  return "UNKNOWN";
}

uint8_t myReadPin_1(uint16_t gpio);                                                         // 这个回调函数中传回GPIO状态，或是其他虚拟按键
void handle_button1_events(SF_Button_Event event);                                          // 这个回调函数会返回按键的状态信息
void handle_button1_edge_detection();                                                       // 这个回调函数在按键触发边沿变化时调用一次
                                                                                            //  参数含义:引脚编号、3个回调函数、引脚模式（1上拉/0下拉，默认上拉），不需要时填入NULL
SF_Button btn1(0, myReadPin_1, handle_button1_events, handle_button1_edge_detection, true); // 创建按键并且绑定到引脚
void handle_button1_events(SF_Button_Event event)
{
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
    break;

  case BUTTON_LONG_PRESS_END:
    Serial.print("按键长按结束,时间为: ");
    Serial.print(btn1.currentPressTime()); // 返回按键被按下到放开的完整时间
    Serial.println(" ms");
    break;

  default:
    // 处理单击事件（点击次数为1）
    if ((int16_t)event == 1) // BUTTON_SINGLE_CLICK = 1
    {
      Serial.println("检测到单击事件");

      // 获取当前按键状态（翻转后的状态）
      uint8_t currentState = btn1.getState();

      // 根据当前状态设置所有PWM引脚
      int pwmValue = 0;
      if (currentState == 1) // 如果状态为1，全开
      {
        pwmValue = PWM_MAX_VALUE; // 1023，全开
        Serial.println("全开所有通道");
      }
      else // 状态为0，全关
      {
        pwmValue = 0; // 全关
        Serial.println("全关所有通道");
      }

      // 设置四个PWM通道
      analogWrite(4, pwmValue);
      analogWrite(5, pwmValue);
      analogWrite(6, pwmValue);
      analogWrite(7, pwmValue);

      Serial.printf("当前按键状态: %d, 设置PWM值: %d\n", currentState, pwmValue);
      Serial.print("按键的点击次数为:");
      Serial.println((int16_t)event);
    }
    else
    {
      // 其他点击次数（双击等）
      Serial.print("按键的点击次数为:");
      Serial.println((int16_t)event);
    }
  }
  // Serial.print("当前按键记录状态为: ");  //每次单击后翻转 用一个变量记住翻转后的状态
  // Serial.println(btn1.getState());
}
void handle_button1_edge_detection()
{
  // 按键引脚触发边沿时调用此回调函数
  // Serial.println("按键被按下");
}
// 自定义引脚读取函数
uint8_t myReadPin_1(uint16_t gpio)
{
  // 这里可以实现任意逻辑，例如：
  return digitalRead(gpio);
}

//====================|WiFi网络设置|====================//

const char *ssid1 = "ABCD";
const char *password1 = "123456789";

const char *ssid2 = "SmartDorm_Control";
const char *password2 = "123456789";

const char *ssid3 = "CMCC-ttzT——";
const char *password3 = "usue9745——";

uint16_t localPort = 54321; // 定义端口
WiFiMulti wifiMulti;        // WiFiMulti对象，用于管理多个WiFi连接
//====================|网络心跳管理设置|====================//

/*
所有模块ALL_DEVICES
未知模块UNKNOWN
主机Im_host_box
无线串口模块serial_port_device
单路灯光控制模块light_box
四路开关模块quad_power_box
四路开关主机Im_quad_power_box_host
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
    Serial.printf("广播数据包:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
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

    // 双向注册
    heartLink.inspectDevice(data, ip_, mac);                     // 添加或者更新设备列表
    heartLink.sendToDeviceType("Im_host_box", "quad_power_box"); // 向列表中的所有Im_host_box设备发送我是quad_power_box设备的消息
    Serial.println("已响应Im_host_box的注册广播心跳请求");
    return;
  }

  // 如果收到设备的指定心跳请求
  else if (data == "Im_host_box" && localIp == WiFi.localIP().toString())
  {
    // 更新双方设备列表
    heartLink.inspectDevice(data, ip_, mac);                     // 添加或者更新设备列表
    heartLink.sendToDeviceType("Im_host_box", "quad_power_box"); // 向列表中的所有Im_host_box设备发送我是quad_power_box设备的消息
    Serial.println("已响应Im_host_box的单向心跳请求");
    return;
  }
  else
  {
    // 处理和回复控制指令
    // 尝试解析JSON控制指令
    JSONVar jsonData = JSON.parse(data);

    // 检查JSON解析是否成功
    if (JSON.typeof(jsonData) == "undefined")
    {
      Serial.println("JSON解析失败,忽略此消息");
      return;
    }

    // 检查是否存在power对象
    if (jsonData.hasOwnProperty("power"))
    {
      JSONVar powerObj = jsonData["power"];

      // 存储各通道的PWM值和GPIO状态
      int ch0PWM = 0, ch1PWM = 0, ch2PWM = 0, ch3PWM = 0;

      // 解析四个通道的PWM值并控制GPIO
      if (powerObj.hasOwnProperty("ch0"))
      {
        ch0PWM = atoi((const char *)powerObj["ch0"]);
        // 范围限定，确保不超过最大值
        if (ch0PWM > PWM_MAX_VALUE)
        {
          ch0PWM = PWM_MAX_VALUE;
        }
        // 使用analogWrite直接输出PWM值，范围0-1023
        analogWrite(4, ch0PWM);
        Serial.printf("通道0: PWM值=%d\n", ch0PWM);
      }

      if (powerObj.hasOwnProperty("ch1"))
      {
        ch1PWM = atoi((const char *)powerObj["ch1"]);
        // 范围限定，确保不超过最大值
        if (ch1PWM > PWM_MAX_VALUE)
        {
          ch1PWM = PWM_MAX_VALUE;
        }
        analogWrite(5, ch1PWM);
        Serial.printf("通道1: PWM值=%d\n", ch1PWM);
      }

      if (powerObj.hasOwnProperty("ch2"))
      {
        ch2PWM = atoi((const char *)powerObj["ch2"]);
        // 范围限定，确保不超过最大值
        if (ch2PWM > PWM_MAX_VALUE)
        {
          ch2PWM = PWM_MAX_VALUE;
        }
        analogWrite(6, ch2PWM);
        Serial.printf("通道2: PWM值=%d\n", ch2PWM);
      }

      if (powerObj.hasOwnProperty("ch3"))
      {
        ch3PWM = atoi((const char *)powerObj["ch3"]);
        // 范围限定，确保不超过最大值
        if (ch3PWM > PWM_MAX_VALUE)
        {
          ch3PWM = PWM_MAX_VALUE;
        }
        analogWrite(7, ch3PWM);
        Serial.printf("通道3: PWM值=%d\n", ch3PWM);
      }

      Serial.println("控制指令执行完成");

      // 构建回复消息
      String response = "success ";
      // response += "ch0:" + String(ch0PWM) + ":" + String(ch0State) + " ";
      // response += "ch1:" + String(ch1PWM) + ":" + String(ch1State) + " ";
      // response += "ch2:" + String(ch2PWM) + ":" + String(ch2State) + " ";
      // response += "ch3:" + String(ch3PWM) + ":" + String(ch3State);

      // 向控制指令发送方回复状态
      // sf_udp.sendData(localPort, response.c_str(), TCPIP_ADAPTER_IF_STA, remoteIp);

      Serial.println("已发送状态回复: " + response);
    }
    else
    {
      Serial.println("JSON中未找到power对象，忽略此消息");
    }
  }
}

void ota_init()
{
  ArduinoOTA.setHostname("Quad_power_box");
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

void setup()
{
  Serial.begin(115200);

  pinMode(CHANNEL1_PIN, OUTPUT);
  pinMode(CHANNEL2_PIN, OUTPUT);
  pinMode(CHANNEL3_PIN, OUTPUT);
  pinMode(CHANNEL4_PIN, OUTPUT);

  analogWrite(CHANNEL1_PIN, DEFAULT_PIN_STATE);
  analogWrite(CHANNEL2_PIN, DEFAULT_PIN_STATE);
  analogWrite(CHANNEL3_PIN, DEFAULT_PIN_STATE);
  analogWrite(CHANNEL4_PIN, DEFAULT_PIN_STATE);

  pinMode(BUTTON_PIN, INPUT_PULLUP); // 将按键引脚设置为输入上拉模式

  //==--==|初始化WiFi|==--==//
  wifiMulti.addAP(ssid1, password1);
  wifiMulti.addAP(ssid2, password2);
  wifiMulti.addAP(ssid3, password3);

  WiFi.mode(WIFI_STA);
  // WiFi.begin(ssid, password);//警告：由wifiMulti.run()负责连接WiFi和保持连接，所以不使用这句，不能共存

  Serial.println("Connecting Wifi...");

  if (wifiMulti.run(10000) == WL_CONNECTED) // 10秒超时
  {
    LOG_INFO("WiFi连接成功");
  }
  else
  {
    LOG_WARN("WiFi连接失败");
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
}

void loop()
{
  ArduinoOTA.handle();
  if (wifiMulti.run() != WL_CONNECTED)
  {
    Serial.println("WiFi not connected!");
    delay(1000);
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

  // 1khz的按键检测频率足够应付大多数场景，提高轮询速度可以增加灵敏度，但是也增加CPU负担
  // 非阻塞软件定时器 1ms
  static uint32_t time_1ms;
  if ((uint32_t)(millis() - time_1ms) >= 1)
  {
    time_1ms = millis();

    SF_Button_Error err;
    err = btn1.run(); // 轮询按键,可以放到1ms软件定时器或者硬件定时器回调函数里

    if (err != SF_BUTTON_ERROR_NONE)
    {
      switch (err)
      {
      case SF_BUTTON_ERROR_READ_CALLBACK_NULL:
        Serial.println("错误：按键读取回调函数为空");
        break;

      case SF_BUTTON_ERROR_INVALID_PIN_VALUE:
        Serial.println("错误：按键读取回调函数返回值非法(只能是0、1)");
        break;

      case SF_BUTTON_ERROR_CLICK_COUNT_OVERFLOW:
        Serial.println("错误：按键点按次数超过设置的最大值");
        break;

      default:
        Serial.print("未知错误代码: ");
        Serial.println(err);
        break;
      }
    } // end err
  } // end time 1
}
