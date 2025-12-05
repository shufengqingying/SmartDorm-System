
#include "smart_terminal.h"

#include <lvgl.h>
#include <ui.h>
#include "screens.h"

//=-=|疏风的工具链|=-=//
#include "SF_Parsing.h"    //数据解析库
#include "ESP32_FS.h"      //文件系统操作
#include "SF_FlashTable.h" //Flash表格操作

#if 1 // 文件系统操作表 FFAT 文件操作 i(60-79) sign(S)
// 基本文件操作 60 - 69
// 60: 用于存放临时信息
// 61: 读取任意文件        "S":{"61":"/hello.txt"}
// 62: 删除任意文件        "S":{"62":"/hello.txt"}
// 63: 查询目录            "S":{"63":""}
// 64: 重命名文件            命名为"S":{"60":"/a.txt"}要命名的文件"S":{"64":"/hello.txt"}
// 65: 创建并且写入文件信息            要写入的信息"S":{"60":"hello word"}写入的文件"S":{"65":"/hello.txt"}

// 空间信息 70 - 74
// 70: 获取存储空间信息     "S":{"70":""}  // 返回总空间/已用空间
// 71: 获取程序空间信息     "S":{"71":""}  // 返回RAM使用情况

// 其他系统操作 75 - 79
// 75:
// 76: 挂载FFat文件系统      "S":{"76":""}
// 77: 解除FFat挂载         "S":{"77":""}
// 78: 格式化FFat文件系统    "S":{"78":""}
// 79: 重启ESP32            "S":{"79":""}
#endif
#if 1 // Flash Table 串口指令表 i(40-43) sign(T)
// 保存数据numbe到位置  先输入数据"T":{"40":"Hello"} 再保存"T":{"41":"1"}
// 查询数据位                    "T":{"42":"1"}
// 遍历数据                      "T":{"43":""}
// 保存数据                      "T":{"44":""}
// 从Flash刷新数据到本地          "T":{"45":""}
#endif
#if 1 // 数据接收和处理
// 执行文件系统操作 i=60-80 sign=S
void fs_gen_ops(uint16_t i, String sign)
{
  // 执行文件系统操作
  if (sign == "S")
  {
#if 1 //==--==|60 - 69|==--==//
    // 读取任意文件
    if (i == 61)
    {
      Serial.println(readFile(FFat, sf_parse.ReadString(61).c_str()));
    }
    // 删除文件
    else if (i == 62)
    {
      deleteFile(FFat, sf_parse.ReadString(62).c_str());
    }
    // 查询目录
    else if (i == 63)
    {
      listDir(FFat, "/", 1); // 查询根目录 层级1
    }
    // 重命名文件
    else if (i == 64)
    {
      renameFile(FFat, sf_parse.ReadString(64).c_str(), sf_parse.ReadString(60).c_str());
    }
    // 创建并且写入文件信息
    else if (i == 65)
    {
      writeFile(FFat, sf_parse.ReadString(65).c_str(), sf_parse.ReadString(60).c_str());
    }
#endif //==--==|60 - 69|==--==//

#if 1 //==--==|70 - 75|==--==//
    // 获取存储空间信息
    else if (i == 70)
    {
      // 获取存储空间信息
      // 返回总空间/已用空间
      // 获取程序的总Flash大小和已用空间
      unsigned long totalFlash = ESP.getFlashChipSize();        // 总Flash大小
      unsigned long sketchSize = ESP.getSketchSize();           // 程序使用的Flash大小
      unsigned long freeSketchSpace = ESP.getFreeSketchSpace(); // 程序剩余可用的Flash空间

      // 将字节转换为MB和bit
      float totalFlashMB = totalFlash / (1024.0 * 1024.0); // MB
      long totalFlashBits = totalFlash * 8;                // bit

      float sketchSizeMB = sketchSize / (1024.0 * 1024.0); // MB
      long sketchSizeBits = sketchSize * 8;                // bit

      float freeSketchSpaceMB = freeSketchSpace / (1024.0 * 1024.0); // MB
      long freeSketchSpaceBits = freeSketchSpace * 8;                // bit

      // 输出结果
      Serial.printf("All Flash Size: %.2f MB / %ld bit\n", totalFlashMB, totalFlashBits);
      Serial.printf("Program Flash Space Used: %.2f MB / %ld bit\n", sketchSizeMB, sketchSizeBits);
      Serial.printf("Free Program Flash Space: %.2f MB / %ld bit\n", freeSketchSpaceMB, freeSketchSpaceBits);
    }
    else if (i == 71)
    {
      // 获取Flash总大小，单位为字节
      unsigned long flashSize = ESP.getFlashChipSize();

      // 固定ESP8266的总RAM大小，单位为字节
      unsigned long totalRAM = 520 * 1024; // 80KB总RAM

      // 获取RAM剩余大小，单位为字节
      unsigned long freeHeap = ESP.getFreeHeap();

      // 将字节转换为MB、KB和bit
      float flashSizeMB = flashSize / (1024.0 * 1024.0); // MB
      long flashSizeBits = flashSize * 8;                // bit

      float totalRAMKB = totalRAM / 1024.0; // KB
      long totalRAMBits = totalRAM * 8;     // bit

      float freeHeapKB = freeHeap / 1024.0; // KB
      long freeHeapBits = freeHeap * 8;     // bit

      // 输出结果
      Serial.printf("All Total Flash Memory: %.2f MB / %ld bit\n", flashSizeMB, flashSizeBits);
      Serial.printf("All Total RAM: %.2f KB / %ld bit\n", totalRAMKB, totalRAMBits);
      Serial.printf("Free RAM: %.2f KB / %ld bit\n", freeHeapKB, freeHeapBits);
    }
#endif //==--==|70 - 75|==--==//

#if 1 //==--==|76 - 79|==--==//
    // 挂载FFat文件系统
    else if (i == 76)
    {
      Serial.println("正在挂载FFat文件系统...");
      if (FFat.begin())
      {
        Serial.println("FFat文件系统挂载成功");
      }
      else
      {
        Serial.println("FFat文件系统挂载失败");
      }
    }
    // 解除FFat挂载
    else if (i == 77)
    {
      // 解除FFat挂载
      Serial.println("正在解除FFat文件系统挂载...");
      FFat.end();
      Serial.println("FFat文件系统挂载已解除");
    }
    // 格式化FFat文件系统
    if (i == 78)
    {
      Serial.println("正在格式化FFat文件系统...");
      if (FFat.format())
      {
        Serial.println("FFat文件系统格式化成功");
      }
      else
      {
        Serial.println("FFat文件系统格式化失败");
      }
    }
    // 重启ESP32
    else if (i == 79)
    {
      // 重启ESP32
      Serial.println("正在重启ESP32...");
      ESP.restart();
    }
#endif //==--==|76 - 79|==--==//
  }
}
// 执行文件操作 40-42 sign=T
void table_gen_ops(uint16_t i, String sign)
{
  if (sign == "T")
  { // 如果读取到系统消息

    // 保存数据到指定位置
    if (i == 41)
    {
      uint8_t k = sf_parse.ReadInt(41);
      // 保存2的数据
      Serial.printf("正在写入数据 : %s 到位置 %d\n", sf_parse.ReadString(40).c_str(), k);
      if (sf_table.write(k, sf_parse.ReadString(40)))
      {
        Serial.println("正在保存程序");
        sf_table.save(); // 保存
        Serial.println("正在从CSV文件刷新本地数据");
        sf_table.getdata();
        Serial.println("数据刷新成功");
      }
    }

    // 查询对应的数据
    else if (i == 42)
    {
      uint8_t j = sf_parse.ReadInt(i);
      Serial.println("正在读取数据");
      Serial.printf("read the:%d\n", j);
      Serial.print("String数据为 ->");
      Serial.println(sf_table.readString(j));
    }

    // 执行各种文件操作
    else if (i == 43)
    {
      Serial.println("修改后的数组为：");
      for (int i = 0; i < flash_table_tabuffer_long + 1; i++)
      {
        if (sf_table.readString(i).length() > 0)
        {
          Serial.print(sf_table.readString(i));
        }
        Serial.print(" ");
      }
      Serial.print("\n");
    }

    // 保存数据到文件
    else if (i == 44)
    {
      Serial.println("正在保存数据到文件");
      sf_table.save(); // 保存
    }

    // 从Flash刷新数据到本地
    else if (i == 45)
    {
      Serial.println("正在从CSV文件刷新本地数据");
      sf_table.getdata();
      Serial.println("数据刷新成功");
    }
  } // if sign
}

