#include "light_controller.h"
#include "peripheral_manager.h" // 外设控制头文件
#include "WiFi.h"               //用于向语音助手传递ip地址
#include "SF_Parsing.h"
#include "SF_FlashTable.h"
//====================|全局变量|====================//
const unsigned long SENSOR_READ_INTERVAL = 5000; // 读取间隔

// 创建并明确初始化所有成员为0
NTPTime ntptime = {
    .month = 0,
    .day = 0,
    .hour = 0,
    .minute = 0,
    .weekday = 0 //
};

//====================|语音助手数据定义|====================//
voice_assistant_data_t g_voice_assistant_data = {
    .enable_power_on_announcement = true, // 默认启用上电播报
    .volume_level = 5                     // 默认音量为5
};

// 定时器结构体类型定义
struct TimerData
{
  uint16_t base_minutes;     // 基础设置时间
  uint16_t extra_minutes;    // 额外增加时间
  uint8_t timer_active;      // 定时器是否激活
  uint32_t timer_start_time; // 定时器启动时间（毫秒）
};

// 定时器实例，使用指定成员初始化
TimerData timer_data = {
    .base_minutes = 0,
    .extra_minutes = 0,
    .timer_active = 0,
    .timer_start_time = 0 //
};

//====================|串口指令解析|====================//

// 语音助手可操作的指令
#if 1
// 打开、关闭舵机            "R":{"21":"1"}
// 返回温度                  "R":{"21":"2"}
// 返回湿度                  "R":{"21":"3"}
// 返回光照度                "R":{"21":"4"}
// 返回时间                  "R":{"21":"5"}
// 返回IP地址                "R":{"21":"6"}
// 触发上电播报              "R":{"21":"7"}
// 定时时间提醒               "R":{"21":"8"}
// 定时时间查询               "R":{"21":"9"}
// 翻转舵机开关状态的角度映射  "R":{"21":"10"}
// 重启ESP32                 "R":{"21":"11"}
// 增大音量                  "R":{"21":"12"}
// 减小音量                  "R":{"21":"13"}

// 定时时间设置分             "R":{"22":"10"}
// 定时时间增加分             "R":{"23":"10"}
// 打开关闭上电播报           "R":{"24":"0"}
// 设置音量                  "R":{"25":"5"}//1-7
// 设置点灯科技开关           "R":{"26":"0"}//0 1
#endif

