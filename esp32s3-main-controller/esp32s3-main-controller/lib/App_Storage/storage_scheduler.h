#ifndef STORAGE_SCHEDULER_H
#define STORAGE_SCHEDULER_H

#include "Arduino.h"

/*
 * 存储模块调度头文件
 * 供调度器调用存储模块的 init/loop 接口
 * 仅供 app_scheduler.cpp 内部使用
 */

/**
 * @brief 存储模块初始化
 */
extern void storage_init();

/**
 * @brief 存储模块主循环
 * @note 调用间隔: 100ms
 */
extern void storage_loop();

#endif // STORAGE_SCHEDULER_H

