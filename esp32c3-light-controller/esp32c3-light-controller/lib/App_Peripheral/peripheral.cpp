#include "app_global_types.h"     // 系统全局类型定义
#include "app_rtos_resources.h"   // 系统 RTOS 全局资源
#include "peripheral_scheduler.h" // 外设模块调度接口
#include "peripheral.h"           // 外设模块聚合头文件
#include "peripheral_api.h"       // 外设模块内部 API 头文件

#include "storage_api.h" // 需要使用指令回调函数
#include "network_api.h" // 需要使用清除设备配置的功能

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 0  // 信息日志开关

// 日志标签
#define LOG_TAG "Peripheral"

#if ENABLE_LOG_INFO
#define LOG_INFO(fmt, ...) SF_Log_Info(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(fmt, ...) \
    do                     \
    {                      \
    } while (0)
#endif

#if ENABLE_LOG_WARN
#define LOG_WARN(fmt, ...) SF_Log_Warn(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(fmt, ...) \
    do                     \
    {                      \
    } while (0)
#endif

#if ENABLE_LOG_ERROR
#define LOG_ERROR(fmt, ...) SF_Log_Error(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_ERROR(fmt, ...) \
    do                      \
    {                       \
    } while (0)
#endif

#if ENABLE_LOG_DEBUG
#define LOG_DEBUG(fmt, ...) SF_Log_Debug(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(fmt, ...) \
    do                      \
    {                       \
    } while (0)
#endif

// 储存当前PWM通道状态的全局变量
PWM_Channels_t pwmChannels = {0, 0, 0, 0};
void setChannelPWM(uint8_t channel, uint16_t value)
{
    // 通道1用于舵机控制（开关灯测试）
    if (channel == 1)
    {
        // 非零值表示开灯，零值表示关灯
        if (value > 0)
        {
            Serial.println("[测试] 通道1触发舵机开灯操作");
            servo_control_light(LIGHT_CMD_TURN_ON);
        }
        else
        {
            Serial.println("[测试] 通道1触发舵机关灯操作");
            servo_control_light(LIGHT_CMD_TURN_OFF);
        }
        pwmChannels.channel1 = value; // 记录状态值
        return;
    }

    // if (value > PWM_MAX_VALUE)
    //     value = PWM_MAX_VALUE;

    // switch (channel)
    // {
    // case 1:
    //     analogWrite(CHANNEL1_PIN, value);
    //     pwmChannels.channel1 = value;
    //     break;
    // case 2:
    //     analogWrite(CHANNEL2_PIN, value);
    //     pwmChannels.channel2 = value;
    //     break;
    // case 3:
    //     analogWrite(CHANNEL3_PIN, value);
    //     pwmChannels.channel3 = value;
    //     break;
    // case 4:
    //     analogWrite(CHANNEL4_PIN, value);
    //     pwmChannels.channel4 = value;
    //     break;
    // default:
    //     break;
    // }
}

