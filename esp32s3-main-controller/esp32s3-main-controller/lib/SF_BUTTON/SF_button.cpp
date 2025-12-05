#include "Arduino.h"
#include "SF_button.h"


SF_Button_Error SF_Button::setTimings(uint32_t DebounceTime, uint32_t ClickTimeout, uint32_t LongPress) {
  // 检查消抖时间不能为0
  if (DebounceTime == 0) {
    return SF_BUTTON_ERROR_DEBOUNCE_TIME_INVALID;
  }

  // 检查单击超时时间必须大于消抖时间
  if (ClickTimeout <= DebounceTime) {
    return SF_BUTTON_ERROR_CLICK_TIMEOUT_INVALID;
  }

  // 检查长按阈值必须大于单击超时时间
  if (LongPress <= ClickTimeout) {
    return SF_BUTTON_ERROR_LONG_PRESS_THRESHOLD_INVALID;
  }

  debounce_time = DebounceTime;
  click_timeout = ClickTimeout;
  long_press_threshold = LongPress;
  return SF_BUTTON_ERROR_NONE;
}

SF_Button_Error SF_Button::setState(uint8_t state_value) {
  if (state_value == 0 || state_value == 1) {
    toggle_state = state_value;
    return SF_BUTTON_ERROR_NONE;
  } else {
    return SF_BUTTON_ERROR_INVALID_STATE;
  }
}
uint8_t SF_Button::getState() {
  return toggle_state;
}
uint32_t SF_Button::currentPressTime() {
  return (uint32_t)(SF_BUTTON_CURRENT_TIME - press_start_timestamp);
}
int16_t SF_Button::getClicks() {
  return click_count;  //如果更换click_count的变量类型可以实现更高次数的点击，预留最大值接口
}

SF_Button_Error SF_Button::run() {
  //==--==|获取状态和去抖|==--==//
  uint8_t pin_debounced_state = 0;  //记录引脚消抖后的状态
  if (read_pin_callback == NULL) { return SF_BUTTON_ERROR_READ_CALLBACK_NULL; }
  uint8_t pin_state = read_pin_callback(gpio);
  if (pin_state != 0 && pin_state != 1) { return SF_BUTTON_ERROR_INVALID_PIN_VALUE; }
  if (pin_state == !activeLevel) {
    //检测到边沿后立即触发
    if (edge_trigger_ready) {
      edge_trigger_ready = 0;
      if (edge_detection_callback != NULL) {
        edge_detection_callback();  //立即调用一次回调函数
      }
    }
    //软件定时器1，只有电平变化的时间超过去抖时间，才视为触发按下事件
    if ((uint32_t)(SF_BUTTON_CURRENT_TIME - debounce_timestamp) >= debounce_time) {
      pin_debounced_state = 1;
    }
  } else {
    debounce_timestamp = SF_BUTTON_CURRENT_TIME;
    pin_debounced_state = 0;
  }
  //软件定时器2，边沿触发冷却，时间为去抖时间
  if (!edge_trigger_ready) {
    if ((uint32_t)(SF_BUTTON_CURRENT_TIME - edge_timestamp) >= debounce_time) {
      if (read_pin_callback == NULL) { return SF_BUTTON_ERROR_READ_CALLBACK_NULL; }
      pin_state = read_pin_callback(gpio);
      if (pin_state != 0 && pin_state != 1) { return SF_BUTTON_ERROR_INVALID_PIN_VALUE; }
      if (pin_state == activeLevel) {  // 检测释放状态
        edge_trigger_ready = 1;
      }
    }
  } else {
    edge_timestamp = SF_BUTTON_CURRENT_TIME;
  }

  /*/==--==|按键检测|==--==/*/
  if (pin_debounced_state && !prev_debounced_state) {
    //=-=|按键被按下|=-=//
    press_start_timestamp = SF_BUTTON_CURRENT_TIME;  //记录点击事件时刻
    click_event_pending = 1;                         //记录点击事件
    if (click_count < SF_BUTTON_MAX_CLICKS) {
      click_count++;  //记录按下的次数
    }else{
      click_count=0;
      return SF_BUTTON_ERROR_CLICK_COUNT_OVERFLOW;
    }
  }
  prev_debounced_state = pin_debounced_state;  //更新按键状态，防止重复触发

  //软件定时器3，如果下一次点击事件触发的时间长于设定，则结算已经累计的点击次数
  if ((uint32_t)(SF_BUTTON_CURRENT_TIME - press_start_timestamp) >= click_timeout) {

    //如果此时按键已经放开，则视为点按结束
    if (click_event_pending == 1 && pin_debounced_state == 0) {

      //=-=|单击和连击时执行|=-=//
      if (long_press_active) {
        //如果触发了长按，则优先结算长按
        if (event_callback != NULL) {
          event_callback(BUTTON_LONG_PRESS_END);  //调用回调函数
        }
        long_press_active = 0;  //表示关闭长按
      } else {
        //点按和连击结束时执行
        if (click_count == 1) {
          toggle_state = !toggle_state;  //单击时翻转记录的状态
        }
        if (event_callback != NULL) {
          event_callback((SF_Button_Event)click_count);  //调用回调函数
        }
      }
      //恢复初始状态，准备下次触发
      click_event_pending = 0;  //重置事件
      click_count = 0;          //点击次数归零

      //如果超过了短按判断的时间，但是引脚仍然没有放开，则进行长按判断
    } else if (click_event_pending == 1 && pin_debounced_state == 1) {

      //定时器4，如果按下的时间超过了设定的长按时间
      if ((uint32_t)(SF_BUTTON_CURRENT_TIME - press_start_timestamp) >= long_press_threshold) {
        //=-=|长按时时执行|=-=//
        if (long_press_active == 0) {
          long_press_active = 1;  //记录长按事件
          if (event_callback != NULL) {
            event_callback(BUTTON_LONG_PRESS_START);  //调用回调函数，告知按键触发了长按
          }
          click_count = 0;  //清空点击次数
        }
      }
    }  //长按判断
  }    //判断
  return SF_BUTTON_ERROR_NONE;
}  //end run
