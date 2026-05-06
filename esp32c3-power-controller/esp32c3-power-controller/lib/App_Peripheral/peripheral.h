#ifndef PERIPHERAL_H
#define PERIPHERAL_H

#include "Arduino.h"

#define FACTORY_RESET_HOLD_TIME 5000 // 恢复出厂设置长按时间（毫秒）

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