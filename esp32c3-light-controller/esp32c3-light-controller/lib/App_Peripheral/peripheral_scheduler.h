#ifndef PERIPHERAL_SCHEDULER_H
#define PERIPHERAL_SCHEDULER_H

#include "Arduino.h"

/*
 * 外设模块调度头文件
 * 供调度器调用外设模块的 init/loop 接口
 * 仅供 app_scheduler.cpp 内部使用
 */

/**
 * @brief 外设模块初始化
 */
extern void peripheral_init();

/**
 * @brief 外设模块主循环
 * @note 调用间隔: 5ms
 */
extern void peripheral_loop();

#endif // PERIPHERAL_SCHEDULER_H