#if (FEATURE_PARSER_ENABLE == FEATURE_ON) // 判断数据解析库功能是否开启
//"T":{"1":"hello"}
// 回调函数，消息接收成功时自动调用一次
void sf_parse_Callback(uint16_t commandId, String commandSign)
{
    // Serial.print("receive success : ");
    // Serial.print(sign);
    // Serial.print("   String :");
    // Serial.print(sf_parse.ReadString(i)); // 把数据转为字符串读取

    // 将数据放入环形缓冲区
    // if (i == 1)
    // {
    //   sf_parse.pushCircularBuffer("\"T\":{\"2\":\"Hello\"} \"T\":{\"2\":\"Word\"}");
    // }
    // 其他数据类型(可选)
    // Serial.print("   Int :");
    // Serial.print(sf_parse.ReadInt(i)); // 把数据转为整型读取

    // Serial.print("   Float :");
    // Serial.print(sf_parse.ReadFloat(i)); // 把数据转为小数读取，或者负的小数

    // Serial.print("   Neg :");
    // Serial.print(sf_parse.ReadNegative(i)); // 把数据转为负数读取

    // Serial.print("\n");

    if (commandSign == "R")
    {
        // 语音指令验证
        if (commandId >= VOICE_CMD_MIN && commandId <= VOICE_CMD_MAX)
        {
            handleVoiceCommand(static_cast<VoiceAssistantCmd>(commandId), commandSign);
        }
        else
        {
            Serial.printf("[Error] Voice command ID %u out of range [%d, %d].\n",
                          commandId, VOICE_CMD_MIN, VOICE_CMD_MAX);
        }
    }
    else if (commandSign == "S")
    {
        // 文件系统指令验证
        if (commandId >= FS_CMD_MIN && commandId <= FS_CMD_MAX)
        {
            handleFileSystemOp(static_cast<FileSystemCmd>(commandId), commandSign);
        }
        else
        {
            Serial.printf("[Error] Filesystem command ID %u out of range [%d, %d].\n",
                          commandId, FS_CMD_MIN, FS_CMD_MAX);
        }
    }

    else if (commandSign == "D")
    {
        // Flash Table指令验证
        if (commandId >= FT_CMD_MIN && commandId <= FT_CMD_MAX)
        {
            handleFlashTableOp(static_cast<FlashTableCmd>(commandId), commandSign);
        }
        else
        {
            Serial.printf("[Error] FlashTable command ID %u out of range [%d, %d].\n",
                          commandId, FT_CMD_MIN, FT_CMD_MAX);
        }
    }
}

// 数据获取函数，在这里检测和传入数据
void sf_parse_Data_Read()
{
    // 检测默认的硬件串口Serial
    // static uint32_t time;
    // static String data_rcive;
    // static uint8_t rc_state = false;
    if (Serial.available())
    {
        uint8_t i = Serial.read();
        sf_parse.get(i); // 传入信息，开始识别

        // rc_state = true; // 表示开始接收信息
        // time = millis(); // 更新时间戳
        // data_rcive += (char)i;
    }

    if (Serial1.available() > 0)
    {
        uint8_t i = Serial1.read();
        sf_parse.get(i); // 传入信息，开始识别

        // rc_state = true;       // 表示开始接收信息
        // time = millis();       // 更新时间戳
        // data_rcive += (char)i; //
    }

    // 以软件中断的形式读取环形缓冲区
    if (sf_parse.isReadRingBuffer)
    {
        uint8_t i = sf_parse.readCircularBuffer();
        sf_parse.get(i); // 传入信息，开始识别
    }

    // //==--==|处理空闲|==--==//
    // if (rc_state)
    // {
    //   // 10ms空闲后结算串口数据
    //   if ((uint32_t)(millis() - time) >= 10)
    //   {
    //     rc_state = false; // 接收完成

    //     //==--==|将信息显示到串口助手页面|==--==//
    //     // uart_buffer_screen += data_rcive;
    //     // lv_label_set_text(objects.ui_uart_textlable, uart_buffer_screen.c_str()); // 显示文字到页面

    //     // sf_udp.sent(54321,uart_buffer_screen.c_str());
    //     data_rcive = ""; // 清空,准备下一次接收
    //   }
    // }
    // else
    // {
    //   time = millis();
    // }
}
#endif // (FEATURE_PARSER_ENABLE == FEATURE_ON)

#if (FEATURE_BUTTON_ENABLE == FEATURE_ON) // 判断按键功能是否开启

uint8_t myReadPin_1(uint16_t gpio);                                                         // 这个回调函数中传回GPIO状态，或是其他虚拟按键
void handle_button1_events(SF_Button_Event event);                                          // 这个回调函数会返回按键的状态信息
void handle_button1_edge_detection();                                                       // 这个回调函数在按键触发边沿变化时调用一次
                                                                                            //  参数含义:引脚编号、3个回调函数、引脚模式（1上拉/0下拉，默认上拉），不需要时填入NULL