// 语音助手指令处理函数
void handleVoiceCommand(VoiceAssistantCmd commandId, String commandSign)
{
  if (commandSign == "R")
  {
    // 将字符串值转换为整数
    uint8_t value = sf_parse.ReadInt(commandId);

    // 语音助手 21开始,R代表语音指令
    if (commandId == VOICE_CMD_MAIN)
    {
      // 使用子指令枚举的哨兵值验证
      if (value >= VOICE_SUB_MIN && value <= VOICE_SUB_MAX)
      {
        // 打开舵机"R":{"21":"1"}
        if (value == VOICE_SUB_SERVO_ON)
        {
          Serial.println("[舵机控制] 接收到开灯指令");
          servo_control_light(LIGHT_CMD_TURN_ON);
          Serial.println("[舵机控制] 开灯操作完成");
        }
        // 关闭舵机"R":{"21":"0"}
        else if (value == VOICE_SUB_SERVO_OFF)
        {
          Serial.println("[舵机控制] 接收到关灯指令");
          servo_control_light(LIGHT_CMD_TURN_OFF);
          Serial.println("[舵机控制] 关灯操作完成");
        }
        // 返回温度 "R":{"21":"2"}
        else if (value == VOICE_SUB_GET_TEMP)
        {
          // 实时读取温度数据
          float temperature;
          sensor_status_t status = sht40_get_temperature(&temperature);
          if (status == SENSOR_OK)
          {
            Serial.printf("温度: %.1f°C\n", temperature);
          }

          // 发送到语音模块
          Serial1.print("A");

          // 将浮点数转换为整数发送（例如：25.6°C 发送 25）
          uint8_t temp_int = (uint8_t)temperature;
          Serial1.write(temp_int);

          // 可选：如果需要发送小数部分
          // uint8_t temp_decimal = (uint8_t)((temperature - temp_int) * 10);
          // Serial1.write(temp_decimal);
        }
        // 返回湿度 "R":{"21":"3"}
        else if (value == VOICE_SUB_GET_HUMIDITY)
        {
          // 实时读取湿度数据
          float humidity;
          sensor_status_t status = sht40_get_humidity(&humidity);
          if (status == SENSOR_OK)
          {
            Serial.printf("湿度: %.1f%%\n", humidity);
          }

          // 发送到语音模块
          Serial1.print("B");

          // 将浮点数转换为整数发送
          uint8_t humidity_int = (uint8_t)humidity;
          Serial1.write(humidity_int);

          // 可选：如果需要发送小数部分
          // uint8_t humidity_decimal = (uint8_t)((humidity - humidity_int) * 10);
          // Serial1.write(humidity_decimal);
        }
        // 返回光照度 "R":{"21":"4"}
        else if (value == VOICE_SUB_GET_LIGHT)
        {
          // 实时读取光照数据
          float light_level;
          sensor_status_t status = bh1750_get_light_level(&light_level);
          if (status == SENSOR_OK)
          {
            Serial.printf("光照强度: %.0f lux\n", light_level);
          }

          // 发送到语音模块
          Serial1.print("C");

          // 光照度限制在0-255范围内
          uint8_t light_value;
          if (light_level > 255.0)
          {
            light_value = 255;
          }
          else if (light_level < 0.0)
          {
            light_value = 0;
          }
          else
          {
            light_value = (uint8_t)light_level;
          }

          Serial1.write(light_value);
        }
        // 返回时间 "R":{"21":"5"}
        else if (value == VOICE_SUB_GET_TIME)
        {
          ntptime.month = 12;
          ntptime.day = 23;
          ntptime.hour = 23;
          ntptime.minute = 33;
          ntptime.weekday = 7;

          Serial.print("返回时间: ");
          Serial.print(ntptime.month);
          Serial.print("月");
          Serial.print(ntptime.day);
          Serial.print("日 ");
          Serial.print(ntptime.hour);
          Serial.print(":");
          Serial.print(ntptime.minute);
          Serial.print("星期 ");
          Serial.println(ntptime.weekday);

          Serial1.print("D"); // 月 日 时 分 星期
          Serial1.write((uint8_t)ntptime.month);
          Serial1.write((uint8_t)ntptime.day);
          Serial1.write((uint8_t)ntptime.hour);
          Serial1.write((uint8_t)ntptime.minute);
          Serial1.write((uint8_t)ntptime.weekday);
        }
        // 返回IP地址 "R":{"21":"6"}
        else if (value == VOICE_SUB_GET_IP)
        {
          Serial.print("返回IP地址: ");
          Serial.println(WiFi.localIP());

          Serial1.print("E");
          Serial1.write(WiFi.localIP()[0]);
          Serial1.write(WiFi.localIP()[1]);
          Serial1.write(WiFi.localIP()[2]);
          Serial1.write(WiFi.localIP()[3]);
        }
        // 触发上电播报 "R":{"21":"7"}
        else if (value == VOICE_SUB_BOOT_ANNOUNCE)
        {
          Serial.println("上电播报");
          Serial1.print("FF");
        }
        // 定时时间提醒 "R":{"21":"8"}
        else if (value == VOICE_SUB_TIMER_ALERT)
        {
          Serial.println("定时时间提醒");
          Serial1.print("GG");
        }
        // 定时时间查询 "R":{"21":"9"}
        else if (value == VOICE_SUB_QUERY_TIMER)
        {
          Serial.println("查询定时时间");
          uint16_t total_minutes = timer_data.base_minutes + timer_data.extra_minutes;
          uint8_t hour = total_minutes / 60;   // 小时部分
          uint8_t minute = total_minutes % 60; // 分钟部分

          Serial.print("总时间(分钟): ");
          Serial.println(total_minutes);
          Serial.print("小时: ");
          Serial.print(hour);
          Serial.print(" 分钟: ");
          Serial.println(minute);

          Serial1.print('H');
          Serial1.write(minute); // 先发送分钟
          Serial1.write(hour);   // 再发送小时
        }
        // 翻转舵机控制的开关角度映射关系 "R":{"21":"10"}
        else if (value == VOICE_SUB_INVERT_SERVO)
        {
          // 直接翻转舵机控制方向
          g_servo_status.invert_direction = !g_servo_status.invert_direction;

          // 修改Flash储存的设置
          sf_table.write(STORAGE_SERVO_INVERT_DIRECTION, g_servo_status.invert_direction);
          sf_table.save(); // 保存修改到Flash

          Serial.print("舵机方向已翻转: ");
          Serial.println(g_servo_status.invert_direction ? "反转" : "正常");
        }
        // 重启ESP32 "R":{"21":"11"}
        else if (value == VOICE_SUB_REBOOT)
        {
          Serial.println("收到重启指令,正在重启ESP32...");
          // 重启ESP32
          ESP.restart();
        }
        // 增大音量 "R":{"21":"12"}
        else if (value == VOICE_SUB_VOLUME_UP)
        {
          if (g_voice_assistant_data.volume_level < 7)
          {
            g_voice_assistant_data.volume_level++;
            Serial.printf("音量增大: 当前音量等级 %d/7\n", g_voice_assistant_data.volume_level);

            // 修改Flash储存的设置
            sf_table.write(STORAGE_VOICE_VOLUME_LEVEL, g_voice_assistant_data.volume_level);
            sf_table.save(); // 保存修改到Flash

            // 等待语音助手播报"正在设置"
            vTaskDelay(pdMS_TO_TICKS(500));
            // 发送音量设置指令给语音模块: 'I' + 音量值(1-7)
            Serial1.write('I');                                 // 控制指令 'I' (ASCII 73)
            Serial1.write(g_voice_assistant_data.volume_level); // 音量值
          }
          else
          {
            // 等待语音助手播报"正在设置"
            vTaskDelay(pdMS_TO_TICKS(500));
            // 暂时没有添加最大最小音量的单独播报语音，暂时用重复设置来替代
            Serial1.write('I');                                 // 控制指令 'I' (ASCII 73)
            Serial1.write(g_voice_assistant_data.volume_level); // 音量值

            Serial.println("音量已最大 (7/7)");
          }
        }
        // 减小音量 "R":{"21":"13"}
        else if (value == VOICE_SUB_VOLUME_DOWN)
        {
          if (g_voice_assistant_data.volume_level > 1)
          {
            g_voice_assistant_data.volume_level--;
            Serial.printf("音量减小: 当前音量等级 %d/7\n", g_voice_assistant_data.volume_level);

            // 修改Flash储存的设置
            sf_table.write(STORAGE_VOICE_VOLUME_LEVEL, g_voice_assistant_data.volume_level);
            sf_table.save(); // 保存修改到Flash

            // 等待语音助手播报"正在设置"
            vTaskDelay(pdMS_TO_TICKS(500));
            // 发送音量设置指令给语音模块: 'I' + 音量值(1-7)
            Serial1.write('I');                                 // 控制指令 'I' (ASCII 73)
            Serial1.write(g_voice_assistant_data.volume_level); // 音量值
          }
          else
          {
            // 等待语音助手播报"正在设置"
            vTaskDelay(pdMS_TO_TICKS(500));
            // 暂时没有添加最大最小音量的单独播报语音，暂时用重复设置来替代
            Serial1.write('I');                                 // 控制指令 'I' (ASCII 73)
            Serial1.write(g_voice_assistant_data.volume_level); // 音量值

            Serial.println("音量已最小 (1/7)");
          }
        }
      }
      else
      {
        Serial.printf("[Error] Voice sub-command value %d out of range [%d, %d].\n", value, VOICE_SUB_MIN, VOICE_SUB_MAX);
      }
    }
    // 设置定时任务提醒 "R":{"22":"10"}//10时间单位分钟
    else if (commandId == VOICE_SET_TIMER_BASE)
    {
      if (value > 0 && value < 256)
      {
        timer_data.base_minutes = value;
        timer_data.extra_minutes = 0; // 重置额外时间
        timer_data.timer_active = 1;
        timer_data.timer_start_time = millis(); // 记录启动时间

        Serial.print("设置基础定时时间: ");
        Serial.print(value);
        Serial.println(" 分钟");
      }
      else if (value == 0)
      {
        // 清除定时
        timer_data.base_minutes = 0;
        timer_data.extra_minutes = 0;
        timer_data.timer_active = 0;
        Serial.println("清除定时时间");
      }
    }
    // 增加定时时间 "R":{"23":"10"}
    else if (commandId == VOICE_ADD_TIMER_EXTRA)
    {
      if (timer_data.timer_active) // 只在定时器激活时允许调整
      {
        if (value > 0 && value < 256)
        {
          timer_data.extra_minutes += value;

          Serial.print("增加定时时间: ");
          Serial.print(value);
          Serial.print(" 分钟, 当前总时间: ");
          Serial.println(timer_data.base_minutes + timer_data.extra_minutes);
        }
      }
    }
    // 打开关闭上电播报 "R":{"24":"0"}
    else if (commandId == VOICE_SET_BOOT_ANNOUNCE)
    {
      if (value == 1 || value == 0)
      {
        g_voice_assistant_data.enable_power_on_announcement = value;
        // 修改Flash储存的设置
        sf_table.write(STORAGE_VOICE_POWER_ON_ANNOUNCEMENT, g_voice_assistant_data.enable_power_on_announcement);
        sf_table.save(); // 保存修改到Flash

        Serial.print("设置上电播报: ");
        Serial.println(value == 1 ? "打开" : "关闭");
      }
    }
    // 设置音量 "R":{"25":"1-7"}
    else if (commandId == VOICE_SET_VOLUME_DIRECT)
    {
      if (value >= 1 && value <= 7)
      {
        // 设置音量
        g_voice_assistant_data.volume_level = value;

        // 等待语音助手播报"正在设置"
        vTaskDelay(pdMS_TO_TICKS(500));

        // 修改Flash储存的设置
        sf_table.write(STORAGE_VOICE_VOLUME_LEVEL, g_voice_assistant_data.volume_level);
        sf_table.save(); // 保存修改到Flash

        // 发送音量设置指令给语音模块: 'I' + 音量值(0-7)
        Serial1.write('I');   // 控制指令 'I' (ASCII 73)
        Serial1.write(value); // 音量值

        Serial.printf("设置音量: %d/7\n", value);
      }
      else
      {
        Serial.printf("音量值超出范围 (1-7): %d\n", value);
      }
    }
    // 设置点灯科技开关 "R":{"26":"0"}// 0 1
    else if (commandId == VOICE_SET_BLINKER_ENABLE)
    {
      if (value == 0 || value == 1)
      {
        // 设置点灯科技开关状态
        bool enable = (value == 1);

        // 修改Flash储存的设置
        sf_table.write(STORAGE_BLINKER_ENABLE, enable);
        sf_table.save(); // 保存修改到Flash

        // 这里可以根据需要添加实际的Blinker开关逻辑
        // 例如：if (enable) { blinker_enable(); } else { blinker_disable(); }

        Serial.printf("设置点灯科技开关: %s\n", enable ? "开启" : "关闭");
      }
      else
      {
        Serial.printf("点灯科技开关值无效 (只能是0或1): %d\n", value);
      }
    }
  }
}

