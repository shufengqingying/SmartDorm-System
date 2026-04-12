// SF_Log.h
#ifndef SF_LOG_H
#define SF_LOG_H

#include <Arduino.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

/**
 * @brief 初始化日志系统
 */
extern void SF_Log_Init(void);

/**
 * @brief 日志系统循环处理
 */
extern void SF_Log_Loop(void);

/**
 * @brief 输出信息级别日志
 * @param tag 日志标签
 * @param format 格式化字符串
 * @param ... 可变参数
 */
extern void SF_Log_Info(const char *tag, const char *format, ...);

/**
 * @brief 输出警告级别日志
 * @param tag 日志标签
 * @param format 格式化字符串
 * @param ... 可变参数
 */
extern void SF_Log_Warn(const char *tag, const char *format, ...);

/**
 * @brief 输出错误级别日志
 * @param tag 日志标签
 * @param format 格式化字符串
 * @param ... 可变参数
 */
extern void SF_Log_Error(const char *tag, const char *format, ...);

/**
 * @brief 输出调试级别日志
 * @param tag 日志标签
 * @param format 格式化字符串
 * @param ... 可变参数
 */
extern void SF_Log_Debug(const char *tag, const char *format, ...);

/*******
---------
    SFQY:
    2026-1-1
    建立基础功能
    2026-2-21
    重构了系统逻辑


    B站主页链接：【疏风轻影的个人空间-哔哩哔哩】 https://b23.tv/c9Fy7Dj 按住Ctrl+单击打开
    QQ群：疏风的嵌入式交流群【378338535】
*/

#endif