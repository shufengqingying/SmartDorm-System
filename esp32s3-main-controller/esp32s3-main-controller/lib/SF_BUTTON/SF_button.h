#ifndef SF_button_H
#define SF_button_H
#include <Arduino.h>

#define SF_BUTTON_DEBOUNCE_TIME 10         // 按键消抖判定时间（单位：ms）
#define SF_BUTTON_CLICK_TIMEOUT 500        // 单击事件最大间隔时间（按下到释放的最长判定周期）
#define SF_BUTTON_LONG_PRESS_THRESHOLD 800 // 长按触发阈值时间（持续按压超过该值时判定为长按）建议大于单击时间200ms
#define SF_BUTTON_MAX_CLICKS 32767         // 不大于int16_t的正数最大值32767
#define SF_BUTTON_CURRENT_TIME millis()    // 1ms时间戳计数值源 对于STM32 HAL库可以用HAL_GetTick()

/* Debounce time validation */
#if SF_BUTTON_DEBOUNCE_TIME < 10
#warning "[SF_button] Debounce time is too short (<10ms), may cause functional errors. Recommended range: 10-500ms."
#elif SF_BUTTON_DEBOUNCE_TIME > 500
#warning "[SF_button] Debounce time is too long (>500ms), may cause poor user experience. Recommended range: 10-500ms."
#endif

/* Click timeout validation */
#if SF_BUTTON_CLICK_TIMEOUT < SF_BUTTON_DEBOUNCE_TIME
#error "[SF_button] Click timeout must be greater than debounce time. Current values: debounce=SF_BUTTON_DEBOUNCE_TIME, click_timeout=SF_BUTTON_CLICK_TIMEOUT"
#elif SF_BUTTON_CLICK_TIMEOUT > 3000
#warning "[SF_button] Click timeout is too long (>3000ms), may cause poor user experience. Recommended to be less than 3000ms."
#endif

/* Long press threshold validation */
#if SF_BUTTON_LONG_PRESS_THRESHOLD < SF_BUTTON_CLICK_TIMEOUT
#error "[SF_button] Long press threshold must be greater than click timeout. Current values: click_timeout=SF_BUTTON_CLICK_TIMEOUT, long_press=SF_BUTTON_LONG_PRESS_THRESHOLD"
#elif SF_BUTTON_LONG_PRESS_THRESHOLD > 10000
#warning "[SF_button] Long press threshold is too long (>10000ms), may cause poor user experience. Recommended to be less than 10000ms."
#endif

/* Long press and click timeout difference validation */
#if (SF_BUTTON_LONG_PRESS_THRESHOLD - SF_BUTTON_CLICK_TIMEOUT) < 200
#warning "[SF_button] The difference between long press threshold and click timeout is too small (<200ms). This may cause poor user experience or functional issues. Recommended difference: at least 200ms."
#endif

/* Maximum clicks validation */
#if SF_BUTTON_MAX_CLICKS < 1
#error "[SF_button] Maximum clicks must be greater than 0"
#elif SF_BUTTON_MAX_CLICKS > 32767
#error "[SF_button] Maximum clicks exceeds int16_t positive maximum (32767). Please set a value between 1-32767."
#endif

typedef int16_t SF_Button_Event; // 使用int16_t而不是枚举

#define BUTTON_LONG_PRESS_START 0
#define BUTTON_LONG_PRESS_END -1

typedef enum
{
  SF_BUTTON_ERROR_NONE = 0,                     // 无错误
  SF_BUTTON_ERROR_READ_CALLBACK_NULL,           // 读取引脚回调函数为空
  SF_BUTTON_ERROR_INVALID_STATE,                // 无效的状态参数
  SF_BUTTON_ERROR_INVALID_PIN_VALUE,            // 引脚读取值非法（非0或1）
  SF_BUTTON_ERROR_DEBOUNCE_TIME_INVALID,        // 消抖时间无效
  SF_BUTTON_ERROR_CLICK_TIMEOUT_INVALID,        // 单击超时时间无效
  SF_BUTTON_ERROR_LONG_PRESS_THRESHOLD_INVALID, // 长按阈值无效
  SF_BUTTON_ERROR_CLICK_COUNT_OVERFLOW,         // 点击次数超过最大值
} SF_Button_Error;