//"T":{"1":"hello"}
// 回调函数，消息接收成功时自动调用一次
void sf_parse_Callback(uint16_t i, String sign)
{
  // Serial.print("receive success : ");
  // Serial.print(sign);
  // Serial.print("   String :");
  // Serial.print(sf_parse.ReadString(i)); // 把数据转为字符串读取
  // Serial.print("\n");
  // sf_parse.pushCircularBuffer("\"T\":{\"2\":\"Hello\"} \"T\":{\"2\":\"Word\"}");// 将数据放入环形缓冲区
  table_gen_ops(i, sign); // 执行文件操作
  fs_gen_ops(i, sign);    // 执行文件系统操作 i=60-80 sign=S
}

// 数据获取函数，在这里检测和传入数据
void sf_parse_Data_Read()
{
  // 检测默认的硬件串口Serial
  static uint32_t time;
  static String data_rcive;
  static uint8_t rc_state = false;
  if (Serial.available())
  {
    uint8_t i = Serial.read();
    sf_parse.get(i); // 传入信息，开始识别

    rc_state = true; // 表示开始接收信息
    time = millis(); // 更新时间戳
    data_rcive += (char)i;
  }

  // 以软件中断的形式读取环形缓冲区
  if (sf_parse.isReadRingBuffer)
  {
    uint8_t i = sf_parse.readCircularBuffer();
    sf_parse.get(i); // 传入信息，开始识别
  }

  //==--==|处理空闲|==--==//
  if (rc_state)
  {
    // 10ms空闲后结算串口数据
    if ((uint32_t)(millis() - time) >= 10)
    {
      rc_state = false; // 接收完成

      //==--==|将信息显示到串口助手页面|==--==//
      // uart_buffer_screen += data_rcive;
      // lv_label_set_text(objects.ui_uart_textlable, uart_buffer_screen.c_str()); // 显示文字到页面

      // sf_udp.sent(54321,uart_buffer_screen.c_str());
      data_rcive = ""; // 清空,准备下一次接收
    }
  }
  else
  {
    time = millis();
  }
}
#endif

// 外设初始化
void peripheral_setup()
{
  Serial.println("[外设服务] 开始初始化...");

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
      Serial.println("[外设服务] 存储系统已就绪，开始初始化传感器...");
    }
  }
  else
  {
    Serial.println("[外设服务] 事件组未创建，直接初始化...");
    // 原有的传感器初始化代码
  }

  //==--==--==|疏风的库函数初始化|==--==--//
  sf_parse.begin(sf_parse_Data_Read, sf_parse_Callback, true); // 传入获取数据的回调函数和数据接收完成的回调函数
  sf_table.begin();

  delay(100); // 等待屏幕稳定
  pinMode(21, OUTPUT);
  digitalWrite(21, HIGH); // 打开背光

  Serial.println("[外设服务] 初始化完成");
}

// 外设更新处理
void peripheral_update()
{
  sf_parse.run(); // 监听和解析
}
