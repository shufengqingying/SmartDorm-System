/**
 * @file     SmartTerminal.h
 * @brief    智能终端主头文件 - 包含所有模块的接口声明
 * @author   [你的名字]
 * @version  v1.0
 * @date     2023-01-01
 * @license  MIT
 *
 * @details  本文件定义了智能终端系统的所有模块接口，采用三层架构设计：
 *           1. 主程序调度层
 *           2. 功能模块层
 *           3. 基础库调用层
 *
 *           各模块的详细说明请参阅对应的源文件。
 */

#ifndef SMART_TERMINAL_H
#define SMART_TERMINAL_H
#include <Arduino.h>

// 项目内部头文件
#include "smart_terminal_defs.h" // 类型定义：枚举、结构体、常量
#include "smart_terminal_rtos.h" // FreeRTOS相关：队列、事件组、任务句柄

//==========|主程序调度层|==========

/**
 * @brief 智能终端系统初始化
 * @note 主调度层: 创建系统事件组并初始化所有子系统任务
 *       包括: LVGL后端、网络、外设、存储等任务
 * @return void
 */
extern void smart_terminal_init(void);

/**
 * @brief 智能终端主循环
 * @note 主调度层: 系统主循环处理，周期性执行监控和状态检查
 * @return void
 */
extern void smart_terminal_loop(void);

//==========|功能模块层:网络通信|==========

/**
 * @brief 网络子系统初始化
 * @note 功能模块层: 初始化网络连接、协议栈和相关配置
 * @return void
 */
extern void network_init(void);

/**
 * @brief 网络子系统循环处理
 * @note 功能模块层: 处理网络状态监控、数据收发和连接维护
 *       更新间隔: 5ms
 * @return void
 */
extern void network_loop(void);

//==========|功能模块层:图形界面|==========

/**
 * @brief LVGL图形系统初始化
 * @note 功能模块层: 初始化LVGL图形库、显示驱动和输入设备
 * @return void
 */
extern void lvgl_backend_init(void);

/**
 * @brief LVGL图形系统循环处理
 * @note 功能模块层: 处理LVGL任务调度、屏幕刷新和输入事件
 *       更新间隔: 5ms
 * @return void
 */
extern void lvgl_backend_loop(void);

//==========|功能模块层:外设控制|==========

/**
 * @brief 外设子系统初始化
 * @note 功能模块层: 初始化GPIO、I2C、SPI、UART等外设接口
 * @return void
 */
extern void peripheral_init(void);

/**
 * @brief 外设子系统循环处理
 * @note 功能模块层: 处理外设状态监控、数据采集和控制输出
 *       更新间隔: 5ms
 * @return void
 */
extern void peripheral_loop(void);

//==========|功能模块层:数据存储|==========

/**
 * @brief 存储子系统初始化
 * @note 功能模块层: 初始化Flash存储、文件系统和配置管理
 * @return void
 */
extern void storage_init(void);

/**
 * @brief 存储子系统循环处理
 * @note 功能模块层: 处理数据保存、配置更新和存储维护
 *       更新间隔: 100ms
 * @return void
 */
extern void storage_loop(void);
extern void handleFileSystemOp(FileSystemCmd commandId, String commandSign);
extern void handleFlashTableOp(FlashTableCmd commandId, String commandSign);

/*******
    -----
    SFQY:
    2025-8-27
    增加了FlashTable库，实现本地数据储存功能
    2025-11-19
    完全重构程序框架，实现三层分层架构


    B站主页链接：【疏风轻影的个人空间-哔哩哔哩】 https://b23.tv/c9Fy7Dj 按住Ctrl+单击打开
    QQ群：疏风的嵌入式交流群【378338535】 答案：疏风
*/

#endif