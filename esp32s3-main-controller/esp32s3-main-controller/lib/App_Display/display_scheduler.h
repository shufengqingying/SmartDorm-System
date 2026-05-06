#ifndef DISPLAY_SCHEDULER_H
#define DISPLAY_SCHEDULER_H

#include "Arduino.h"

/*
 * 显示模块调度头文件
 * 供调度器调用显示模块的 init/loop 接口
 * 仅供 app_scheduler.cpp 内部使用
 */

/**
 * @brief 显示模块初始化
 */
extern void display_init();

/**
 * @brief 显示模块主循环
 * @note 调用间隔: 5ms
 */
extern void display_loop();

#endif // DISPLAY_SCHEDULER_H