// 处理语音助手的定时提醒功能
void timer_handler()
{
  // static uint16_t time_miniture = 0;

  if (timer_data.timer_active)
  {
    // // 输出定时器开启时间
    // time_miniture += 1;
    // Serial.print("倒计时定时器已经计时: ");
    // Serial.print(time_miniture);
    // Serial.print(" 秒 ");

    // Serial.print(" 倒计时剩余: ");
    // Serial.print(timer_data.base_minutes + timer_data.extra_minutes);
    // Serial.println(" 分钟");

    // 每分钟检查一次
    if ((uint32_t)(millis() - timer_data.timer_start_time) >= 60000)
    {
      timer_data.timer_start_time = millis();
      // 如果额外时间大于0
      if (timer_data.extra_minutes > 0)
      {
        timer_data.extra_minutes--; // 减少额外时间
      }

      // 如果额外时间归零则减少基础时间
      if (timer_data.extra_minutes == 0)
      {
        if (timer_data.base_minutes > 0)
        {
          timer_data.base_minutes--; // 减少基础时间
        }
      }

      // 如果基础时间也归零
      if (timer_data.extra_minutes == 0)
      {
        timer_data.timer_active = 0;
        Serial1.print("GG"); // 发送提醒
        Serial.println("定时时间到");
      }
    }
  }
  // else
  // {
  //   // 重置计时
  //   time_miniture = 0;
  // }
}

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

  // 根据指令前缀，分发到不同的处理模块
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
  if (Serial.available() > 0)
  {
    uint8_t i = Serial.read();
    sf_parse.get(i); // 传入信息，开始识别

    // rc_state = true;       // 表示开始接收信息
    // time = millis();       // 更新时间戳
    // data_rcive += (char)i; //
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

  //==--==|处理空闲接收|==--==//
  // if (rc_state)
  // {
  //   // 10ms空闲后结算串口数据
  //   if ((uint32_t)(millis() - time) >= 10)
  //   {
  //     rc_state = false; // 接收完成
  //     Serial.println(data_rcive);
  //     data_rcive = ""; // 清空,准备下一次接收
  //   }
  // }
  // else
  // {
  //   time = millis();
  // }
}

