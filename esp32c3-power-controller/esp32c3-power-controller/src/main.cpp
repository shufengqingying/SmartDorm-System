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

#define DEFAULT_PIN_STATE 1023 // 开机默认引脚电平
#define PWM_MAX_VALUE 1023     // PWM最大值限制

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

    // 随机延时100-1000ms，防止多个设备同时回复时UDP数据包冲突
    delay(random(100, 1000));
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

  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  analogWrite(4, DEFAULT_PIN_STATE);
  analogWrite(5, DEFAULT_PIN_STATE);
  analogWrite(6, DEFAULT_PIN_STATE);
  analogWrite(7, DEFAULT_PIN_STATE);

  //==--==|初始化WiFi|==--==//
  wifiMulti.addAP(ssid1, password1);
  wifiMulti.addAP(ssid2, password2);
  wifiMulti.addAP(ssid3, password3);

  WiFi.mode(WIFI_STA);
  // WiFi.begin(ssid, password);//警告：由wifiMulti.run()负责连接WiFi和保持连接，所以不使用这句，不能共存

  Serial.println("Connecting Wifi...");
  while (wifiMulti.run() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(500);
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
}
