#include "light_controller.h"

#include <Arduino.h>
#define BLINKER_WIFI // WIFI连接模式
// #define BLINKER_WIFI_MULTI // 有bug暂时用不了
#include <Blinker.h> //点灯科技库

#include "SF_Parsing.h"
#include "peripheral_manager.h" // 外设控制头文件

/*
    注：由于点灯科技特殊的库文件架构，所有东西都得在单一文件内使用
    所以只能单独连接和管理WiFi，而不能集中到 network.cpp 文件内
*/
char auth[] = "d46059c12697";

// const char *ssid_ = "CMCC-ttzT";
// const char *password_ = "usue9745";

const char *ssid_ = "ABCD";
const char *password_ = "123456789";

// 在 blinker.cpp 文件顶部添加
#include <cstdint>

// 点灯科技配置结构体
struct BlinkerConfig
{
    // 功能开关状态
    struct
    {
        uint8_t lightControl;   // 光敏电阻阈值控制开关（原 buttonLight）
        uint8_t servoDebugMode; // 舵机角度调试模式（原 switch_servo_mode）
        uint8_t blinkerEnabled; // 点灯科技总开关状态（新增）
    } switches;

    // 传感器上传配置
    struct
    {
        uint32_t uploadInterval; // 数据上传间隔（秒）（原 data_upload_time）
        uint8_t lightThreshold;  // 光敏电阻阈值（原 light_threshold）

    } sensorConfig;

    // 显示配置
    struct
    {
        uint8_t infoDisplayMode; // 信息显示模式（原 blinkerConfig.displayConfig.infoDisplayMode）
    } displayConfig;
};

// 全局配置实例
BlinkerConfig blinkerConfig = {
    .switches = {
        .lightControl = false,   // 默认关闭
        .servoDebugMode = false, // 默认关闭
        .blinkerEnabled = true   // 默认开启
    },
    .sensorConfig = {
        .uploadInterval = 8000, //
        .lightThreshold = 20    // 默认20
    },
    .displayConfig = {
        .infoDisplayMode = 1 // 默认显示NTP时间
    } //
};

/********************不需要反馈状态的按键********************/
void heartbeat();             // 心跳包
void SF_Senser_Data_return(); // 传感器
void text_data_call();        // 文字内容
#if 1
// 数据刷新按钮
char *heart_tap_ = const_cast<char *>("heart_tap");
void heart_tap_callback(const String &state);            // 声明函数
BlinkerButton heart_tap(heart_tap_, heart_tap_callback); // 创建组件
void heart_tap_callback(const String &state)             // 回调函数
{
    if (state == "tap")
    {
        heartbeat();             // 心跳包
        SF_Senser_Data_return(); // 传感器
        text_data_call();        // 文字内容
        // Serial.println("刷新");
    }
}

// // 数据保存按钮
// char *Button10_ = const_cast<char *>("save");
// void Button_Save_callback(const String &state);          // 声明函数
// BlinkerButton Button10(Button10_, Button_Save_callback); // 创建组件
// void Button_Save_callback(const String &state)           // 回调函数
// {
//     if (state == "tap")
//     {
//         // Serial.print("数据已经保存");
//         // 保存数据到Flash
//         // save_system_data();
//     }
// }

// // 异常断电，手动格式化Flash按钮
// char *Flash_RT_ = const_cast<char *>("flash_rt");
// void Flash_RT_callback(const String &state);          // 声明函数
// BlinkerButton Flash_RT(Flash_RT_, Flash_RT_callback); // 创建组件
// void Flash_RT_callback(const String &state)           // 回调函数
// {
//     if (state == "tap")
//     {
//         // Serial.println("Flash格式化开始");
//         // // SPIFFS.format(); // 格式化SPIFFS
//         // Serial.println("Flash格式化完成");
//     }
// }

// 总按键，关闭所有设备
void switch_callback(const String &state)
{
    if (state == "off")
    {
        // 关闭所有设备

        // 舵机
        Serial.println("[舵机控制] 接收到关灯指令");
        servo_control_light(LIGHT_CMD_TURN_OFF);
        Serial.println("[舵机控制] 关灯操作完成");
    }

    Blinker.delay(1000);
    BUILTIN_SWITCH.print("on");
}