//====================|传感器初始化调用|====================//

/**
 * @brief 初始化I2C总线
 */
void i2c_init()
{
  Serial.println("[I2C] 初始化I2C总线...");
  Wire.begin(I2C_SDA, I2C_SCL);
  Serial.println("[I2C] I2C总线初始化完成");
}

/**
 * @brief 初始化所有传感器
 */
void sensors_init()
{
  Serial.println("[传感器] 开始初始化所有传感器...");

  // 初始化I2C总线
  i2c_init();

  vTaskDelay(pdMS_TO_TICKS(10)); // 确保I2C稳定
  // 初始化SHT40
  if (sht40_init())
  {
    Serial.println("[传感器] SHT40初始化成功");
  }
  else
  {
    Serial.println("[传感器] SHT40初始化失败");
  }

  vTaskDelay(pdMS_TO_TICKS(100)); // 确保传感器稳定
  // 初始化BH1750
  if (bh1750_init())
  {
    Serial.println("[传感器] BH1750初始化成功");
  }
  else
  {
    Serial.println("[传感器] BH1750初始化失败");
  }

  Serial.println("[传感器] 所有传感器初始化完成");
}

// 传感器数据读取函数
void read_sensor_data(void)
{
  // 软件定时器，读取传感器数据
  // 处理时间戳溢出：当millis()溢出后，current - previous 结果为负数 强制转换为与millis()相同的uint32_t类型
  // 利用无符号整数减法自动回绕特性计算正确时间差
  static uint32_t last_sensor_read_time = 0;
  if ((uint32_t)(millis() - last_sensor_read_time) >= SENSOR_READ_INTERVAL)
  {
    last_sensor_read_time = millis();
    // 更新传感器数据
    sensor_status_t status;
    float sensor_value;

    // 更新SHT40数据
    status = sht40_update_data();
    switch (status)
    {
    case SENSOR_OK:
      // 获取并打印温度
      status = sht40_get_temperature(&sensor_value);
      if (status == SENSOR_OK)
      {
        Serial.printf("[SHT40] 温度: %.1f°C\n", sensor_value);
      }
      else
      {
        Serial.printf("[SHT40] 获取温度失败: %d\n", status);
      }

      // 获取并打印湿度
      status = sht40_get_humidity(&sensor_value);
      if (status == SENSOR_OK)
      {
        Serial.printf("[SHT40] 湿度: %.1f%%\n", sensor_value);
      }
      else
      {
        Serial.printf("[SHT40] 获取湿度失败: %d\n", status);
      }
      break;

    case SENSOR_NOT_INITIALIZED:
      Serial.println("[SHT40] 错误: 传感器未初始化");
      break;

    case SENSOR_READ_FAILURE:
      Serial.println("[SHT40] 错误: 读取传感器数据失败");
      break;

    default:
      Serial.printf("[SHT40] 未知错误: %d\n", status);
      break;
    }

    // 更新BH1750数据
    status = bh1750_update_data();
    switch (status)
    {
    case SENSOR_OK:
      // 获取并打印光照强度
      status = bh1750_get_light_level(&sensor_value);
      if (status == SENSOR_OK)
      {
        Serial.printf("[BH1750] 光照强度: %.0f lux\n", sensor_value);
      }
      else
      {
        Serial.printf("[BH1750] 获取光照强度失败: %d\n", status);
      }
      break;

    case SENSOR_NOT_INITIALIZED:
      Serial.println("[BH1750] 错误: 传感器未初始化");
      break;

    case SENSOR_READ_FAILURE:
      Serial.println("[BH1750] 错误: 读取传感器数据失败");
      break;

    default:
      Serial.printf("[BH1750] 未知错误: %d\n", status);
      break;
    }

    Serial.println("---------------------------");
  }
}

