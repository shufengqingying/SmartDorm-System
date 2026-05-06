#ifndef NETWORK_SCHEDULER_H
#define NETWORK_SCHEDULER_H

#include "Arduino.h"

/*
 * 网络模块调度头文件
 * 供调度器调用网络模块的 init/loop 接口
 * 仅供 app_scheduler.cpp 内部使用
 */

/**
 * @brief 网络模块初始化
 */
extern void network_init();

/**
 * @brief 网络模块主循环
 * @note 调用间隔: 5ms
 */
extern void network_loop();

#endif // NETWORK_SCHEDULER_H