class SF_Button
{
private:
  uint16_t gpio = 0;                                    // GPIO编号
  bool activeLevel = 0;                                 // 按键模式，1为上拉电阻，0为下拉电阻
  uint8_t toggle_state = 0;                             // 每按下一次翻转一次
  uint8_t prev_debounced_state = 0;                     // 用于记录按键触发状态，防止重复触发
  uint8_t edge_trigger_ready = true;                    // 记录边沿触发的状态,默认为1保证触发
  uint8_t click_event_pending = 0;                      // 记录点击事件
  uint8_t long_press_active = 0;                        // 记录按键长按事件
  int16_t click_count = 0;                              // 记录点击次数
  void (*event_callback)(SF_Button_Event event) = NULL; // 回调函数的指针
  void (*edge_detection_callback)() = NULL;             // 回调函数的指针
  uint8_t (*read_pin_callback)(uint16_t gpio) = NULL;   // 回调函数的指针
  /*/==--==|时间戳|==--==/*/
  uint32_t debounce_time = SF_BUTTON_DEBOUNCE_TIME;               // 按键去抖时间设置
  uint32_t click_timeout = SF_BUTTON_CLICK_TIMEOUT;               // 点按超时结算时间
  uint32_t long_press_threshold = SF_BUTTON_LONG_PRESS_THRESHOLD; // 长按触发阈值
  uint32_t debounce_timestamp = 0;                                // 记录按键触发的时刻，用于去抖软件定时器
  uint32_t press_start_timestamp = 0;                             // 记录按键按下的时刻，用于长短按软件定时器
  uint32_t edge_timestamp = 0;                                    // 记录按键边沿触发的时刻，用于边沿去抖软件定时器
public:
  SF_Button()
  {
    event_callback = NULL;
    edge_detection_callback = NULL;
    read_pin_callback = NULL;
  }
  // 构造函数，引脚编号、回调函数、引脚模式（1上拉/0下拉，默认上拉）
  SF_Button(uint16_t GPIO,
            uint8_t (*ReadPinCallback)(uint16_t gpio) = NULL,
            void (*EventCallback)(SF_Button_Event event) = NULL,
            void (*EdgeDetectionCallback)() = NULL,
            uint8_t Active_Level = true)
  {
    gpio = GPIO;
    read_pin_callback = ReadPinCallback;
    event_callback = EventCallback;
    edge_detection_callback = EdgeDetectionCallback;
    activeLevel = Active_Level;
    edge_trigger_ready = Active_Level; // 保证初始状态一致
  }

  /**
   * @brief 设置按键时间参数
   * @param DebounceTime 消抖时间 (必须大于0)
   * @param ClickTimeout 单击超时时间 (必须大于消抖时间)
   * @param LongPress 长按阈值 (必须大于单击超时时间)
   * @return 错误代码
   *         - SF_BUTTON_ERROR_NONE: 设置成功
   *         - SF_BUTTON_ERROR_DEBOUNCE_TIME_INVALID: 消抖时间无效
   *         - SF_BUTTON_ERROR_CLICK_TIMEOUT_INVALID: 单击超时时间无效
   *         - SF_BUTTON_ERROR_LONG_PRESS_THRESHOLD_INVALID: 长按阈值无效
   */
  SF_Button_Error setTimings(uint32_t DebounceTime, uint32_t ClickTimeout, uint32_t LongPress);

  /**
   * @brief 设置开关状态
   * @param state_value 状态值(0或1)
   * @return 错误代码 SF_BUTTON_ERROR_NONE 成功，SF_BUTTON_ERROR_INVALID_STATE 参数无效
   */
  SF_Button_Error setState(uint8_t state_value);

  uint8_t getState();          // 返回开关状态(0或1)，每次单击后翻转
  uint32_t currentPressTime(); // 返回按键的长按时间
  int16_t getClicks();         // 返回按键在长按开启前的累计连击次数

  /**
   * @brief 运行按键检测状态机
   * @return 错误代码
   *         - SF_BUTTON_ERROR_NONE: 运行成功
   *         - SF_BUTTON_ERROR_READ_CALLBACK_NULL: 读取引脚回调函数为空
   *         - SF_BUTTON_ERROR_INVALID_PIN_VALUE: 引脚读取值非法
   */
  SF_Button_Error run();
};

/*==--==
  疏风轻影
  2025.1.5
  2025.1.15 : 增加了输入次数溢出处理(最大127)
  2025.1.31 : 注释掉了时间戳溢出处理
  2025.3.14 : 增加了正确的时间溢出处理，(uint32_t)(millis() - debounce_timestamp) >= debounce_time,整数回绕
  2025.3.19 : 增加了立即调用的回调函数和对应的状态机
  2025.9.21 : 将get函数名称改为getState 增加了getClicks函数 用于识别连击后长按时获取连击次数 修复了getstate函数返回值不正确的bug 删除了now()方法
  2025.9.28 ：新增枚举，更改了回调函数的触发方式和大量变量名称，新增自定义扩展读取功能
  2025.10.9 ：新增错误处理和错误枚举机制

  B站主页链接：【疏风轻影的个人空间-哔哩哔哩】 https://b23.tv/c9Fy7Dj 按住Ctrl+单击打开
  QQ群：疏风的嵌入式交流群【378338535】 答案：疏风
*/
#endif