#endif
/********************需要反馈状态的按键********************/
#if 1
// 控制舵机开
char *light_on_ = const_cast<char *>("light_on");
void light_on_callback(const String &state);          // 声明函数
BlinkerButton light_on(light_on_, light_on_callback); // 创建组件
void light_on_callback(const String &state)           // 回调函数
{
    if (state == "tap")
    {
        light_on.color("#fabdcc"); // 图标的颜色
        light_on.print("off");     // 将开关变为关闭状态

        Serial.println("[舵机控制] 接收到开灯指令");
        servo_control_light(LIGHT_CMD_TURN_ON);
        Serial.println("[舵机控制] 开灯操作完成");
    }
}
// 舵机控制按键 心跳包反馈
void heart_update_light_on()
{
    light_on.color("#fabdcc"); // 图标的颜色
    light_on.print("off");
}

// 控制舵机关
char *light_off_ = const_cast<char *>("light_off");
void light_off_callback(const String &state);            // 声明函数
BlinkerButton light_off(light_off_, light_off_callback); // 创建组件
void light_off_callback(const String &state)             // 回调函数
{
    if (state == "tap")
    {
        light_off.color("#fabdcc"); // 图标的颜色
        light_off.print("off");     // 将开关变为打开状态
        Serial.println("[舵机控制] 接收到关灯指令");
        servo_control_light(LIGHT_CMD_TURN_OFF);
        Serial.println("[舵机控制] 关灯操作完成");
    }
}
// 舵机控制按键 心跳包反馈
void heart_update_light_off()
{
    light_off.color("#fabdcc"); // 图标的颜色
    light_off.print("off");
}

// 控制光敏电阻是否开启阈值
char *control_ = const_cast<char *>("control");
void control_callback(const String &state);        // 声明函数
BlinkerButton control(control_, control_callback); // 创建组件
void control_callback(const String &state)         // 回调函数
{
    if (state == "on")
    {
        control.color("#fabdcc"); // 图标的颜色
        control.print("on");      // 将开关变为关闭状态

        blinkerConfig.switches.lightControl = 1; // 传递按钮状态
    }
    else if (state == "off")
    {
        control.color("#646363");                // 图标的颜色
        control.print("off");                    // 将开关变为打开状态
        blinkerConfig.switches.lightControl = 0; // 传递按钮状态
    }
}
// 光敏电阻控制灯功能 按键心跳包反馈
void heart_update_control()
{
    if (blinkerConfig.switches.lightControl == 1)
    {
        // control.text("已打开");
        control.color("#fabdcc"); // 图标的颜色
        control.print("on");
    }
    else if (blinkerConfig.switches.lightControl == 0)
    {
        // control.text("已关闭");
        control.color("#646363"); // 图标的颜色
        control.print("off");
    }
}

#endif
/********************在这里定义滑块********************/

// 定义数据上传时间
char *update_ = const_cast<char *>("update");
void slider_data_update_callback(int32_t value);
BlinkerSlider update(update_, slider_data_update_callback);
void slider_data_update_callback(int32_t value)
{
    if (value < 2)
    {
        update.color("#fabdcc"); // 改变滑条颜色
    }
    else if (value >= 2 && value <= 4)
    {
        update.color("#ffaabe"); // 改变滑条颜色
    }
    else if (value > 4)
    {
        update.color("#ffaad5"); // 改变滑条颜色
    }

    // 限制范围,1秒-60秒
    if (value < 1)
    {
        value = 1;
    }
    else if (value > 60)
    {
        value = 60;
    }
    update.print(value);

    blinkerConfig.sensorConfig.uploadInterval = value; // 记录数值
}
// 用于心跳包反馈数据
void heart_update_update()
{
    if (blinkerConfig.sensorConfig.uploadInterval < 2)
    {
        update.color("#fabdcc"); // 改变滑条颜色
    }
    else if (blinkerConfig.sensorConfig.uploadInterval >= 2 && blinkerConfig.sensorConfig.uploadInterval <= 4)
    {
        update.color("#ffaabe"); // 改变滑条颜色
    }
    else if (blinkerConfig.sensorConfig.uploadInterval > 4)
    {
        update.color("#ffaad5"); // 改变滑条颜色
    }
    update.print(blinkerConfig.sensorConfig.uploadInterval); // 数据刷新时间
}

