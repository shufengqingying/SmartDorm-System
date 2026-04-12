#ifndef NETWORK_API_H
#define NETWORK_API_H

#include <Arduino.h>

//==========|网络模块对外接口|==========

//==========|蓝牙HID设备|==========

typedef enum
{
    Disabled = 0,        // 0: 未启用
    Mouse = 1,           // 1: 鼠标
    KeyboardMouse = 2,   // 2: 键鼠
    Keyboard = 3,        // 3: 键盘
    TouchPad = 4,        // 4: 触摸板
    AbsoluteMouse = 5,   // 5: 绝对坐标鼠标
    DEVICE_MODE_MAX = 10 // 枚举上限
} DeviceMouseMode_t;
/**
 * @brief 设置蓝牙HID设备模式
 * @param mode 设备模式
 */
extern void ble_hid_set_mode(DeviceMouseMode_t mode);

// ==--==|蓝牙鼠标接口|==--==

/**
 * @brief 初始化BLE鼠标
 */
extern void network_BleMouse_init();
/**
 * @brief 停止BLE鼠标
 */
extern void network_BleMouse_end();
/**
 * @brief 获取BLE鼠标连接状态
 * @return true 已连接，false 未连接
 */
extern bool network_BleMouse_get_status();
/**
 * @brief 查询蓝牙鼠标是否已启用
 * @return true 已启用，false 已禁用
 */
extern bool ble_mouse_is_enabled(void);
/**
 * @brief 查询蓝牙鼠标是否已初始化
 * @return true 已初始化，false 未初始化
 */
extern bool ble_mouse_is_initialized(void);
/**
 * @brief 检查BLE鼠标按钮是否被按下
 * @param button 按钮类型
 * @return true 按钮被按下，false 按钮被释放
 */
extern bool network_BleMouse_is_pressed(uint8_t button);
/**
 * @brief 设置BLE鼠标电池电量
 * @param level 电池电量等级（0-100）
 */
extern void network_BleMouse_set_battery(uint8_t level);
/**
 * @brief 移动BLE鼠标光标和滚轮
 * @param x 水平移动量（-127 到 127）
 * @param y 垂直移动量（-127 到 127）
 * @param wheel 垂直滚轮移动量（-127 到 127）
 * @param hWheel 水平滚轮移动量（-127 到 127）
 */
extern void network_BleMouse_move(signed char x, signed char y, signed char wheel, signed char hWheel);
/**
 * @brief 点击BLE鼠标按钮
 * @param button 按钮类型
 */
extern void network_BleMouse_click(uint8_t button);

/**
 * @brief 按下BLE鼠标按钮
 * @param button 按钮类型
 */
extern void network_BleMouse_press(uint8_t button);

/**
 * @brief 释放BLE鼠标按钮
 * @param button 按钮类型
 */
extern void network_BleMouse_release(uint8_t button);

//==========|WiFi接口|==========

/**
 * @brief 设置STA模式启用状态
 * @param enable 启用状态：1-启用，0-禁用
 */
extern void wifi_config_set_sta_enable(bool enable);
/**
 * @brief 设置AP模式启用状态
 * @param enable 启用状态：1-启用，0-禁用
 */
extern void wifi_config_set_ap_enable(bool enable);

/**
 * @brief 获取STA模式启用状态
 * @return uint8_t 1-启用，0-禁用
 */
extern uint8_t wifi_config_get_sta_enable(void);
/**
 * @brief 获取AP模式启用状态
 * @return uint8_t 1-启用，0-禁用
 */
extern uint8_t wifi_config_get_ap_enable(void);

#endif // NETWORK_API_H
