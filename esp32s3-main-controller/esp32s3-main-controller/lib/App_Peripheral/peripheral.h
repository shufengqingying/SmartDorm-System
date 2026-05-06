#ifndef PERIPHERAL_H
#define PERIPHERAL_H

#include "Arduino.h"
#include "app_global_types.h"   // 系统全局类型定义
#include "app_rtos_resources.h" // 系统 RTOS 全局资源

#include <Wire.h> // 用于SHT40和BH1750传感器的I2C通信

#define I2C_SDA 4
#define I2C_SCL 5
#define I2C_FREQ 100000 // I2C频率100kHz

#define FACTORY_RESET_HOLD_TIME 5000                       // 恢复出厂设置长按时间（毫秒）
#define SHT40_UPDATE_INTERVAL_MS 3000                      // SHT40传感器更新间隔
#define BH1750_UPDATE_INTERVAL_MS SHT40_UPDATE_INTERVAL_MS // BH1750传感器更新间隔

//==--==|工具中间件库|==--==
#if (FEATURE_STORAGE_ENABLE == FEATURE_ON) // 判断存储模块功能是否开启
#include "SF_FlashTable.h"                 // Flash 表格
#endif

#if (FEATURE_PARSER_ENABLE == FEATURE_ON) // 判断数据解析库功能是否开启
#include "SF_Parsing.h"                   //数据解析库
#endif

#if (FEATURE_BUTTON_ENABLE == FEATURE_ON) // 判断按键功能是否开启
#include "SF_button.h"                    // 按键库
#endif

#include "SF_HeartLink.h" //网络心跳管理库


#endif // PERIPHERAL_H