// 光敏电阻阈值设置
char *lightTh_ = const_cast<char *>("lightTh");
void lightTh_callback(int32_t value);
BlinkerSlider lightTh(lightTh_, lightTh_callback);
void lightTh_callback(int32_t value)
{
    if (value < 10)
    {
        lightTh.color("#fabdcc"); // 改变滑条颜色
    }
    else if (value >= 10 && value <= 30)
    {
        lightTh.color("#ffaabe"); // 改变滑条颜色
    }
    else if (value > 30)
    {
        lightTh.color("#ffaad5"); // 改变滑条颜色
    }
    lightTh.print(value);

    blinkerConfig.sensorConfig.lightThreshold = float(value);
}
// 心跳包反馈数据
void heart_update_lightTh()
{

    if (blinkerConfig.sensorConfig.lightThreshold < 10)
    {
        lightTh.color("#fabdcc"); // 改变滑条颜色
    }
    else if (blinkerConfig.sensorConfig.lightThreshold >= 10 && blinkerConfig.sensorConfig.lightThreshold <= 30)
    {
        lightTh.color("#ffaabe"); // 改变滑条颜色
    }
    else if (blinkerConfig.sensorConfig.lightThreshold > 30)
    {
        lightTh.color("#ffaad5"); // 改变滑条颜色
    }
    lightTh.print(blinkerConfig.sensorConfig.lightThreshold); // 烟雾阈值
}

// 用于输入框开启舵机角度调试功能
uint8_t switch_servo_mode = 0;
uint8_t serve_angle = 0;

// 舵机角度自定义
char *Serve__ = const_cast<char *>("servo");
void Serve__callback(int32_t value);
BlinkerSlider Serve_(Serve__, Serve__callback);
void Serve__callback(int32_t value)
{
    if (value < 60)
    {
        Serve_.color("#fabdcc"); // 改变滑条颜色
    }
    else if (value >= 60 && value <= 120)
    {
        Serve_.color("#ffaabe"); // 改变滑条颜色
    }
    else if (value > 120)
    {
        Serve_.color("#ffaad5"); // 改变滑条颜色
    }
    Serve_.print(value);

    // 如果开启了功能
    if (switch_servo_mode)
    {
        if (value >= 0 && value <= 180)
        {

            // Serial.printf("当前舵机角度为: %d \n", value);
            servo_set_angle((servo_angle_t)value);
            serve_angle = value;
        }
    }
}
// 心跳包反馈数据
void heart_update_Serve_()
{
    if (serve_angle < 60)
    {
        Serve_.color("#fdadc1ff"); // 改变滑条颜色
    }
    else if (serve_angle >= 60 && serve_angle <= 120)
    {
        Serve_.color("#ffaabe"); // 改变滑条颜色
    }
    else if (serve_angle > 120)
    {
        Serve_.color("#ffaad5"); // 改变滑条颜色
    }
    Serve_.print(serve_angle);
}

/********************在这里定义数值组件********************/

// 定义数值组件
char *Temp_ = const_cast<char *>("tem");
char *Humi_ = const_cast<char *>("hum");
char *Ligt_ = const_cast<char *>("Light");

BlinkerNumber Temp(Temp_); // 温度
BlinkerNumber Humi(Humi_); // 湿度
BlinkerNumber Ligt(Ligt_); // 烟雾

// 心跳包
void heartbeat()
{
    // 文字显示
    text_data_call();

    // 传感器数值上传
    float temp, hum, light;
    if (sht40_get_temperature(&temp) == SENSOR_OK)
        Temp.print(temp);
    if (sht40_get_humidity(&hum) == SENSOR_OK)
        Humi.print(hum);
    if (bh1750_get_light_level(&light) == SENSOR_OK)
        Ligt.print(light);

    // 反馈滑块数据
    heart_update_update();
    heart_update_lightTh();
    heart_update_Serve_();

    /********************按钮状态反馈********************/

    BUILTIN_SWITCH.print("on"); // 总按键反馈
    heart_update_light_on();
    heart_update_light_off();
    heart_update_control();
}