/**
 * @brief 从Flash加载舵机设置数据
 * @note 如果读取的数值无效，则使用默认值并保存到Flash
 */
void servo_load_settings_from_flash()
{
  Serial.println("[舵机] 正在从Flash加载设置数据...");

  // 读取舵机方向翻转设置
  int invert_direction = sf_table.readInt(STORAGE_SERVO_INVERT_DIRECTION);

  // 检查读取的值是否有效 (应为0或1)
  if (invert_direction == 0 || invert_direction == 1)
  {
    g_servo_status.invert_direction = invert_direction;
    Serial.printf("[舵机] 从Flash读取: 舵机方向翻转已%s\n",
                  invert_direction ? "启用" : "禁用");
  }
  else
  {
    // 无效值，使用默认值（不翻转）
    g_servo_status.invert_direction = 0; // 默认不翻转
    Serial.printf("[舵机] 警告: Flash中的方向设置值 %d 无效，使用默认值(不翻转)\n", invert_direction);

    // 将默认值写回Flash（按照你的要求）
    sf_table.write(STORAGE_SERVO_INVERT_DIRECTION, g_servo_status.invert_direction);
    sf_table.save(); // 保存修改到Flash
    Serial.println("[舵机] 已将默认设置保存到Flash");
  }

  Serial.println("[舵机] Flash设置数据加载完成");
}

