#include "smart_terminal.h" // 智能终端头文件
//==--==|系统库|==--==//
#include <WiFi.h>
#include <WiFiMulti.h> // 列表WiFi连接库

//==--==|个人工具库|==--==//
#include "SF_HeartLink.h" //网络心跳管理库
#include "SF_UDP_ESP32.h" //UDP通讯库

//====================|WiFi网络设置|====================//

const char *ssid1 = "SFQY";
const char *password1 = "123456789";

const char *ssid2 = "ABCD";
const char *password2 = "123456789";

const char *ssid3 = "CMCC-ttzT-";
const char *password3 = "usue9745-";

// 用于 AP 模式（ESP32 自建热点）
const char *ap_ssid = "SmartDorm_Control";
const char *ap_password = "123456789";

uint16_t localPort = 54321;         // 定义端口
IPAddress local_IP(192, 168, 1, 1); // 设置固定的IP地址
IPAddress gateway(192, 168, 1, 1);  // 设置默认网关
IPAddress subnet(255, 255, 255, 0); // 设置子网掩码

WiFiMulti wifiMulti; // WiFiMulti对象，用于管理多个WiFi连接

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
  // Serial.printf("心跳包传输回调函数被调用: 数据:%s, 设备数量:%d, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), number, type.c_str(), ip.toString().c_str(), mac.c_str());
  // 设备类型为ALL_DEVICES时，表示库定时自动调用的广播心跳包，需要自己实现广播功能，默认广播地址可在cpp文件中查看和修改
  // 默认广播地址定义
  // BROADCAST_IP(255, 255, 255, 255);
  // BROADCAST_MAC = "FF:FF:FF:FF:FF:FF";
  if (type == "ALL_DEVICES")
  {
    uint8_t is_sent_success = 0;

    // 请求心跳
    SF_HeartLink_Error sendResult = heartLink.sendToDeviceType("serial_port_device", "Im_host_box");
    if (sendResult == SF_HEARTLINK_ERROR_SEND_SUCCESS)
    {
      is_sent_success = 1;
    }

    // 请求心跳
    sendResult = heartLink.sendToDeviceType("light_box", "Im_host_box");
    if (sendResult == SF_HEARTLINK_ERROR_SEND_SUCCESS)
    {
      is_sent_success = 1;
    }

    // 请求心跳
    sendResult = heartLink.sendToDeviceType("quad_power_box", "Im_host_box");
    if (sendResult == SF_HEARTLINK_ERROR_SEND_SUCCESS)
    {
      is_sent_success = 1;
    }

    // 请求心跳
    sendResult = heartLink.sendToDeviceType("outdoor_sensor_box", "Im_host_box");
    if (sendResult == SF_HEARTLINK_ERROR_SEND_SUCCESS)
    {
      is_sent_success = 1;
    }

    // 如果没有任何设备响应，则发送到默认广播地址
    if (!is_sent_success)
    {
      sf_udp.sendData(localPort, "Im_host_box", TCPIP_ADAPTER_IF_AP);
      Serial.printf("广播数据包:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
    }

    // 在此实现广播数据包发送逻辑，例如使用UDP向广播地址发送数据
    // Serial.printf("广播数据包:->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());
    return SF_HEARTLINK_ERROR_SEND_SUCCESS; // 或者发送失败SF_HEARTLINK_ERROR_SEND_FAIL
  }

  // 其他情况直接向指定IP和MAC地址发送数据包,对于向多个同类型设备发送信息，回调函数会无延时调用多次，请自行处理发送间隔
  else
  {
    sf_udp.sendData(localPort, data.c_str(), TCPIP_ADAPTER_IF_AP, ip.toString());
    Serial.printf("发送数据包->数据:%s, 设备类型:%s, 目标IP:%s, 目标MAC:%s\r\n", data.c_str(), type.c_str(), ip.toString().c_str(), mac.c_str());

    vTaskDelay(pdMS_TO_TICKS(50));          // 避免发送过快导致数据包丢失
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
  Serial.println(data);
  // sf_parse.pushCircularBuffer(data); // 将数据放入环形缓冲区

  IPAddress ip_;
  ip_.fromString(remoteIp);
  String mac = "0"; // UDP信息不包含MAC地址，置0

  // 如果收到设备心跳请求
  if (data == "serial_port_device")
  {
    heartLink.inspectDevice(data, ip_, mac); // 添加或者更新设备列表
    Serial.printf("发现无线串口模块，IP:%s\r\n", remoteIp.c_str());
    return;
  }
  else if (data == "light_box")
  {
    heartLink.inspectDevice(data, ip_, mac); // 添加或者更新设备列表
    Serial.printf("发现单路灯光控制模块，IP:%s\r\n", remoteIp.c_str());
    return;
  }
  else if (data == "quad_power_box")
  {
    heartLink.inspectDevice(data, ip_, mac); // 添加或者更新设备列表
    Serial.printf("发现四路开关模块，IP:%s\r\n", remoteIp.c_str());
    return;
  }
  else if (data == "outdoor_sensor_box")
  {
    heartLink.inspectDevice(data, ip_, mac); // 添加或者更新设备列表
    Serial.printf("发现户外传感器模块，IP:%s\r\n", remoteIp.c_str());
    return;
  }
}

void network_setup()
{
  //==--==|初始化WiFi|==--==//
  wifiMulti.addAP(ssid1, password1);
  wifiMulti.addAP(ssid2, password2);
  wifiMulti.addAP(ssid3, password3);

  WiFi.softAPConfig(local_IP, gateway, subnet); // 设置静态IP、网关和子网掩码

  WiFi.mode(WIFI_AP_STA);
  // WiFi.begin(ssid, password);//警告：由wifiMulti.run()负责连接WiFi和保持连接，所以不使用这句，不能共存

  WiFi.softAP(ap_ssid, ap_password); // 使用专门为AP定义的SSID和密码

  Serial.println("Connecting Wifi...");
  if (wifiMulti.run() == WL_CONNECTED)
  {
    Serial.println("");
    Serial.println("WiFi connected");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());
  }

  Serial.println("AP IP address: ");
  Serial.println(WiFi.softAPIP()); // 打印AP的IP地址，方便其他设备连接

  //==--==|初始化工具库|==--==//
  heartLink.begin(onTransmit);
  sf_udp.begin(localPort, udpDataCallback); // UDP通讯库
}

void network_update()
{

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

    // 把这个也放这里吧
    if (wifiMulti.run() != WL_CONNECTED)
    {
      Serial.println("WiFi not connected!");
    }
  }
}