// 可调速度的传感器数据上传
void SF_Senser_Data_return()
{
    float temp, hum, light;
    if (sht40_get_temperature(&temp) == SENSOR_OK)
        Temp.print(temp);
    if (sht40_get_humidity(&hum) == SENSOR_OK)
        Humi.print(hum);
    if (bh1750_get_light_level(&light) == SENSOR_OK)
        Ligt.print(light);
}

/********************在这里定义文字组件********************/

// 定义文字组件用于上传信息

char *sys_tip_ = const_cast<char *>("sys");
char *ntp_tip_ = const_cast<char *>("ntp");
char *lgt_tip_ = const_cast<char *>("lgt");
BlinkerText sys_tip(sys_tip_); // 设备运行时间信息
BlinkerText ntp_tip(ntp_tip_); // NTP时间
BlinkerText lgt_tip(lgt_tip_); // 光线强度

uint32_t time_ip = 0;

uint8_t light_warning = 1;
// 文字信息上传
void text_data_call()
{
    // 显示默认的信息
    if (blinkerConfig.displayConfig.infoDisplayMode == 1)
    {
        // 显示默认信息，NTP时间
        // 光照强度警告
        if (light_warning)
        {
            lgt_tip.print("光线强度正常");
        }
        else
        {
            lgt_tip.color("#FF0000"); // 红色
            lgt_tip.print("光线强度低于阈值");
        }

        // 显示运行时间
        unsigned long currentMillis = millis();                 // 获取当前的毫秒数
        unsigned long totalTime = currentMillis / 1000;         // 转换为秒
        unsigned long days = totalTime / (24 * 3600);           // 计算天数
        unsigned long hours = (totalTime % (24 * 3600)) / 3600; // 计算小时数
        unsigned long minutes = (totalTime % 3600) / 60;        // 计算分钟数
        char A[100];

        sprintf(A, "系统已正常运行:%lu天:%lu时:%lu分", days, hours, minutes);
        sys_tip.print(A);

        // 显示NTP时间
        int8_t month_ = Blinker.month();   // 月
        int8_t mday_ = Blinker.mday();     // 日
        int8_t hour_ = Blinker.hour();     // 时
        int8_t minute_ = Blinker.minute(); // 分
        int8_t wday_ = Blinker.wday();     // 星期， 0-6(依次为周日/一/二/三/四/五/六), 获取失败时值: -1
        if (wday_ == 0)
        {
            wday_ = 7;
        }

        ntptime.month = month_;   // 月
        ntptime.day = mday_;      // 日
        ntptime.hour = hour_;     // 时
        ntptime.minute = minute_; // 分
        ntptime.weekday = wday_;  // 星期

        sprintf(A, "当前设备NTP时间 %d月 %d日 %d时 %d分 星期%d", month_, mday_, hour_, minute_, wday_);
        ntp_tip.print(A);
    }
    else if (blinkerConfig.displayConfig.infoDisplayMode == 2)
    {
        // 显示IP地址
        // 显示一分钟IP地址,一分钟定时
        time_ip = millis();

        char A[100];
        sprintf(A, "%d.%d.%d.%d", WiFi.localIP()[0], WiFi.localIP()[1], WiFi.localIP()[2], WiFi.localIP()[3]);

        ntp_tip.print("当前IP地址为:");
        sys_tip.print(A);
        lgt_tip.print("IP地址仅显示一分钟");
    }
}

//==--==--==--==--==--==|输入框指令处理|==--==--==--==--==--==//

#if 1 // 输入框指令表
// 显示IP地址(不分大小写)        ip1
// 关闭IP地址显示(不分大小写)    ip0
// 清除WiFi配网的信息            rewifi
// 格式化Flash                  refs
// 倒转舵机控制逻辑(不分大小写)   turn
// 重启8266                     restart
// 开启舵机角度测试              servo
// 关闭舵机角度测试              offservo