/**
 * @brief 恢复语音模块的断电前设置数据
 * @note 从sf_table中读取存储的设置数据，并进行有效性检查
 */
void voice_assistant_restore_settings()
{
  Serial.println("[语音助手] 正在恢复断电前设置数据...");

  // 读取是否执行上电播报设置（位置1）
  int power_on_announcement = sf_table.readInt(1);
  if (power_on_announcement == 1)
  {
    g_voice_assistant_data.enable_power_on_announcement = true;
    Serial.println("[语音助手] 设置: 上电播报已启用");
  }
  else if (power_on_announcement == 0)
  {
    g_voice_assistant_data.enable_power_on_announcement = false;
    Serial.println("[语音助手] 设置: 上电播报已禁用");
  }
  else
  {
    // 无效值，使用默认设置
    g_voice_assistant_data.enable_power_on_announcement = true; // 默认启用

    // 修改Flash储存的设置
    sf_table.write(STORAGE_VOICE_POWER_ON_ANNOUNCEMENT, g_voice_assistant_data.enable_power_on_announcement);
    sf_table.save(); // 保存修改到Flash

    Serial.printf("[语音助手] 警告: 无效的上电播报设置值 %d，使用默认值(启用)\n", power_on_announcement);
  }

  // 读取语音助手音量设置（位置2）
  int volume_level = sf_table.readInt(2);
  if (volume_level >= 1 && volume_level <= 7)
  {
    g_voice_assistant_data.volume_level = volume_level;
    Serial.printf("[语音助手] 设置: 音量已设置为 %d/7\n", volume_level);
  }
  else
  {
    // 无效值，使用默认音量5
    g_voice_assistant_data.volume_level = 5; // 默认音量

    // 修改Flash储存的设置
    sf_table.write(STORAGE_VOICE_VOLUME_LEVEL, g_voice_assistant_data.volume_level);
    sf_table.save(); // 保存修改到Flash

    Serial.printf("[语音助手] 警告: 无效的音量设置值 %d，使用默认值5\n", volume_level);
  }

  Serial.println("[语音助手] 断电前设置数据恢复完成");
}