SF_Button btn1(0, myReadPin_1, handle_button1_events, handle_button1_edge_detection, true); // 创建按键并且绑定到引脚
void handle_button1_events(SF_Button_Event event)
{
    static uint32_t pressTime = 0; // 每次事件触发时重置按键按下时间
    uint8_t zeroMac[6] = {0};      // 用于比较设备数组中的空槽位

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
        pressTime = btn1.currentPressTime(); // 获取按键按下的完整时间

        Serial.print("按键长按结束,时间为: ");
        Serial.print(pressTime);
        Serial.println(" ms");

        // 判断长按时间是否超过恢复出厂设置的阈值
        if (pressTime >= FACTORY_RESET_HOLD_TIME)
        {
            Serial.println("长按5秒以上，清除所有设备配置并重启系统...");

            // 遍历数组，删除每个非空设备
            for (uint8_t i = 0; i < MAX_DEVICE_CONFIG; i++)
            {
                if (memcmp(deviceConfigs[i].macAddress, zeroMac, 6) != 0)
                {
                    delete_device(i);
                    Serial.printf("已删除设备索引: %d\n", i);
                }
            }
            saveDeviceConfigs(); // 保存更改后的设备配置
            // 延迟3秒，确保数据写入完成
            delay(3000);

            // 重启系统
            ESP.restart();
        }
        else
        {
            // 直接重启
            Serial.println("长按结束，重启系统...");
            ESP.restart();
        }

        break;

    default:
        Serial.print("按键的点击次数为:");
        Serial.println((int16_t)event);

        // 判断点击次数是否为1
        if ((int16_t)event == 1)
        {
            // 获取按键状态（0或1）
            uint8_t channelState = btn1.getState();

            // 使用全开全关宏定义设置PWM值
            int pwmValue = channelState ? CHANNELS_ALL_ON : CHANNELS_ALL_OFF;

            // 使用新的API设置四个通道
            setChannelPWM(1, pwmValue);
            setChannelPWM(2, pwmValue);
            setChannelPWM(3, pwmValue);
            setChannelPWM(4, pwmValue);

            Serial.print("单击触发，设置通道状态为: ");
            Serial.print(channelState);
            Serial.print(" (PWM值: ");
            Serial.print(pwmValue);
            Serial.println(")");
        }

        // 判断点击次数是否为3
        if ((int16_t)event == 3)
        {
            SF_HeartLink_Error err = heartLink.sendToDeviceType(DEVICE_TYPE_HOST_BOX, "HelloWord");

            switch (err)
            {
            case SF_HEARTLINK_ERROR_SEND_SUCCESS:
                Serial.println("三击触发，心跳消息已发送到所有活跃主机");
                break;

            case SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET:
                Serial.println("错误：传输回调函数未设置");
                break;

            case SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND:
                Serial.println("错误：未找到任何主机设备（注册表为空）");
                break;

            case SF_HEARTLINK_ERROR_DEVICE_INACTIVE:
                Serial.println("错误：找到主机设备但均不活跃");
                break;

            case SF_HEARTLINK_ERROR_SEND_FAIL:
                Serial.println("错误：发送失败");
                break;

            default:
                Serial.printf("未知错误代码: %d\n", err);
                break;
            }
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
    // 1. 读取实际GPIO
    return digitalRead(gpio);

    // 2. 读取LVGL虚拟按键状态
    // return lv_get_button_state(...);

    // 3. 读取变量状态
    // return val;
}
#endif

/**
 * @brief SHT40传感器定时更新函数
 * @note 该函数可被外部主动调用以立即更新传感器数据，也可由内部定时器自动周期调用，确保温湿度数据保持最新。
 *       在loop中调用此函数，到达设定时间间隔后自动更新并打印传感器数据。
 */
void sht40_timer_update()
{
    // 非阻塞软件定时器，检查是否到达更新间隔
    static uint32_t last_sht40_update_time = 0;
    if ((uint32_t)(millis() - last_sht40_update_time) >= SHT40_UPDATE_INTERVAL_MS)
    {
        last_sht40_update_time = millis();

        // 主动更新传感器数据
        sensor_status_t status = sht40_update_data();

        if (status == SENSOR_OK)
        {
            float temperature = 0.0f;
            float humidity = 0.0f;

            // 获取温湿度数据
            sht40_get_temperature(&temperature);
            sht40_get_humidity(&humidity);

            // 打印传感器数据
            LOG_INFO("SHT40传感器 - 温度: %.2f°C, 湿度: %.2f%%", temperature, humidity);
        }
        else if (status == SENSOR_NOT_INITIALIZED)
        {
            LOG_WARN("SHT40传感器未初始化，尝试重新初始化...");
            sht40_init();
        }
        else
        {
            LOG_ERROR("SHT40传感器读取失败，错误码: %d", status);
        }
    }
}

/**
 * @brief BH1750传感器定时更新函数
 * @note 该函数可被外部主动调用以立即更新传感器数据，也可由内部定时器自动周期调用，确保光照数据保持最新。
 *       在loop中调用此函数，到达设定时间间隔后自动更新并打印传感器数据。
 */
void bh1750_timer_update()
{
    // 非阻塞软件定时器，检查是否到达更新间隔
    static uint32_t last_bh1750_update_time = 0;
    if ((uint32_t)(millis() - last_bh1750_update_time) >= BH1750_UPDATE_INTERVAL_MS)
    {
        last_bh1750_update_time = millis();

        // 主动更新传感器数据
        sensor_status_t status = bh1750_update_data();

        if (status == SENSOR_OK)
        {
            float light_level = 0.0f;

            // 获取光照强度数据
            bh1750_get_light_level(&light_level);

            // 打印传感器数据
            LOG_INFO("BH1750传感器 - 光照强度: %.2f lx", light_level);
        }
        else if (status == SENSOR_NOT_INITIALIZED)
        {
            LOG_WARN("BH1750传感器未初始化，尝试重新初始化...");
            bh1750_init();
        }
        else
        {
            LOG_ERROR("BH1750传感器读取失败，错误码: %d", status);
        }
    }
}

void peripheral_init()
{
    Serial.println("[外设服务] 开始初始化,等待储存系统初始化...");

    Wire.begin(I2C_SDA, I2C_SCL, I2C_FREQ); // 初始化I2C总线

    servo_init(); // 初始化舵机控制

    servo_init(); // 初始化舵机控制
    if (servo_initialized)
    {
        LOG_INFO("舵机初始化成功");
    }
    else
    {
        LOG_ERROR("舵机初始化失败");
    }

    // 初始化SHT40传感器
    sensor_status_t sht40_status = sht40_init();
    switch (sht40_status)
    {
    case SENSOR_INIT_OK:
        LOG_INFO("SHT40传感器初始化成功");
        break;
    case SENSOR_ALREADY_INITIALIZED:
        LOG_INFO("SHT40传感器已经初始化过");
        break;
    case SENSOR_INIT_FAILED:
        LOG_ERROR("SHT40传感器初始化失败");
        break;
    default:
        LOG_ERROR("SHT40传感器初始化异常，状态码: %d", sht40_status);
        break;
    }

    // 初始化BH1750传感器
    sensor_status_t bh1750_status_ret = bh1750_init();
    switch (bh1750_status_ret)
    {
    case SENSOR_INIT_OK:
        LOG_INFO("BH1750传感器初始化成功");
        break;
    case SENSOR_ALREADY_INITIALIZED:
        LOG_INFO("BH1750传感器已经初始化过");
        break;
    case SENSOR_INIT_FAILED:
        LOG_ERROR("BH1750传感器初始化失败");
        break;
    default:
        LOG_ERROR("BH1750传感器初始化异常，状态码: %d", bh1750_status_ret);
        break;
    }

    voice_assistant_init(); // 初始化语音助手

#if (FEATURE_PARSER_ENABLE == FEATURE_ON)                        // 判断数据解析库功能是否开启
                                                                 //  初始化工具库
    sf_parse.begin(sf_parse_Data_Read, sf_parse_Callback, true); // 传入获取数据的回调函数和数据接收完成的回调函数
#endif

    Serial.println("[外设服务] 初始化完成");
}

void peripheral_loop()
{

    sht40_timer_update();  // 定时更新SHT40传感器数据
    bh1750_timer_update(); // 定时更新BH1750传感器数据
    timer_handler();       // 处理定时器事件

#if (FEATURE_PARSER_ENABLE == FEATURE_ON) // 判断数据解析库功能是否开启
    sf_parse.run();                       // 监听和解析
#endif

#if (FEATURE_BUTTON_ENABLE == FEATURE_ON) // 判断按键功能是否开启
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
#endif
}