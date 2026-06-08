#include "app_global_types.h"     // 系统全局类型定义
#include "app_rtos_resources.h"   // 系统 RTOS 全局资源
#include "peripheral_scheduler.h" // 外设模块调度接口
#include "peripheral.h"           // 外设模块聚合头文件
#include "peripheral_api.h"       // 外设模块内部 API 头文件

#include "storage_api.h" // 需要使用指令回调函数
#include "network_api.h" // 需要使用清除设备配置的功能
#include <lvgl.h>
#include <ui.h>
#include "screens.h"

#if 1 // 数据接收和处理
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

    if (commandSign == "S")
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
#endif

// 外设初始化
void peripheral_init()
{
    Serial.println("[外设服务] 开始初始化,等待储存系统初始化...");

    // ==========|初始化准备|=========
    // ==========|初始化开始|=========

    // 初始化工具库
    sf_parse.begin(sf_parse_Data_Read, sf_parse_Callback, true); // 传入获取数据的回调函数和数据接收完成的回调函数

    // 电量屏幕背光
    delay(300); // 等待屏幕稳定
    pinMode(21, OUTPUT);
    digitalWrite(21, HIGH); // 打开屏幕背光



    Serial1.begin(LORA_BAUDRATE, SERIAL_8N1, LORA_RX_PIN, LORA_TX_PIN); // 串口2 Lora 4->TX 5->RX

    // ==========|初始化结束通知|=========

    Serial.println("[外设服务] 初始化完成");
}

// 5ms
void peripheral_loop()
{
    sf_parse.run(); // 监听和解析
}