// 语音助手初始化
void voice_assistant_init()
{
  Serial.println("[语音助手] 开始初始化...");

  // 通过串口通知开始初始化
  Serial1.print(">>VOICE_INIT_START<<"); // 发送初始化开始标志
  delay(10);                             // 短暂延迟确保发送完成

  // 恢复断电前的设置数据
  voice_assistant_restore_settings();

  // 初始化串口连接语音模块
  Serial1.begin(9600, SERIAL_8N1, 1, 0);
  Serial.println("[语音助手] 串口初始化完成");

  // 延迟确保语音模块就绪
  vTaskDelay(pdMS_TO_TICKS(100));

  // 执行上电播报（使用默认音量5）
  if (g_voice_assistant_data.enable_power_on_announcement)
  {
    Serial.println("[语音助手] 执行上电播报...");
    Serial1.print("FF"); // 上电播报指令

    // 延迟1500ms等待播报完成
    vTaskDelay(pdMS_TO_TICKS(1500));
  }
  else
  {
    Serial.println("[语音助手] 上电播报已禁用");
  }

  // 设置用户配置的音量（只有当音量不是5时才设置）
  if (g_voice_assistant_data.volume_level != 5 && g_voice_assistant_data.volume_level >= 1 && g_voice_assistant_data.volume_level <= 7)
  {
    Serial.printf("[语音助手] 设置音量: %d/7\n", g_voice_assistant_data.volume_level);
    Serial1.write('I');                                 // 音量控制指令 'I'
    Serial1.write(g_voice_assistant_data.volume_level); // 音量值

    // 延迟确保音量设置完成
    vTaskDelay(pdMS_TO_TICKS(100));
  }
  else
  {
    Serial.println("[语音助手] 音量为默认值5，跳过设置");
  }

  Serial.println("[语音助手] 初始化完成");
}

// 外设初始化
void peripheral_setup()
{
  Serial.println("[外设服务] 开始初始化...");
  Serial.println("[传感器服务] 等待存储系统初始化完成...");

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
      Serial.println("[传感器服务] 存储系统已就绪，开始初始化传感器...");
    }
  }
  else
  {
    Serial.println("[传感器服务] 事件组未创建，直接初始化...");
    // 原有的传感器初始化代码
  }

  // UART1连接ASRPro语音模块UART2
  // io1   RX1
  // io0   TX1
  // 使用Serial1与语音模块通信
  // 初始化语音助手（包含串口初始化、上电播报、音量设置）
  voice_assistant_init();

  // 初始化舵机
  servo_load_settings_from_flash();
  servo_init();

  // 初始化所有传感器
  sensors_init();

  // 初始化非阻塞指令解析器
  sf_parse.begin(sf_parse_Data_Read, sf_parse_Callback, true);

  Serial.println("[外设服务] 初始化完成");
}

// 外设更新处理 1ms任务
void peripheral_update()
{
  // 软件定时器 1000ms 任务
  // 处理时间戳溢出：当millis()溢出后，current - previous 结果为负数 强制转换为与millis()相同的uint32_t类型
  // 利用无符号整数减法自动回绕特性计算正确时间差
  static uint32_t last_1000ms_tick = 0;
  if ((uint32_t)(millis() - last_1000ms_tick) >= 1000)
  {
    last_1000ms_tick = millis();

    // 更新倒计时
    timer_handler();
    // 更新传感器数值
    read_sensor_data();
  }

  // 1ms任务
  sf_parse.run(); // 监听和解析
}
