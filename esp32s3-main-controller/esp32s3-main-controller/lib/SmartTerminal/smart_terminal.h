#ifndef _smart_terminal_H_
#define _smart_terminal_H_
#include <Arduino.h>

extern uint16_t localPort; // 定义端口

// 用于向智能宿舍管理系统页面传递传感器数据
extern QueueHandle_t sensorDataQueue;
// 户外传感器数据队列
extern QueueHandle_t outdoorSensorDataQueue;

extern void smart_terminal_init(); // 初始化
extern void smart_terminal_loop(); // 循环运行

//=--==|网络相关|==--==//
extern void network_setup();
extern void network_update();

//=--==|LVGL后端管理|==--==//
extern void lvgl_backend_setup();
extern void lvgl_backend_update();

//=--==|外设相关|==--==//
void peripheral_setup();
void peripheral_update();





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