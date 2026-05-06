#ifndef STORAGE_H
#define STORAGE_H

#include "Arduino.h"

//==--==|工具中间件库|==--==
#if (FEATURE_STORAGE_ENABLE == FEATURE_ON) // 判断存储模块功能是否开启
#include "SF_FlashTable.h"                 // Flash 表格
#endif

// 定义自动保存的倒计时时间，单位为毫秒
#define SAVE_DELAY_MS (60 * 1000) // 1分钟 = 60000ms
#define SAVE_SHORT_DELAY_MS 1300  // 短延时保存时间





#endif // STORAGE_H