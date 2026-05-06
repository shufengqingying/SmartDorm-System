#ifndef APP_INTERFACE_H
#define APP_INTERFACE_H

#include "Arduino.h"

/*
 * 应用核心对外接口
 * 提供 app_init() 和 app_loop() 两个顶层调度函数
 */

/**
 * @brief 应用初始化
 */
void app_init();

/**
 * @brief 应用主循环
 */
void app_loop();

#endif // APP_INTERFACE_H