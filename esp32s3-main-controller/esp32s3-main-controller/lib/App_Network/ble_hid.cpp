#include "network.h"     // 网络服务头文件
#include "network_api.h" // 网络模块对外接口

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

// 日志标签
#define LOG_TAG "BleHidModule"

#if ENABLE_LOG_INFO
#define LOG_INFO(fmt, ...) SF_Log_Info(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(fmt, ...) \
  do                       \
  {                        \
  } while (0)
#endif

#if ENABLE_LOG_WARN
#define LOG_WARN(fmt, ...) SF_Log_Warn(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(fmt, ...) \
  do                       \
  {                        \
  } while (0)
#endif

#if ENABLE_LOG_ERROR
#define LOG_ERROR(fmt, ...) SF_Log_Error(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_ERROR(fmt, ...) \
  do                        \
  {                         \
  } while (0)
#endif

#if ENABLE_LOG_DEBUG
#define LOG_DEBUG(fmt, ...) SF_Log_Debug(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(fmt, ...) \
  do                        \
  {                         \
  } while (0)
#endif

BleMouse bleMouse("SmartTerminal_Mouse", "SFQY", 10); // 可自定义设备名、制造商、电池电量

/**
 * 总共有5种设备，有一个总的  设备配置结构体  储存设备类型和每种设备的初始化状态
 *
 * 总共有五种设备 按顺序为 鼠标 键鼠 键盘 触摸板 绝对坐标鼠标
 *
 * 本文件中按顺序实现每一种设备的操作API
 *
 */

// 蓝牙HID设备初始化状态枚举
typedef enum
{
  BLE_HID_DISABLED = 0, // 已禁用
  BLE_HID_INITIALIZED   // 已初始化
} network_ble_hid_state_t;

// 蓝牙HID配置结构体
typedef struct
{
  DeviceMouseMode_t mode;                       // 当前设备模式枚举
  network_ble_hid_state_t mouse_state;          // 鼠标初始化状态
  network_ble_hid_state_t keyboard_mouse_state; // 键鼠初始化状态
  network_ble_hid_state_t keyboard_state;       // 键盘初始化状态
  network_ble_hid_state_t touchpad_state;       // 触摸板初始化状态
  network_ble_hid_state_t absolute_mouse_state; // 绝对坐标鼠标初始化状态
} network_ble_hid_config_t;

network_ble_hid_config_t s_ble_mouse = {
    .mode = Disabled,
    .mouse_state = BLE_HID_DISABLED};

void ble_hid_set_mode(DeviceMouseMode_t mode)
{
  s_ble_mouse.mode = mode;
  LOG_INFO("[蓝牙HID设备] 模式设置为: %d", mode);
}

//==========|蓝牙鼠标接口|==========

bool ble_mouse_is_enabled(void)
{
  return s_ble_mouse.mode;
}
bool ble_mouse_is_initialized(void)
{
  return (s_ble_mouse.mouse_state == BLE_HID_INITIALIZED);
}
void network_BleMouse_init(void)
{
  if (s_ble_mouse.mode != Mouse)
  {
    LOG_INFO("[蓝牙鼠标] 功能未启用，跳过初始化");
    return;
  }
  if (s_ble_mouse.mouse_state == BLE_HID_INITIALIZED)
  {
    LOG_INFO("[蓝牙鼠标] 已经初始化，跳过");
    return;
  }

  LOG_INFO("[蓝牙鼠标] 开始初始化...");
  bleMouse.begin();

  s_ble_mouse.mouse_state = BLE_HID_INITIALIZED;
  LOG_INFO("[蓝牙鼠标] 初始化完成");
}
void network_BleMouse_end()
{
  // 检查是否可以操作（必须已初始化）
  if (!ble_mouse_is_initialized())
  {
    return; // 直接返回，不执行任何操作
  }
  bleMouse.end();
}
bool network_BleMouse_get_status()
{
  // 检查是否可以操作（必须已初始化）
  if (!ble_mouse_is_initialized())
  {
    return false; // 直接返回，不执行任何操作
  }
  return bleMouse.isConnected();
}
bool network_BleMouse_is_pressed(uint8_t button)
{
  // 检查是否可以操作（必须已初始化）
  if (!ble_mouse_is_initialized())
  {
    return false; // 直接返回，不执行任何操作
  }
  return bleMouse.isPressed(button);
}
void network_BleMouse_set_battery(uint8_t level)
{
  // 检查是否可以操作（必须已初始化）
  if (!ble_mouse_is_initialized())
  {
    return; // 直接返回，不执行任何操作
  }
  bleMouse.setBatteryLevel(level);
}
void network_BleMouse_move(signed char x, signed char y, signed char wheel, signed char hWheel)
{
  // 检查是否可以操作（必须已初始化）
  if (!ble_mouse_is_initialized())
  {
    return; // 直接返回，不执行任何操作
  }
  bleMouse.move(x, y, wheel, hWheel);
}
void network_BleMouse_click(uint8_t button)
{
  // 检查是否可以操作（必须已初始化）
  if (!ble_mouse_is_initialized())
  {
    return; // 直接返回，不执行任何操作
  }
  bleMouse.click(button);
}
void network_BleMouse_press(uint8_t button)
{
  // 检查是否可以操作（必须已初始化）
  if (!ble_mouse_is_initialized())
  {
    return; // 直接返回，不执行任何操作
  }
  bleMouse.press(button);
}
void network_BleMouse_release(uint8_t button)
{
  // 检查是否可以操作（必须已初始化）
  if (!ble_mouse_is_initialized())
  {
    return; // 直接返回，不执行任何操作
  }
  bleMouse.release(button);
}