#endif
// 输入框数据处理
void dataRead(const String &data)
{
    Serial.printf("当前数据:%s\n", data.c_str());

    // 使用解析库解环形缓冲区析字符串
    sf_parse.pushCircularBuffer(data);

    // 显示IP地址
    if (data == "IP1" || data == "ip1" || data == "Ip1" || data == "iP1")
    {
        blinkerConfig.displayConfig.infoDisplayMode = 2;
        text_data_call(); // 调用文字显示
    }
    else if (data == "IP0" || data == "ip0" || data == "Ip0" || data == "iP0")
    {
        blinkerConfig.displayConfig.infoDisplayMode = 1;
        text_data_call(); // 调用文字显示
    }

    // 清除WIFI信息
    if (data == "rtwifi")
    {
        // deviceReset(); // 清除WIFI信息
    }

    // 格式化Flash
    if (data == "rtfs")
    {
        // Flash_RT_callback("tap"); // 格式化Flash
    }

    // 倒转舵机控制逻辑
    if (data == "turn" || data == "Turn" || data == "TURN")
    {
        // Button_Activation_Mode = !Button_Activation_Mode;
        // save_system_data(); // 保存数据
    }

    // 重启ESP8266
    if (data == "restart")
    {
        // Restart();
    }

    // 开启舵机角度调试
    if (data == "servo")
    {
        switch_servo_mode = 1; //
    }
    // 关闭舵机调试
    else if (data == "offservo")
    {
        switch_servo_mode = 0; //
    }
}

//==--==--==--==--==--==|其他功能函数|==--==--==--==--==--==//

// 历史数据和图表
void dataStorage()
{
    char *hum_ = const_cast<char *>("hum_light_box");
    char *tem_ = const_cast<char *>("tem_light_box");
    float temp, hum;
    if (sht40_get_temperature(&temp) == SENSOR_OK)
        Blinker.dataStorage(tem_, temp);
    if (sht40_get_humidity(&hum) == SENSOR_OK)
        Blinker.dataStorage(hum_, hum);
}

// 实时数据
void rtData()
{
    char *tem_ = const_cast<char *>("tem");
    char *hum_ = const_cast<char *>("hum");
    char *Light_ = const_cast<char *>("Light");
    char *update_ = const_cast<char *>("update");
    char *lightTh_ = const_cast<char *>("lightTh");
    float temp, hum, light;
    if (sht40_get_temperature(&temp) == SENSOR_OK)
        Blinker.sendRtData(tem_, temp);
    if (sht40_get_humidity(&hum) == SENSOR_OK)
        Blinker.sendRtData(hum_, hum);
    if (bh1750_get_light_level(&light) == SENSOR_OK)
        Blinker.sendRtData(Light_, light);
    Blinker.sendRtData(update_, blinkerConfig.sensorConfig.uploadInterval);  // 更新时间
    Blinker.sendRtData(lightTh_, blinkerConfig.sensorConfig.lightThreshold); // 阈值

    Blinker.printRtData();
}

// 清除保存的WIFI信息
void deviceReset()
{
    // Reset device ,erase WiFi config.
    Serial.println("WiFi reset success");
    Blinker.reset();
}

// 用于振动
void Blinker_vibrate(int number)
{
    if (number == 0)
    {
        number = 500;
    }
    Blinker.vibrate(number);
}

// 初始化点灯科技
void blinker_setup()
{
    // BLINKER_DEBUG.stream(Serial);
    // BLINKER_DEBUG.debugAll();

    Serial.printf("[点灯科技] 开始连接，设备密钥: %s\n", auth);
    Blinker.begin(auth, ssid_, password_);
    Serial.println("[点灯科技] 连接初始化完成");

    Blinker.attachHeartbeat(heartbeat);     // 心跳包
    Blinker.attachDataStorage(dataStorage); // 图表
    Blinker.attachRTData(rtData);           // 实时数据
    Blinker.attachData(dataRead);           // 数据管理
    BUILTIN_SWITCH.attach(switch_callback); // 总开关
}

uint32_t time_data = 0;
// 10ms
void blinker_update()
{
    // 定时上传传感器
    if ((uint32_t)(millis() - time_data) >= blinkerConfig.sensorConfig.uploadInterval)
    {
        time_data = millis();

        SF_Senser_Data_return();
    }

    //
    if (blinkerConfig.displayConfig.infoDisplayMode == 2)
    {
        if ((uint32_t)(millis() - time_ip) >= 60000)
        {
            time_ip = millis();

            blinkerConfig.displayConfig.infoDisplayMode = 1;
        }
    }

    // 点灯科技运行函数
    Blinker.run();
}
