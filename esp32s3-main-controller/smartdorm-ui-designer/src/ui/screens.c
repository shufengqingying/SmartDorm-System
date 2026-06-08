#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;
lv_obj_t *tick_value_change_obj;

static void event_handler_cb_main_obj0(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 11, 0, e);
    }
}

static void event_handler_cb_main_obj1(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 12, 0, e);
    }
}

static void event_handler_cb_main_obj2(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 13, 0, e);
    }
}

static void event_handler_cb_main_obj3(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 14, 0, e);
    }
}

static void event_handler_cb_main_ui_icon_app_setting(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 15, 0, e);
    }
}

static void event_handler_cb_main_ui_icon_debug_toolbox(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 16, 0, e);
    }
}

static void event_handler_cb_main_ui_icon_input_device_tools_1(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 25, 0, e);
    }
}

static void event_handler_cb_main_ui_icon_input_device_tools(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 26, 0, e);
    }
}

static void event_handler_cb_communication_tools_ui_back_2(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_communication_tools_ui_icon_debug_toolbox_1(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 3, 0, e);
    }
}

static void event_handler_cb_communication_tools_ui_icon_debug_toolbox_2(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 4, 0, e);
    }
}

static void event_handler_cb_communication_tools_uart_ui_back_26(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_communication_tools_uart_ui_monitor_button_5(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 3, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 3, 1, e);
    }
}

static void event_handler_cb_communication_tools_uart_ui_monitor_textarea_3(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 6, 0, e);
    }
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 6, 1, e);
    }
}

static void event_handler_cb_communication_tools_uart_ui_monitor_button_6(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 7, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 7, 1, e);
    }
}

static void event_handler_cb_communication_tools_uart_ui_monitor_textarea_4(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 9, 0, e);
    }
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 9, 1, e);
    }
}

static void event_handler_cb_communication_tools_uart_ui_monitor_button_7(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 10, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 10, 1, e);
    }
}

static void event_handler_cb_communication_tools_uart_ui_monitor_button_8(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 12, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 12, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_back_25(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_back_27(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 0, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_monitor_button_9(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 5, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 5, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_monitor_button_3(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 7, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 7, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_monitor_textarea_1(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 10, 0, e);
    }
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 10, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_monitor_button_4(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 11, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 11, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_monitor_textarea_2(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 13, 0, e);
    }
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 13, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_monitor_button_1(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 14, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 14, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_monitor_button_2(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 16, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 16, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_monitor_checkbox_4(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 18, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 18, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_monitor_checkbox_5(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 19, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 19, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_monitor_checkbox_6(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 20, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 20, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_monitor_checkbox_7(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 21, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 21, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_ui_monitor_checkbox_8(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 22, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 22, 1, e);
    }
}

static void event_handler_cb_communication_tools_espnow_setting_ui_back_28(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_album_ui_back(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 7, 0, e);
    }
}

static void event_handler_cb_system_monitor_ui_back_1(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_setting_ui_back_3(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_setting_obj4(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 0, e);
    }
}

static void event_handler_cb_setting_obj5(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 3, 0, e);
    }
}

static void event_handler_cb_setting_obj6(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 4, 0, e);
    }
}

static void event_handler_cb_setting_wifi_manager_ui_back_4(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_setting_wifi_manager_ui_btn_wifi_manager_1(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 4, 0, e);
    }
}

static void event_handler_cb_setting_wifi_manager_ui_btn_wifi_manager_2(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 6, 0, e);
    }
}

static void event_handler_cb_setting_wifi_manager_connect_ui_back_29(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 0, e);
    }
}

static void event_handler_cb_setting_wifi_manager_ap_ui_back_30(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_setting_system_resources_ui_back_7(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 0, e);
    }
}

static void event_handler_cb_setting_settings_onenet_ui_back_13(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_control_panel_obj7(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_control_panel_obj8(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 0, e);
    }
}

static void event_handler_cb_control_panel_tank_ui_back_31(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_control_panel_car_ui_back_5(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_control_panel_car_ui_wk_back_data(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 9, 0, e);
    }
}

static void event_handler_cb_control_panel_setting_ui_test_tarea_2(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 1, e);
    }
    if (event == LV_EVENT_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 2, e);
    }
}

static void event_handler_cb_control_panel_setting_ui_test_tarea_3(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 4, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 4, 1, e);
    }
    if (event == LV_EVENT_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 4, 2, e);
    }
}

static void event_handler_cb_control_panel_setting_ui_test_tarea_1(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 5, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 5, 1, e);
    }
    if (event == LV_EVENT_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 5, 2, e);
    }
}

static void event_handler_cb_control_panel_setting_ui_test_tarea_4(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 6, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 6, 1, e);
    }
    if (event == LV_EVENT_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 6, 2, e);
    }
}

static void event_handler_cb_control_panel_setting_ui_back_6(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 7, 0, e);
    }
}

static void event_handler_cb_device_control_ui_back_8(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_device_control_ui_icon_script_mouse_keyboard(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 0, e);
    }
}

static void event_handler_cb_device_control_ui_icon_script_controller(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 4, 0, e);
    }
}

static void event_handler_cb_device_control_ui_icon_script_mouse_keyboard_1(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 6, 0, e);
    }
}

static void event_handler_cb_device_control_auto_clicker_ui_back_9(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_device_control_auto_clicker_ui_text_area_mouse_keyboard_time(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 12, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 12, 1, e);
    }
}

static void event_handler_cb_device_control_auto_clicker_ui_text_area_mouse_keyboard_key(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 13, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 13, 1, e);
    }
}

static void event_handler_cb_device_control_auto_clicker_obj9(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 15, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 15, 1, e);
    }
}

static void event_handler_cb_device_control_script_controller_ui_back_10(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_device_control_spin_ui_back_11(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_animation_ui_back_12(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_animation_obj10(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 0, e);
    }
}

static void event_handler_cb_animation_obj11(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 3, 0, e);
    }
}

static void event_handler_cb_animation_test_1_ui_back_14(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_animation_test_1_ui_back_15(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 0, e);
    }
}

static void event_handler_cb_animation_test_set_1_ui_back_16(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_animation_test_2_ui_back_17(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_animation_test_2_ui_back_18(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 0, e);
    }
}

static void event_handler_cb_animation_test_set_2_ui_back_19(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_dorm_monitor_ui_back_20(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_dorm_monitor_obj12(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 5, 0, e);
    }
}

static void event_handler_cb_dorm_monitor_ui_back_22(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 29, 0, e);
    }
}

static void event_handler_cb_dorm_monitor_devices_ui_back_21(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 0, e);
    }
}

static void event_handler_cb_dorm_monitor_devices_ui_btn_dorm_overview_4(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 5, 0, e);
    }
}

static void event_handler_cb_dorm_monitor_devices_ui_panel_dorm_overview_1(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_LONG_PRESSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 8, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 8, 1, e);
    }
}

static void event_handler_cb_dorm_monitor_devices_add_ui_back_24(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_dorm_monitor_more_ui_back_23(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

void create_screen_main() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_main_bigimg
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_main_bigimg = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_bg_nahida);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj13 = obj;
            lv_obj_set_pos(obj, 5, 24);
            lv_obj_set_size(obj, 145, 56);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 78, 10);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_tian_qi_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "晴 32°");
                }
                {
                    // ui_label_main_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_label_main_1 = obj;
                    lv_obj_set_pos(obj, 15, 3);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_26, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "8:23");
                }
                {
                    // ui_label_main_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_label_main_2 = obj;
                    lv_obj_set_pos(obj, 27, 34);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_tian_qi_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "12月16日 周二");
                }
            }
        }
        {
            // ui_text_topbar
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_text_topbar = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 320, 20);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_img_create(parent_obj);
            lv_obj_set_pos(obj, 282, 1);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_status_battery);
        }
        {
            // ui_lable_dian_liang
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_dian_liang = obj;
            lv_obj_set_pos(obj, 285, 2);
            lv_obj_set_size(obj, 29, 15);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "100");
        }
        {
            // ui_img_wifi
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_img_wifi = obj;
            lv_obj_set_pos(obj, 243, 3);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_status_wifi);
        }
        {
            // ui_container_home_screen
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.ui_container_home_screen = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 320, 240);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.obj0 = obj;
                    lv_obj_set_pos(obj, 5, 170);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_icon_app_animastion);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_obj0, LV_EVENT_ALL, flowState);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xffffa5fc), LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.obj1 = obj;
                    lv_obj_set_pos(obj, 185, 171);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_icon_app_monitor);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_obj1, LV_EVENT_ALL, flowState);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xff18a3fa), LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.obj2 = obj;
                    lv_obj_set_pos(obj, 65, 171);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_icon_app_album);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_obj2, LV_EVENT_ALL, flowState);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xff30fffb), LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.obj3 = obj;
                    lv_obj_set_pos(obj, 125, 171);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_icon_app_control);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_obj3, LV_EVENT_ALL, flowState);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xff275fff), LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    // ui_icon_app_setting
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.ui_icon_app_setting = obj;
                    lv_obj_set_pos(obj, 5, 101);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_icon_app_setting);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_ui_icon_app_setting, LV_EVENT_ALL, flowState);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xfff03cd9), LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    // ui_icon_debug_toolbox
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.ui_icon_debug_toolbox = obj;
                    lv_obj_set_pos(obj, 65, 101);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_icon_app_debug_toolbox);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_ui_icon_debug_toolbox, LV_EVENT_ALL, flowState);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xffffea4e), LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 16, 151);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_si_yuan_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "设置");
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 2, 220);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_si_yuan_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "动画测试");
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 129, 221);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_si_yuan_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "控制器");
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 62, 151);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_si_yuan_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "调试工具");
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 175, 220);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_si_yuan_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "系统监视器");
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 76, 220);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_si_yuan_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "相册");
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 122, 151);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_si_yuan_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "键鼠工具");
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 182, 151);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_si_yuan_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "智宿管家");
                }
                {
                    // ui_icon_input_device_tools_1
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.ui_icon_input_device_tools_1 = obj;
                    lv_obj_set_pos(obj, 185, 101);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_icon_app_dorm);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_ui_icon_input_device_tools_1, LV_EVENT_ALL, flowState);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xffffea4e), LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    // ui_icon_input_device_tools
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.ui_icon_input_device_tools = obj;
                    lv_obj_set_pos(obj, 125, 101);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_icon_app_input_device_tools);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_ui_icon_input_device_tools, LV_EVENT_ALL, flowState);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xffffea4e), LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                }
            }
        }
    }
    
    tick_screen_main();
}

void tick_screen_main() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
}

void create_screen_main_tileview_1_0() {
    void *flowState = getFlowState(0, 1);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.main_tileview_1_0 = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_container_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.ui_container_1 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 320, 240);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    lv_obj_set_pos(obj, 110, 95);
                    lv_obj_set_size(obj, 100, 50);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "Button");
                        }
                    }
                }
            }
        }
    }
    
    tick_screen_main_tileview_1_0();
}

void tick_screen_main_tileview_1_0() {
    void *flowState = getFlowState(0, 1);
    (void)flowState;
}

void create_screen_communication_tools() {
    void *flowState = getFlowState(0, 2);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.communication_tools = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_2
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_2 = obj;
            lv_obj_set_pos(obj, 10, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_ui_back_2, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 143, 85);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_icon_si_yuan_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "串口调试助手");
        }
        {
            // ui_icon_debug_toolbox_1
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_icon_debug_toolbox_1 = obj;
            lv_obj_set_pos(obj, 160, 35);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_icon_app_debug_toolbox);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_ui_icon_debug_toolbox_1, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffffea4e), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_icon_debug_toolbox_2
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_icon_debug_toolbox_2 = obj;
            lv_obj_set_pos(obj, 51, 77);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_icon_jmc);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_ui_icon_debug_toolbox_2, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffffea4e), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 23, 135);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_icon_si_yuan_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "ESPNOW调试助手");
        }
    }
    
    tick_screen_communication_tools();
}

void tick_screen_communication_tools() {
    void *flowState = getFlowState(0, 2);
    (void)flowState;
}

void create_screen_communication_tools_uart() {
    void *flowState = getFlowState(0, 3);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.communication_tools_uart = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_26
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_26 = obj;
            lv_obj_set_pos(obj, 10, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_uart_ui_back_26, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_monitor_label_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_monitor_label_3 = obj;
            lv_obj_set_pos(obj, 70, 80);
            lv_obj_set_size(obj, 249, 159);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff030303), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff9dfbfc), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // ui_monitor_button_5
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_monitor_button_5 = obj;
            lv_obj_set_pos(obj, 36, 192);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_uart_ui_monitor_button_5, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xfffb5641), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff5ff0f9), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_monitor_btn_label_5
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_monitor_btn_label_5 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "清除");
                }
            }
        }
        {
            // ui_monitor_label_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_monitor_label_4 = obj;
            lv_obj_set_pos(obj, 23, 222);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "0/max");
        }
        {
            // ui_monitor_textarea_3
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.ui_monitor_textarea_3 = obj;
            lv_obj_set_pos(obj, 70, 2);
            lv_obj_set_size(obj, 216, 37);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_placeholder_text(obj, "请输入内容");
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_uart_ui_monitor_textarea_3, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 21, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff90f5a1), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_monitor_button_6
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_monitor_button_6 = obj;
            lv_obj_set_pos(obj, 288, 8);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_uart_ui_monitor_button_6, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff77fffb), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff70f368), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_monitor_btn_label_6
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_monitor_btn_label_6 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "发送");
                }
            }
        }
        {
            // ui_monitor_textarea_4
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.ui_monitor_textarea_4 = obj;
            lv_obj_set_pos(obj, 70, 41);
            lv_obj_set_size(obj, 216, 37);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_placeholder_text(obj, "请输入内容");
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_uart_ui_monitor_textarea_4, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 21, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff90f5a1), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_monitor_button_7
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_monitor_button_7 = obj;
            lv_obj_set_pos(obj, 288, 45);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_uart_ui_monitor_button_7, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff77fffb), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff70f368), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_monitor_btn_label_7
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_monitor_btn_label_7 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "发送");
                }
            }
        }
        {
            // ui_monitor_button_8
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_monitor_button_8 = obj;
            lv_obj_set_pos(obj, 36, 48);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_uart_ui_monitor_button_8, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xfffb5641), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff53f8fb), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_monitor_btn_label_8
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_monitor_btn_label_8 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "清除");
                }
            }
        }
        {
            // ui_monitor_keboard_2
            lv_obj_t *obj = lv_keyboard_create(parent_obj);
            objects.ui_monitor_keboard_2 = obj;
            lv_obj_set_pos(obj, 2, 87);
            lv_obj_set_size(obj, 316, 151);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_monitor_checkbox_1
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_monitor_checkbox_1 = obj;
            lv_obj_set_pos(obj, 3, 86);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, " ");
        }
        {
            // ui_monitor_checkbox_2
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_monitor_checkbox_2 = obj;
            lv_obj_set_pos(obj, 38, 124);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, " ");
        }
        {
            // ui_monitor_checkbox_3
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_monitor_checkbox_3 = obj;
            lv_obj_set_pos(obj, 4, 124);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, " ");
        }
    }
    lv_keyboard_set_textarea(objects.ui_monitor_keboard_2, objects.ui_monitor_textarea_1);
    
    tick_screen_communication_tools_uart();
}

void tick_screen_communication_tools_uart() {
    void *flowState = getFlowState(0, 3);
    (void)flowState;
}

void create_screen_communication_tools_espnow() {
    void *flowState = getFlowState(0, 4);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.communication_tools_espnow = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_25
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_25 = obj;
            lv_obj_set_pos(obj, 10, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_back_25, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_back_27
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_27 = obj;
            lv_obj_set_pos(obj, 39, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_more);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_back_27, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_monitor_label_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_monitor_label_1 = obj;
            lv_obj_set_pos(obj, 70, 80);
            lv_obj_set_size(obj, 249, 159);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff030303), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff9dfbfc), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // ui_monitor_img_1
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_monitor_img_1 = obj;
            lv_obj_set_pos(obj, 3, 48);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_status_off_30x30);
        }
        {
            // ui_monitor_button_9
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_monitor_button_9 = obj;
            lv_obj_set_pos(obj, 3, 48);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_monitor_button_9, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff5fe0ff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff85fd71), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xffb8ff7d), LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_monitor_btn_label_9
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_monitor_btn_label_9 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "开关");
                }
            }
        }
        {
            // ui_monitor_button_3
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_monitor_button_3 = obj;
            lv_obj_set_pos(obj, 36, 192);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_monitor_button_3, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xfffb5641), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff5ff0f9), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_monitor_btn_label_3
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_monitor_btn_label_3 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "清除");
                }
            }
        }
        {
            // ui_monitor_label_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_monitor_label_2 = obj;
            lv_obj_set_pos(obj, 23, 222);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "0/max");
        }
        {
            // ui_monitor_textarea_1
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.ui_monitor_textarea_1 = obj;
            lv_obj_set_pos(obj, 70, 2);
            lv_obj_set_size(obj, 216, 37);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_placeholder_text(obj, "请输入内容");
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_monitor_textarea_1, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 21, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff90f5a1), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_monitor_button_4
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_monitor_button_4 = obj;
            lv_obj_set_pos(obj, 288, 8);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_monitor_button_4, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff77fffb), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff70f368), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_monitor_btn_label_4
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_monitor_btn_label_4 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "发送");
                }
            }
        }
        {
            // ui_monitor_textarea_2
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.ui_monitor_textarea_2 = obj;
            lv_obj_set_pos(obj, 70, 41);
            lv_obj_set_size(obj, 216, 37);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_placeholder_text(obj, "请输入内容");
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_monitor_textarea_2, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 21, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff90f5a1), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_monitor_button_1
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_monitor_button_1 = obj;
            lv_obj_set_pos(obj, 288, 45);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_monitor_button_1, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff77fffb), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff70f368), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_monitor_btn_label_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_monitor_btn_label_1 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "发送");
                }
            }
        }
        {
            // ui_monitor_button_2
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_monitor_button_2 = obj;
            lv_obj_set_pos(obj, 36, 48);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_monitor_button_2, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xfffb5641), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff53f8fb), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_monitor_btn_label_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_monitor_btn_label_2 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "清除");
                }
            }
        }
        {
            // ui_monitor_checkbox_4
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_monitor_checkbox_4 = obj;
            lv_obj_set_pos(obj, 9, 90);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, " ");
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_monitor_checkbox_4, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff9ad1fd), LV_PART_INDICATOR | LV_STATE_DEFAULT);
        }
        {
            // ui_monitor_checkbox_5
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_monitor_checkbox_5 = obj;
            lv_obj_set_pos(obj, 41, 90);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, " ");
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_monitor_checkbox_5, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff9ad1fd), LV_PART_INDICATOR | LV_STATE_DEFAULT);
        }
        {
            // ui_monitor_checkbox_6
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_monitor_checkbox_6 = obj;
            lv_obj_set_pos(obj, 9, 121);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, " ");
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_monitor_checkbox_6, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff9ad1fd), LV_PART_INDICATOR | LV_STATE_DEFAULT);
        }
        {
            // ui_monitor_checkbox_7
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_monitor_checkbox_7 = obj;
            lv_obj_set_pos(obj, 41, 120);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, " ");
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_monitor_checkbox_7, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff9ad1fd), LV_PART_INDICATOR | LV_STATE_DEFAULT);
        }
        {
            // ui_monitor_checkbox_8
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_monitor_checkbox_8 = obj;
            lv_obj_set_pos(obj, 9, 152);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, " ");
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_ui_monitor_checkbox_8, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff9ad1fd), LV_PART_INDICATOR | LV_STATE_DEFAULT);
        }
        {
            // ui_monitor_ck_label_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_monitor_ck_label_4 = obj;
            lv_obj_set_pos(obj, 29, 91);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xffffacd5), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "接收串口信息");
        }
        {
            // ui_monitor_ck_label_5
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_monitor_ck_label_5 = obj;
            lv_obj_set_pos(obj, 63, 91);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xffffacd5), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "发送到串口");
        }
        {
            // ui_monitor_ck_label_6
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_monitor_ck_label_6 = obj;
            lv_obj_set_pos(obj, 30, 122);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xffffacd5), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "发送时添加换行");
        }
        {
            // ui_monitor_ck_label_7
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_monitor_ck_label_7 = obj;
            lv_obj_set_pos(obj, 62, 121);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xffffacd5), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "接收自动换行");
        }
        {
            // ui_monitor_ck_label_8
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_monitor_ck_label_8 = obj;
            lv_obj_set_pos(obj, 30, 153);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xffffacd5), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "显示MAC码");
        }
        {
            // ui_monitor_keboard_1
            lv_obj_t *obj = lv_keyboard_create(parent_obj);
            objects.ui_monitor_keboard_1 = obj;
            lv_obj_set_pos(obj, 2, 87);
            lv_obj_set_size(obj, 316, 151);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
    lv_keyboard_set_textarea(objects.ui_monitor_keboard_1, objects.ui_monitor_textarea_1);
    
    tick_screen_communication_tools_espnow();
}

void tick_screen_communication_tools_espnow() {
    void *flowState = getFlowState(0, 4);
    (void)flowState;
}

void create_screen_communication_tools_espnow_setting() {
    void *flowState = getFlowState(0, 5);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.communication_tools_espnow_setting = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_28
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_28 = obj;
            lv_obj_set_pos(obj, 10, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_communication_tools_espnow_setting_ui_back_28, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_monitor_label_5
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_monitor_label_5 = obj;
            lv_obj_set_pos(obj, 3, 39);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "最新通讯设备:暂无");
        }
    }
    
    tick_screen_communication_tools_espnow_setting();
}

void tick_screen_communication_tools_espnow_setting() {
    void *flowState = getFlowState(0, 5);
    (void)flowState;
}

void create_screen_album() {
    void *flowState = getFlowState(0, 6);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.album = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_arction_con
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.ui_arction_con = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 320, 240);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_img_src(obj, &img_img_yun_yun, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.obj14 = obj;
                    lv_obj_set_pos(obj, 97, -50);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_img_xing_xing_1);
                    lv_obj_set_style_transform_pivot_x(obj, 25, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_transform_pivot_y(obj, 25, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.obj15 = obj;
                    lv_obj_set_pos(obj, -53, -50);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_img_start_2);
                    lv_obj_set_style_transform_pivot_x(obj, 25, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_transform_pivot_y(obj, 25, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.obj16 = obj;
                    lv_obj_set_pos(obj, -50, -14);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_img_xing_xing_1);
                    lv_obj_set_style_transform_pivot_x(obj, 25, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_transform_pivot_y(obj, 25, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.obj17 = obj;
                    lv_obj_set_pos(obj, 22, -50);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_img_start_2);
                    lv_obj_set_style_transform_pivot_x(obj, 25, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_transform_pivot_y(obj, 25, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.obj18 = obj;
                    lv_obj_set_pos(obj, -75, 46);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_img_xing_xing_1);
                    lv_obj_set_style_transform_pivot_x(obj, 25, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_transform_pivot_y(obj, 25, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
            }
        }
        {
            // ui_back
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back = obj;
            lv_obj_set_pos(obj, 9, 208);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_album_ui_back, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
    }
    
    tick_screen_album();
}

void tick_screen_album() {
    void *flowState = getFlowState(0, 6);
    (void)flowState;
    {
        float timeline_position = getTimelinePosition(flowState);
        
        static struct {
            float last_timeline_position;
            int32_t obj_obj14_x_init_value;
            int32_t obj_obj14_y_init_value;
            int32_t obj_obj14_opacity_init_value;
            int32_t obj_obj14_scale_init_value;
            int32_t obj_obj14_rotate_init_value;
            int32_t obj_obj15_x_init_value;
            int32_t obj_obj15_y_init_value;
            int32_t obj_obj15_opacity_init_value;
            int32_t obj_obj15_scale_init_value;
            int32_t obj_obj15_rotate_init_value;
            int32_t obj_obj16_x_init_value;
            int32_t obj_obj16_y_init_value;
            int32_t obj_obj16_opacity_init_value;
            int32_t obj_obj16_scale_init_value;
            int32_t obj_obj16_rotate_init_value;
            int32_t obj_obj17_x_init_value;
            int32_t obj_obj17_y_init_value;
            int32_t obj_obj17_opacity_init_value;
            int32_t obj_obj17_scale_init_value;
            int32_t obj_obj17_rotate_init_value;
            int32_t obj_obj18_x_init_value;
            int32_t obj_obj18_y_init_value;
            int32_t obj_obj18_scale_init_value;
            int32_t obj_obj18_rotate_init_value;
        } anim_state = { -1 };
        
        if (anim_state.last_timeline_position == -1) {
            anim_state.last_timeline_position = 0;
            anim_state.obj_obj14_x_init_value = lv_obj_get_style_prop(objects.obj14, LV_PART_MAIN, LV_STYLE_X).num;
            anim_state.obj_obj14_y_init_value = lv_obj_get_style_prop(objects.obj14, LV_PART_MAIN, LV_STYLE_Y).num;
            anim_state.obj_obj14_opacity_init_value = lv_obj_get_style_prop(objects.obj14, LV_PART_MAIN, LV_STYLE_OPA).num / 255.0f;
            anim_state.obj_obj14_scale_init_value = lv_obj_get_style_prop(objects.obj14, LV_PART_MAIN, LV_STYLE_TRANSFORM_ZOOM).num;
            anim_state.obj_obj14_rotate_init_value = lv_obj_get_style_prop(objects.obj14, LV_PART_MAIN, LV_STYLE_TRANSFORM_ANGLE).num;
            anim_state.obj_obj15_x_init_value = lv_obj_get_style_prop(objects.obj15, LV_PART_MAIN, LV_STYLE_X).num;
            anim_state.obj_obj15_y_init_value = lv_obj_get_style_prop(objects.obj15, LV_PART_MAIN, LV_STYLE_Y).num;
            anim_state.obj_obj15_opacity_init_value = lv_obj_get_style_prop(objects.obj15, LV_PART_MAIN, LV_STYLE_OPA).num / 255.0f;
            anim_state.obj_obj15_scale_init_value = lv_obj_get_style_prop(objects.obj15, LV_PART_MAIN, LV_STYLE_TRANSFORM_ZOOM).num;
            anim_state.obj_obj15_rotate_init_value = lv_obj_get_style_prop(objects.obj15, LV_PART_MAIN, LV_STYLE_TRANSFORM_ANGLE).num;
            anim_state.obj_obj16_x_init_value = lv_obj_get_style_prop(objects.obj16, LV_PART_MAIN, LV_STYLE_X).num;
            anim_state.obj_obj16_y_init_value = lv_obj_get_style_prop(objects.obj16, LV_PART_MAIN, LV_STYLE_Y).num;
            anim_state.obj_obj16_opacity_init_value = lv_obj_get_style_prop(objects.obj16, LV_PART_MAIN, LV_STYLE_OPA).num / 255.0f;
            anim_state.obj_obj16_scale_init_value = lv_obj_get_style_prop(objects.obj16, LV_PART_MAIN, LV_STYLE_TRANSFORM_ZOOM).num;
            anim_state.obj_obj16_rotate_init_value = lv_obj_get_style_prop(objects.obj16, LV_PART_MAIN, LV_STYLE_TRANSFORM_ANGLE).num;
            anim_state.obj_obj17_x_init_value = lv_obj_get_style_prop(objects.obj17, LV_PART_MAIN, LV_STYLE_X).num;
            anim_state.obj_obj17_y_init_value = lv_obj_get_style_prop(objects.obj17, LV_PART_MAIN, LV_STYLE_Y).num;
            anim_state.obj_obj17_opacity_init_value = lv_obj_get_style_prop(objects.obj17, LV_PART_MAIN, LV_STYLE_OPA).num / 255.0f;
            anim_state.obj_obj17_scale_init_value = lv_obj_get_style_prop(objects.obj17, LV_PART_MAIN, LV_STYLE_TRANSFORM_ZOOM).num;
            anim_state.obj_obj17_rotate_init_value = lv_obj_get_style_prop(objects.obj17, LV_PART_MAIN, LV_STYLE_TRANSFORM_ANGLE).num;
            anim_state.obj_obj18_x_init_value = lv_obj_get_style_prop(objects.obj18, LV_PART_MAIN, LV_STYLE_X).num;
            anim_state.obj_obj18_y_init_value = lv_obj_get_style_prop(objects.obj18, LV_PART_MAIN, LV_STYLE_Y).num;
            anim_state.obj_obj18_scale_init_value = lv_obj_get_style_prop(objects.obj18, LV_PART_MAIN, LV_STYLE_TRANSFORM_ZOOM).num;
            anim_state.obj_obj18_rotate_init_value = lv_obj_get_style_prop(objects.obj18, LV_PART_MAIN, LV_STYLE_TRANSFORM_ANGLE).num;
        }
        
        if (timeline_position != anim_state.last_timeline_position) {
            anim_state.last_timeline_position = timeline_position;
            
            {
                lv_obj_t *obj = objects.obj14;
                
                float x_value = anim_state.obj_obj14_x_init_value;
                float y_value = anim_state.obj_obj14_y_init_value;
                float opacity_value = anim_state.obj_obj14_opacity_init_value;
                float scale_value = anim_state.obj_obj14_scale_init_value;
                float rotate_value = anim_state.obj_obj14_rotate_init_value;
                
                while (1) {
                    // keyframe #1
                    if (timeline_position < 0) {
                        break;
                    }
                    x_value = 98;
                    y_value = -52;
                    opacity_value = 1;
                    scale_value = 200;
                    rotate_value = 0;
                    
                    // keyframe #2
                    if (timeline_position >= 0 && timeline_position < 3) {
                        float t = (timeline_position - 0) / 3;
                        // x
                        {
                            float t2 = eez_linear(t);
                            x_value = (1 - t2) * x_value + t2 * 280;
                        }
                        // y
                        {
                            float t2 = eez_linear(t);
                            y_value = (1 - t2) * y_value + t2 * 143;
                        }
                        // opacity
                        opacity_value += eez_linear(t) * (0 - opacity_value);
                        // scale
                        scale_value += eez_linear(t) * (140 - scale_value);
                        // rotate
                        rotate_value += eez_linear(t) * (3600 - rotate_value);
                        break;
                    }
                    x_value = 280;
                    y_value = 143;
                    opacity_value = 0;
                    scale_value = 140;
                    rotate_value = 3600;
                    
                    break;
                }
                
                lv_style_value_t value;
                
                value.num = (int32_t)roundf(x_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_X, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(y_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_Y, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(opacity_value * 255.0f);
                lv_obj_set_local_style_prop(obj, LV_STYLE_OPA, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(scale_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_TRANSFORM_ZOOM, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(rotate_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_TRANSFORM_ANGLE, value, LV_PART_MAIN);
            }
            {
                lv_obj_t *obj = objects.obj15;
                
                float x_value = anim_state.obj_obj15_x_init_value;
                float y_value = anim_state.obj_obj15_y_init_value;
                float opacity_value = anim_state.obj_obj15_opacity_init_value;
                float scale_value = anim_state.obj_obj15_scale_init_value;
                float rotate_value = anim_state.obj_obj15_rotate_init_value;
                
                while (1) {
                    // keyframe #1
                    if (timeline_position < 0) {
                        break;
                    }
                    x_value = -16;
                    y_value = -35;
                    opacity_value = 1;
                    scale_value = 100;
                    rotate_value = 0;
                    
                    // keyframe #2
                    if (timeline_position >= 0 && timeline_position < 1.1) {
                        float t = (timeline_position - 0) / 1.1;
                        // x
                        {
                            float t2 = eez_linear(t);
                            x_value = (1 - t2) * x_value + t2 * 305;
                        }
                        // y
                        {
                            float t2 = eez_linear(t);
                            y_value = (1 - t2) * y_value + t2 * 183;
                        }
                        // opacity
                        opacity_value += eez_linear(t) * (1 - opacity_value);
                        // scale
                        scale_value += eez_linear(t) * (80 - scale_value);
                        // rotate
                        rotate_value += eez_linear(t) * (3600 - rotate_value);
                        break;
                    }
                    x_value = 305;
                    y_value = 183;
                    opacity_value = 1;
                    scale_value = 80;
                    rotate_value = 3600;
                    
                    break;
                }
                
                lv_style_value_t value;
                
                value.num = (int32_t)roundf(x_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_X, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(y_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_Y, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(opacity_value * 255.0f);
                lv_obj_set_local_style_prop(obj, LV_STYLE_OPA, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(scale_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_TRANSFORM_ZOOM, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(rotate_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_TRANSFORM_ANGLE, value, LV_PART_MAIN);
            }
            {
                lv_obj_t *obj = objects.obj16;
                
                float x_value = anim_state.obj_obj16_x_init_value;
                float y_value = anim_state.obj_obj16_y_init_value;
                float opacity_value = anim_state.obj_obj16_opacity_init_value;
                float scale_value = anim_state.obj_obj16_scale_init_value;
                float rotate_value = anim_state.obj_obj16_rotate_init_value;
                
                while (1) {
                    // keyframe #1
                    if (timeline_position < 0) {
                        break;
                    }
                    x_value = -50;
                    y_value = 0;
                    opacity_value = 1;
                    scale_value = 150;
                    rotate_value = 0;
                    
                    // keyframe #2
                    if (timeline_position >= 0 && timeline_position < 2.1) {
                        float t = (timeline_position - 0) / 2.1;
                        // x
                        {
                            float t2 = eez_linear(t);
                            x_value = (1 - t2) * x_value + t2 * 179;
                        }
                        // y
                        {
                            float t2 = eez_linear(t);
                            y_value = (1 - t2) * y_value + t2 * 128;
                        }
                        // scale
                        scale_value += eez_linear(t) * (120 - scale_value);
                        // rotate
                        rotate_value += eez_linear(t) * (320 - rotate_value);
                        break;
                    }
                    x_value = 179;
                    y_value = 128;
                    scale_value = 120;
                    rotate_value = 320;
                    
                    // keyframe #3
                    if (timeline_position >= 2.1 && timeline_position < 3) {
                        float t = (timeline_position - 2.1) / 0.8999999999999999;
                        // x
                        {
                            float t2 = eez_linear(t);
                            x_value = (1 - t2) * x_value + t2 * 281;
                        }
                        // y
                        {
                            float t2 = eez_linear(t);
                            y_value = (1 - t2) * y_value + t2 * 198;
                        }
                        // opacity
                        opacity_value += eez_linear(t) * (0 - opacity_value);
                        // scale
                        scale_value += eez_linear(t) * (100 - scale_value);
                        // rotate
                        rotate_value += eez_linear(t) * (720 - rotate_value);
                        break;
                    }
                    x_value = 281;
                    y_value = 198;
                    opacity_value = 0;
                    scale_value = 100;
                    rotate_value = 720;
                    
                    break;
                }
                
                lv_style_value_t value;
                
                value.num = (int32_t)roundf(x_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_X, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(y_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_Y, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(opacity_value * 255.0f);
                lv_obj_set_local_style_prop(obj, LV_STYLE_OPA, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(scale_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_TRANSFORM_ZOOM, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(rotate_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_TRANSFORM_ANGLE, value, LV_PART_MAIN);
            }
            {
                lv_obj_t *obj = objects.obj17;
                
                float x_value = anim_state.obj_obj17_x_init_value;
                float y_value = anim_state.obj_obj17_y_init_value;
                float opacity_value = anim_state.obj_obj17_opacity_init_value;
                float scale_value = anim_state.obj_obj17_scale_init_value;
                float rotate_value = anim_state.obj_obj17_rotate_init_value;
                
                while (1) {
                    // keyframe #1
                    if (timeline_position < 0) {
                        break;
                    }
                    x_value = 22;
                    y_value = -38;
                    opacity_value = 1;
                    scale_value = 230;
                    rotate_value = 0;
                    
                    // keyframe #2
                    if (timeline_position >= 0 && timeline_position < 1.3) {
                        float t = (timeline_position - 0) / 1.3;
                        // x
                        {
                            float t2 = eez_linear(t);
                            x_value = (1 - t2) * x_value + t2 * 115;
                        }
                        // y
                        {
                            float t2 = eez_linear(t);
                            y_value = (1 - t2) * y_value + t2 * 25;
                        }
                        // scale
                        scale_value += eez_linear(t) * (200 - scale_value);
                        // rotate
                        rotate_value += eez_linear(t) * (360 - rotate_value);
                        break;
                    }
                    x_value = 115;
                    y_value = 25;
                    scale_value = 200;
                    rotate_value = 360;
                    
                    // keyframe #3
                    if (timeline_position >= 1.3 && timeline_position < 3) {
                        float t = (timeline_position - 1.3) / 1.7;
                        // x
                        {
                            float t2 = eez_linear(t);
                            x_value = (1 - t2) * x_value + t2 * 273;
                        }
                        // y
                        {
                            float t2 = eez_linear(t);
                            y_value = (1 - t2) * y_value + t2 * 147;
                        }
                        // opacity
                        opacity_value += eez_linear(t) * (0 - opacity_value);
                        // scale
                        scale_value += eez_linear(t) * (200 - scale_value);
                        // rotate
                        rotate_value += eez_linear(t) * (1300 - rotate_value);
                        break;
                    }
                    x_value = 273;
                    y_value = 147;
                    opacity_value = 0;
                    scale_value = 200;
                    rotate_value = 1300;
                    
                    break;
                }
                
                lv_style_value_t value;
                
                value.num = (int32_t)roundf(x_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_X, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(y_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_Y, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(opacity_value * 255.0f);
                lv_obj_set_local_style_prop(obj, LV_STYLE_OPA, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(scale_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_TRANSFORM_ZOOM, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(rotate_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_TRANSFORM_ANGLE, value, LV_PART_MAIN);
            }
            {
                lv_obj_t *obj = objects.obj18;
                
                float x_value = anim_state.obj_obj18_x_init_value;
                float y_value = anim_state.obj_obj18_y_init_value;
                float scale_value = anim_state.obj_obj18_scale_init_value;
                float rotate_value = anim_state.obj_obj18_rotate_init_value;
                
                while (1) {
                    // keyframe #1
                    if (timeline_position < 0) {
                        break;
                    }
                    x_value = -53;
                    y_value = 57;
                    scale_value = 220;
                    rotate_value = 0;
                    
                    // keyframe #2
                    if (timeline_position >= 0 && timeline_position < 1.5) {
                        float t = (timeline_position - 0) / 1.5;
                        // x
                        {
                            float t2 = eez_linear(t);
                            x_value = (1 - t2) * x_value + t2 * 318;
                        }
                        // y
                        {
                            float t2 = eez_linear(t);
                            y_value = (1 - t2) * y_value + t2 * 239;
                        }
                        // scale
                        scale_value += eez_linear(t) * (200 - scale_value);
                        // rotate
                        rotate_value += eez_linear(t) * (3600 - rotate_value);
                        break;
                    }
                    x_value = 318;
                    y_value = 239;
                    scale_value = 200;
                    rotate_value = 3600;
                    
                    break;
                }
                
                lv_style_value_t value;
                
                value.num = (int32_t)roundf(x_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_X, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(y_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_Y, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(scale_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_TRANSFORM_ZOOM, value, LV_PART_MAIN);
                
                value.num = (int32_t)roundf(rotate_value);
                lv_obj_set_local_style_prop(obj, LV_STYLE_TRANSFORM_ANGLE, value, LV_PART_MAIN);
            }
        }
    }
}

void create_screen_system_monitor() {
    void *flowState = getFlowState(0, 7);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.system_monitor = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_1
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_1 = obj;
            lv_obj_set_pos(obj, 10, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_system_monitor_ui_back_1, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // lv_lable_system_monitor_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.lv_lable_system_monitor_1 = obj;
            lv_obj_set_pos(obj, 137, 17);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "电池电压:20%");
        }
        {
            // lv_lable_system_monitor_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.lv_lable_system_monitor_2 = obj;
            lv_obj_set_pos(obj, 23, 56);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "WIFI:");
        }
        {
            // lv_lable_system_monitor_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.lv_lable_system_monitor_3 = obj;
            lv_obj_set_pos(obj, 23, 101);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "热点名称:");
        }
        {
            // lv_lable_system_monitor_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.lv_lable_system_monitor_4 = obj;
            lv_obj_set_pos(obj, 23, 76);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "IP:");
        }
        {
            // lv_lable_system_monitor_5
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.lv_lable_system_monitor_5 = obj;
            lv_obj_set_pos(obj, 23, 121);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "IP:");
        }
        {
            // lv_lable_system_monitor_6
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.lv_lable_system_monitor_6 = obj;
            lv_obj_set_pos(obj, 23, 140);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "连接数量:");
        }
        {
            // lv_lable_system_monitor_7
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.lv_lable_system_monitor_7 = obj;
            lv_obj_set_pos(obj, 23, 169);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "WiFi信道:");
        }
    }
    
    tick_screen_system_monitor();
}

void tick_screen_system_monitor() {
    void *flowState = getFlowState(0, 7);
    (void)flowState;
}

void create_screen_setting() {
    void *flowState = getFlowState(0, 8);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.setting = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_3
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_3 = obj;
            lv_obj_set_pos(obj, 12, 12);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_setting_ui_back_3, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.obj4 = obj;
            lv_obj_set_pos(obj, 25, 59);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_icon_wifi_setting);
            lv_obj_add_event_cb(obj, event_handler_cb_setting_obj4, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff279df6), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.obj5 = obj;
            lv_obj_set_pos(obj, 110, 70);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_icon_app_debug_toolbox);
            lv_obj_add_event_cb(obj, event_handler_cb_setting_obj5, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff279df6), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.obj6 = obj;
            lv_obj_set_pos(obj, 195, 120);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_icon_mqtt_device);
            lv_obj_add_event_cb(obj, event_handler_cb_setting_obj6, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff279df6), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 185, 172);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_icon_si_yuan_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "MQTT工具");
        }
        {
            // ui_change_touch
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_change_touch = obj;
            lv_obj_set_pos(obj, 205, 12);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, "多点触摸");
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
    
    tick_screen_setting();
}

void tick_screen_setting() {
    void *flowState = getFlowState(0, 8);
    (void)flowState;
}

void create_screen_setting_wifi_manager() {
    void *flowState = getFlowState(0, 9);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.setting_wifi_manager = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_4
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_4 = obj;
            lv_obj_set_pos(obj, 10, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_setting_wifi_manager_ui_back_4, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_label_wifi_manager_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_wifi_manager_1 = obj;
            lv_obj_set_pos(obj, 140, 2);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "WiFi未连接");
        }
        {
            // ui_label_wifi_manager_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_wifi_manager_2 = obj;
            lv_obj_set_pos(obj, 203, 79);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "WiFi列表");
        }
        {
            // ui_btn_wifi_manager_1
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_wifi_manager_1 = obj;
            lv_obj_set_pos(obj, 222, 49);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_event_cb(obj, event_handler_cb_setting_wifi_manager_ui_btn_wifi_manager_1, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff7eff41), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_label_wifi_manager_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_wifi_manager_3 = obj;
            lv_obj_set_pos(obj, 194, 133);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "WiFi AP设置");
        }
        {
            // ui_btn_wifi_manager_2
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_wifi_manager_2 = obj;
            lv_obj_set_pos(obj, 223, 103);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_event_cb(obj, event_handler_cb_setting_wifi_manager_ui_btn_wifi_manager_2, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff7eff41), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_switch_wifi_manager_1
            lv_obj_t *obj = lv_switch_create(parent_obj);
            objects.ui_switch_wifi_manager_1 = obj;
            lv_obj_set_pos(obj, 30, 89);
            lv_obj_set_size(obj, 50, 25);
            lv_obj_set_style_radius(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffaeb5), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffa0fea3), LV_PART_KNOB | LV_STATE_CHECKED);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff2d82ff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_CHECKED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_FOCUSED);
        }
        {
            // ui_label_wifi_manager_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_wifi_manager_4 = obj;
            lv_obj_set_pos(obj, 21, 114);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "启用WiFi");
        }
        {
            // ui_switch_wifi_manager_2
            lv_obj_t *obj = lv_switch_create(parent_obj);
            objects.ui_switch_wifi_manager_2 = obj;
            lv_obj_set_pos(obj, 28, 153);
            lv_obj_set_size(obj, 50, 25);
            lv_obj_set_style_radius(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffaeb5), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffa0fea3), LV_PART_KNOB | LV_STATE_CHECKED);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff2d82ff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_CHECKED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_FOCUSED);
        }
        {
            // ui_label_wifi_manager_5
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_wifi_manager_5 = obj;
            lv_obj_set_pos(obj, 39, 178);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "热点");
        }
    }
    
    tick_screen_setting_wifi_manager();
}

void tick_screen_setting_wifi_manager() {
    void *flowState = getFlowState(0, 9);
    (void)flowState;
}

void create_screen_setting_wifi_manager_connect() {
    void *flowState = getFlowState(0, 10);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.setting_wifi_manager_connect = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_wifi_manager_lable_1
            lv_obj_t *obj = lv_list_create(parent_obj);
            objects.ui_wifi_manager_lable_1 = obj;
            lv_obj_set_pos(obj, 95, 21);
            lv_obj_set_size(obj, 213, 219);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff93fcf4), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_back_29
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_29 = obj;
            lv_obj_set_pos(obj, 10, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_setting_wifi_manager_connect_ui_back_29, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
    }
    
    tick_screen_setting_wifi_manager_connect();
}

void tick_screen_setting_wifi_manager_connect() {
    void *flowState = getFlowState(0, 10);
    (void)flowState;
}

void create_screen_setting_wifi_manager_ap() {
    void *flowState = getFlowState(0, 11);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.setting_wifi_manager_ap = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_30
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_30 = obj;
            lv_obj_set_pos(obj, 10, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_setting_wifi_manager_ap_ui_back_30, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
    }
    
    tick_screen_setting_wifi_manager_ap();
}

void tick_screen_setting_wifi_manager_ap() {
    void *flowState = getFlowState(0, 11);
    (void)flowState;
}

void create_screen_setting_system_resources() {
    void *flowState = getFlowState(0, 12);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.setting_system_resources = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_img_create(parent_obj);
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_img_gpio);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_back_7
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.ui_back_7 = obj;
                    lv_obj_set_pos(obj, 17, 14);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_ctrl_back);
                    lv_obj_add_event_cb(obj, event_handler_cb_setting_system_resources_ui_back_7, LV_EVENT_ALL, flowState);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
                }
            }
        }
    }
    
    tick_screen_setting_system_resources();
}

void tick_screen_setting_system_resources() {
    void *flowState = getFlowState(0, 12);
    (void)flowState;
}

void create_screen_setting_settings_onenet() {
    void *flowState = getFlowState(0, 13);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.setting_settings_onenet = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_13
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_13 = obj;
            lv_obj_set_pos(obj, 12, 12);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_setting_settings_onenet_ui_back_13, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_slider_device_temp
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.ui_slider_device_temp = obj;
            lv_obj_set_pos(obj, 131, 37);
            lv_obj_set_size(obj, 171, 16);
            lv_slider_set_range(obj, 0, 60);
            lv_slider_set_value(obj, 20, LV_ANIM_OFF);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff4bdff9), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff606366), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 55, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_label_device_temp_value
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_label_device_temp_value = obj;
                    lv_obj_set_pos(obj, 71, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff048824), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "33°");
                }
            }
        }
        {
            // ui_label_device_temp
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_device_temp = obj;
            lv_obj_set_pos(obj, 90, 37);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "温度");
        }
        {
            // ui_slider_device_humi
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.ui_slider_device_humi = obj;
            lv_obj_set_pos(obj, 131, 67);
            lv_obj_set_size(obj, 171, 16);
            lv_slider_set_value(obj, 50, LV_ANIM_OFF);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff4bdff9), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff606366), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 55, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_label_device_humi_value
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_label_device_humi_value = obj;
                    lv_obj_set_pos(obj, 70, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff048824), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "33%");
                }
            }
        }
        {
            // ui_label_device_humi
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_device_humi = obj;
            lv_obj_set_pos(obj, 90, 67);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "湿度");
        }
        {
            // ui_slider_device_gas
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.ui_slider_device_gas = obj;
            lv_obj_set_pos(obj, 131, 96);
            lv_obj_set_size(obj, 171, 16);
            lv_slider_set_range(obj, 0, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff4bdff9), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff606366), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 55, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_label_device_gas_value
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_label_device_gas_value = obj;
                    lv_obj_set_pos(obj, 70, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff048824), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "0PPm");
                }
            }
        }
        {
            // ui_label_device_gas
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_device_gas = obj;
            lv_obj_set_pos(obj, 57, 96);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "可燃气体");
        }
        {
            // ui_switch_device_human
            lv_obj_t *obj = lv_switch_create(parent_obj);
            objects.ui_switch_device_human = obj;
            lv_obj_set_pos(obj, 90, 129);
            lv_obj_set_size(obj, 50, 25);
        }
        {
            // ui_label_device_human
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_device_human = obj;
            lv_obj_set_pos(obj, 18, 132);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "是否有人");
        }
        {
            // ui_switch_device_open
            lv_obj_t *obj = lv_switch_create(parent_obj);
            objects.ui_switch_device_open = obj;
            lv_obj_set_pos(obj, 247, 129);
            lv_obj_set_size(obj, 50, 25);
        }
        {
            // ui_label_device_open
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_device_open = obj;
            lv_obj_set_pos(obj, 175, 132);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "是否开门");
        }
        {
            // ui_switch_device_light
            lv_obj_t *obj = lv_switch_create(parent_obj);
            objects.ui_switch_device_light = obj;
            lv_obj_set_pos(obj, 90, 169);
            lv_obj_set_size(obj, 50, 25);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
        }
        {
            // ui_label_device_light
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_device_light = obj;
            lv_obj_set_pos(obj, 18, 172);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "灯状态");
        }
        {
            // ui_button_device_refresh
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_button_device_refresh = obj;
            lv_obj_set_pos(obj, 184, 169);
            lv_obj_set_size(obj, 100, 50);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff2196f3), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff06dd3a), LV_PART_MAIN | LV_STATE_PRESSED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_label_device_refresh
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_label_device_refresh = obj;
                    lv_obj_set_pos(obj, 5, 8);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "上传数据");
                }
            }
        }
        {
            // ui_label_device_gas_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_device_gas_1 = obj;
            lv_obj_set_pos(obj, 10, 44);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "自动上传");
        }
        {
            // ui_label_device_time_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_device_time_1 = obj;
            lv_obj_set_pos(obj, 32, 66);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "20");
        }
    }
    
    tick_screen_setting_settings_onenet();
}

void tick_screen_setting_settings_onenet() {
    void *flowState = getFlowState(0, 13);
    (void)flowState;
}

void create_screen_control_panel() {
    void *flowState = getFlowState(0, 14);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.control_panel = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.obj7 = obj;
            lv_obj_set_pos(obj, 102, 42);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_icon_app_control);
            lv_obj_add_event_cb(obj, event_handler_cb_control_panel_obj7, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff275fff), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.obj8 = obj;
            lv_obj_set_pos(obj, 40, 137);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_icon_app_control);
            lv_obj_add_event_cb(obj, event_handler_cb_control_panel_obj8, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff275fff), LV_PART_MAIN | LV_STATE_PRESSED);
        }
    }
    
    tick_screen_control_panel();
}

void tick_screen_control_panel() {
    void *flowState = getFlowState(0, 14);
    (void)flowState;
}

void create_screen_control_panel_tank() {
    void *flowState = getFlowState(0, 15);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.control_panel_tank = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_31
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_31 = obj;
            lv_obj_set_pos(obj, 5, 5);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_control_panel_tank_ui_back_31, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_slider_tank_1
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.ui_slider_tank_1 = obj;
            lv_obj_set_pos(obj, 35, 20);
            lv_obj_set_size(obj, 35, 199);
            lv_slider_set_range(obj, -1000, 1000);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff42e3ff), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffff7cbc), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 55, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_slider_tank_2
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.ui_slider_tank_2 = obj;
            lv_obj_set_pos(obj, 94, 166);
            lv_obj_set_size(obj, 213, 35);
            lv_slider_set_range(obj, -1000, 1000);
            lv_slider_set_value(obj, 20, LV_ANIM_OFF);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff42e3ff), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffff7cbc), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 55, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_btn_tank_1
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_tank_1 = obj;
            lv_obj_set_pos(obj, 268, 20);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff77fffb), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff70f368), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_tank_2
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_tank_2 = obj;
            lv_obj_set_pos(obj, 114, 18);
            lv_obj_set_size(obj, 30, 31);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff77fffb), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff70f368), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff58fa57), LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
        }
        {
            // ui_label_tank_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_tank_1 = obj;
            lv_obj_set_pos(obj, 266, 50);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "停止");
        }
        {
            // ui_label_tank_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_tank_2 = obj;
            lv_obj_set_pos(obj, 113, 48);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "自由");
        }
        {
            lv_obj_t *obj = lv_line_create(parent_obj);
            lv_obj_set_pos(obj, 32, 100);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            static lv_point_t line_points[] = {
                { 0, 0 },
                { 40, 0 },
                { 40, 40 },
                { 0, 40 },
                { 0, 0 }
            };
            lv_line_set_points(obj, line_points, 5);
        }
        {
            lv_obj_t *obj = lv_line_create(parent_obj);
            lv_obj_set_pos(obj, 182, 163);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            static lv_point_t line_points[] = {
                { 0, 0 },
                { 40, 0 },
                { 40, 40 },
                { 0, 40 },
                { 0, 0 }
            };
            lv_line_set_points(obj, line_points, 5);
        }
        {
            // ui_btn_tank_3
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_tank_3 = obj;
            lv_obj_set_pos(obj, 244, 107);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff77fffb), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff70f368), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff58fa57), LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
        }
        {
            // ui_label_tank_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_tank_3 = obj;
            lv_obj_set_pos(obj, 243, 137);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "自由");
        }
    }
    
    tick_screen_control_panel_tank();
}

void tick_screen_control_panel_tank() {
    void *flowState = getFlowState(0, 15);
    (void)flowState;
}

void create_screen_control_panel_car() {
    void *flowState = getFlowState(0, 16);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.control_panel_car = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_5
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_5 = obj;
            lv_obj_set_pos(obj, 12, 12);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_home);
            lv_obj_add_event_cb(obj, event_handler_cb_control_panel_car_ui_back_5, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_ys_function_1
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_ys_function_1 = obj;
            lv_obj_set_pos(obj, 246, 42);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_home);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_ys_function_3
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_ys_function_3 = obj;
            lv_obj_set_pos(obj, 246, 116);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_home);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_ys_function_2
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_ys_function_2 = obj;
            lv_obj_set_pos(obj, 246, 79);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_home);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_ys_up
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_ys_up = obj;
            lv_obj_set_pos(obj, 75, 42);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_ys_down
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_ys_down = obj;
            lv_obj_set_pos(obj, 75, 166);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_ys_left
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_ys_left = obj;
            lv_obj_set_pos(obj, 12, 104);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_ys_right
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_ys_right = obj;
            lv_obj_set_pos(obj, 138, 104);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_wk_back_data
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_wk_back_data = obj;
            lv_obj_set_pos(obj, 284, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_home);
            lv_obj_add_event_cb(obj, event_handler_cb_control_panel_car_ui_wk_back_data, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_ys_function_4
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_ys_function_4 = obj;
            lv_obj_set_pos(obj, 246, 155);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_home);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_ys_function_5
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_ys_function_5 = obj;
            lv_obj_set_pos(obj, 246, 192);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_home);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_lable_wukong1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_wukong1 = obj;
            lv_obj_set_pos(obj, 276, 47);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "on");
        }
        {
            // ui_lable_wukong1_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_wukong1_1 = obj;
            lv_obj_set_pos(obj, 276, 85);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "off");
        }
        {
            // ui_lable_wukong1_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_wukong1_2 = obj;
            lv_obj_set_pos(obj, 275, 121);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "1        ");
        }
        {
            // ui_lable_wukong1_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_wukong1_3 = obj;
            lv_obj_set_pos(obj, 274, 160);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "2        ");
        }
        {
            // ui_lable_wukong1_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_wukong1_4 = obj;
            lv_obj_set_pos(obj, 274, 197);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "3        ");
        }
    }
    
    tick_screen_control_panel_car();
}

void tick_screen_control_panel_car() {
    void *flowState = getFlowState(0, 16);
    (void)flowState;
}

void create_screen_control_panel_setting() {
    void *flowState = getFlowState(0, 17);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.control_panel_setting = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_____________
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.ui_____________ = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 320, 240);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_test_tarea_2
                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                    objects.ui_test_tarea_2 = obj;
                    lv_obj_set_pos(obj, 0, 95);
                    lv_obj_set_size(obj, 160, 50);
                    lv_textarea_set_max_length(obj, 128);
                    lv_textarea_set_text(obj, "aa23456799zz");
                    lv_textarea_set_one_line(obj, false);
                    lv_textarea_set_password_mode(obj, false);
                    lv_obj_add_event_cb(obj, event_handler_cb_control_panel_setting_ui_test_tarea_2, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 146, 373);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_label_set_text(obj, "end");
                }
                {
                    // ui_test_tarea_3
                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                    objects.ui_test_tarea_3 = obj;
                    lv_obj_set_pos(obj, -1, 145);
                    lv_obj_set_size(obj, 160, 50);
                    lv_textarea_set_max_length(obj, 128);
                    lv_textarea_set_text(obj, "aa33456799zz");
                    lv_textarea_set_one_line(obj, false);
                    lv_textarea_set_password_mode(obj, false);
                    lv_obj_add_event_cb(obj, event_handler_cb_control_panel_setting_ui_test_tarea_3, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // ui_test_tarea_1
                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                    objects.ui_test_tarea_1 = obj;
                    lv_obj_set_pos(obj, 0, 45);
                    lv_obj_set_size(obj, 160, 50);
                    lv_textarea_set_max_length(obj, 128);
                    lv_textarea_set_text(obj, "aa13456799zz");
                    lv_textarea_set_one_line(obj, false);
                    lv_textarea_set_password_mode(obj, false);
                    lv_obj_add_event_cb(obj, event_handler_cb_control_panel_setting_ui_test_tarea_1, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // ui_test_tarea_4
                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                    objects.ui_test_tarea_4 = obj;
                    lv_obj_set_pos(obj, -1, 195);
                    lv_obj_set_size(obj, 160, 50);
                    lv_textarea_set_max_length(obj, 128);
                    lv_textarea_set_text(obj, "aa43456799zz");
                    lv_textarea_set_one_line(obj, false);
                    lv_textarea_set_password_mode(obj, false);
                    lv_obj_add_event_cb(obj, event_handler_cb_control_panel_setting_ui_test_tarea_4, LV_EVENT_ALL, flowState);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
            }
        }
        {
            // ui_back_6
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_6 = obj;
            lv_obj_set_pos(obj, 9, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_home);
            lv_obj_add_event_cb(obj, event_handler_cb_control_panel_setting_ui_back_6, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_keyboard_wu_kong
            lv_obj_t *obj = lv_keyboard_create(parent_obj);
            objects.ui_keyboard_wu_kong = obj;
            lv_obj_set_pos(obj, 9, 85);
            lv_obj_set_size(obj, 300, 130);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
    
    tick_screen_control_panel_setting();
}

void tick_screen_control_panel_setting() {
    void *flowState = getFlowState(0, 17);
    (void)flowState;
}

void create_screen_device_control() {
    void *flowState = getFlowState(0, 18);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.device_control = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_8
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_8 = obj;
            lv_obj_set_pos(obj, 11, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_device_control_ui_back_8, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_icon_script_mouse_keyboard
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_icon_script_mouse_keyboard = obj;
            lv_obj_set_pos(obj, 241, 102);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_icon_app_mouse_keyboard);
            lv_obj_add_event_cb(obj, event_handler_cb_device_control_ui_icon_script_mouse_keyboard, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffed62ff), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 231, 154);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "键鼠连点器");
        }
        {
            // ui_icon_script_controller
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_icon_script_controller = obj;
            lv_obj_set_pos(obj, 241, 23);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_icon_app_script_controller);
            lv_obj_add_event_cb(obj, event_handler_cb_device_control_ui_icon_script_controller, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffed62ff), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 231, 75);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "脚本编辑器");
        }
        {
            // ui_icon_script_mouse_keyboard_1
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_icon_script_mouse_keyboard_1 = obj;
            lv_obj_set_pos(obj, 231, 183);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_icon_app_spin);
            lv_obj_add_event_cb(obj, event_handler_cb_device_control_ui_icon_script_mouse_keyboard_1, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffed62ff), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            lv_obj_set_pos(obj, 21, 69);
            lv_obj_set_size(obj, 130, 152);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_switch_device_control_2
                    lv_obj_t *obj = lv_switch_create(parent_obj);
                    objects.ui_switch_device_control_2 = obj;
                    lv_obj_set_pos(obj, 70, 0);
                    lv_obj_set_size(obj, 50, 25);
                    lv_obj_set_style_radius(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffaeb5), LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffa0fea3), LV_PART_KNOB | LV_STATE_CHECKED);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_color(obj, lv_color_hex(0xff2d82ff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_CHECKED);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_FOCUSED);
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 79, 25);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "键鼠");
                }
                {
                    // ui_switch_device_control_5
                    lv_obj_t *obj = lv_switch_create(parent_obj);
                    objects.ui_switch_device_control_5 = obj;
                    lv_obj_set_pos(obj, 70, 108);
                    lv_obj_set_size(obj, 50, 25);
                    lv_obj_set_style_radius(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffaeb5), LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffa0fea3), LV_PART_KNOB | LV_STATE_CHECKED);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_color(obj, lv_color_hex(0xff2d82ff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_CHECKED);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_FOCUSED);
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 63, 133);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "坐标鼠标");
                }
                {
                    // ui_switch_device_control_3
                    lv_obj_t *obj = lv_switch_create(parent_obj);
                    objects.ui_switch_device_control_3 = obj;
                    lv_obj_set_pos(obj, 0, 54);
                    lv_obj_set_size(obj, 50, 25);
                    lv_obj_set_style_radius(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffaeb5), LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffa0fea3), LV_PART_KNOB | LV_STATE_CHECKED);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_color(obj, lv_color_hex(0xff2d82ff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_CHECKED);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_FOCUSED);
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 9, 79);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "键盘");
                }
                {
                    // ui_switch_device_control_1
                    lv_obj_t *obj = lv_switch_create(parent_obj);
                    objects.ui_switch_device_control_1 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, 50, 25);
                    lv_obj_set_style_radius(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffaeb5), LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffa0fea3), LV_PART_KNOB | LV_STATE_CHECKED);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_color(obj, lv_color_hex(0xff2d82ff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_CHECKED);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_FOCUSED);
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 9, 25);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "鼠标");
                }
                {
                    // ui_switch_device_control_4
                    lv_obj_t *obj = lv_switch_create(parent_obj);
                    objects.ui_switch_device_control_4 = obj;
                    lv_obj_set_pos(obj, 70, 54);
                    lv_obj_set_size(obj, 50, 25);
                    lv_obj_set_style_radius(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffaeb5), LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffa0fea3), LV_PART_KNOB | LV_STATE_CHECKED);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_color(obj, lv_color_hex(0xff2d82ff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_CHECKED);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_FOCUSED);
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 71, 79);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "触摸板");
                }
            }
        }
    }
    
    tick_screen_device_control();
}

void tick_screen_device_control() {
    void *flowState = getFlowState(0, 18);
    (void)flowState;
}

void create_screen_device_control_auto_clicker() {
    void *flowState = getFlowState(0, 19);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.device_control_auto_clicker = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_9
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_9 = obj;
            lv_obj_set_pos(obj, 11, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_device_control_auto_clicker_ui_back_9, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_auto_clicker_1
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_auto_clicker_1 = obj;
            lv_obj_set_pos(obj, 17, 58);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_auto_clicker_2
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_auto_clicker_2 = obj;
            lv_obj_set_pos(obj, 69, 58);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_auto_clicker_3
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_auto_clicker_3 = obj;
            lv_obj_set_pos(obj, 121, 58);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_auto_clicker_4
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_auto_clicker_4 = obj;
            lv_obj_set_pos(obj, 173, 58);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_auto_clicker_5
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_auto_clicker_5 = obj;
            lv_obj_set_pos(obj, 10, 129);
            lv_obj_set_size(obj, 146, 101);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33ff1d), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_label_auto_clicker_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_label_auto_clicker_1 = obj;
            lv_obj_set_pos(obj, 165, 171);
            lv_obj_set_size(obj, 145, 18);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "下次触发:0");
        }
        {
            // ui_btn_auto_clicker_6
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_auto_clicker_6 = obj;
            lv_obj_set_pos(obj, 165, 129);
            lv_obj_set_size(obj, 146, 101);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff5913), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_cheakbox_mouse_keyboard_1
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_cheakbox_mouse_keyboard_1 = obj;
            lv_obj_set_pos(obj, 245, 49);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, "长按");
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_cheakbox_mouse_keyboard_right
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_cheakbox_mouse_keyboard_right = obj;
            lv_obj_set_pos(obj, 245, 103);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, "右键");
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_cheakbox_mouse_keyboard_left
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_cheakbox_mouse_keyboard_left = obj;
            lv_obj_set_pos(obj, 245, 76);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, "左键");
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_text_area_mouse_keyboard_time
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.ui_text_area_mouse_keyboard_time = obj;
            lv_obj_set_pos(obj, 45, 7);
            lv_obj_set_size(obj, 111, 51);
            lv_textarea_set_max_length(obj, 9);
            lv_textarea_set_placeholder_text(obj, "触发时间(ms)");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_device_control_auto_clicker_ui_text_area_mouse_keyboard_time, LV_EVENT_ALL, flowState);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_text_area_mouse_keyboard_key
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.ui_text_area_mouse_keyboard_key = obj;
            lv_obj_set_pos(obj, 156, 7);
            lv_obj_set_size(obj, 111, 39);
            lv_textarea_set_max_length(obj, 9);
            lv_textarea_set_placeholder_text(obj, "键盘按键");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_device_control_auto_clicker_ui_text_area_mouse_keyboard_key, LV_EVENT_ALL, flowState);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_keboard_mouse_keyboard
            lv_obj_t *obj = lv_keyboard_create(parent_obj);
            objects.ui_keboard_mouse_keyboard = obj;
            lv_obj_set_pos(obj, 10, 87);
            lv_obj_set_size(obj, 300, 134);
            lv_keyboard_set_mode(obj, LV_KEYBOARD_MODE_SPECIAL);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj9 = obj;
            lv_obj_set_pos(obj, 267, 7);
            lv_obj_set_size(obj, 53, 39);
            lv_obj_add_event_cb(obj, event_handler_cb_device_control_auto_clicker_obj9, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "  提示");
        }
        {
            // ui_lable_mouse_keyboard_tip
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_mouse_keyboard_tip = obj;
            lv_obj_set_pos(obj, 0, 128);
            lv_obj_set_size(obj, 320, 112);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "四个按钮为上下左右移动鼠标,绿和红色按钮对应开始连点和结束连点.可以在输入框内输入一个或者多个字符,对应键盘上的按键,如小写字母aw,可以对按键A和W进行连点操作");
        }
    }
    
    tick_screen_device_control_auto_clicker();
}

void tick_screen_device_control_auto_clicker() {
    void *flowState = getFlowState(0, 19);
    (void)flowState;
}

void create_screen_device_control_script_controller() {
    void *flowState = getFlowState(0, 20);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.device_control_script_controller = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_10
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_10 = obj;
            lv_obj_set_pos(obj, 11, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_device_control_script_controller_ui_back_10, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
    }
    
    tick_screen_device_control_script_controller();
}

void tick_screen_device_control_script_controller() {
    void *flowState = getFlowState(0, 20);
    (void)flowState;
}

void create_screen_device_control_spin() {
    void *flowState = getFlowState(0, 21);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.device_control_spin = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_11
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_11 = obj;
            lv_obj_set_pos(obj, 11, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_device_control_spin_ui_back_11, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_device_spin_1
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_device_spin_1 = obj;
            lv_obj_set_pos(obj, 129, 63);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_device_spin_2
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_device_spin_2 = obj;
            lv_obj_set_pos(obj, 279, 63);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_slider_device_spin_1
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.ui_slider_device_spin_1 = obj;
            lv_obj_set_pos(obj, 175, 73);
            lv_obj_set_size(obj, 88, 10);
            lv_slider_set_range(obj, -127, 127);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffb7ff61), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff606366), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 55, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_btn_device_spin_3
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_device_spin_3 = obj;
            lv_obj_set_pos(obj, 2, 52);
            lv_obj_set_size(obj, 116, 92);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33ff1d), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_device_spin_4
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_device_spin_4 = obj;
            lv_obj_set_pos(obj, 2, 146);
            lv_obj_set_size(obj, 116, 92);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff5913), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_labe_device_spin_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_labe_device_spin_1 = obj;
            lv_obj_set_pos(obj, 129, 44);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "左右旋转速度:0");
        }
        {
            // ui_btn_device_spin_5
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_device_spin_5 = obj;
            lv_obj_set_pos(obj, 129, 111);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_device_spin_6
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_device_spin_6 = obj;
            lv_obj_set_pos(obj, 279, 111);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_slider_device_spin_2
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.ui_slider_device_spin_2 = obj;
            lv_obj_set_pos(obj, 175, 121);
            lv_obj_set_size(obj, 88, 10);
            lv_slider_set_range(obj, -127, 127);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffb7ff61), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff606366), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 55, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_labe_device_spin_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_labe_device_spin_2 = obj;
            lv_obj_set_pos(obj, 129, 93);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "上下旋转速度:0");
        }
        {
            // ui_btn_device_spin_7
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_device_spin_7 = obj;
            lv_obj_set_pos(obj, 129, 160);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_device_spin_8
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_device_spin_8 = obj;
            lv_obj_set_pos(obj, 279, 160);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_slider_device_spin_3
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.ui_slider_device_spin_3 = obj;
            lv_obj_set_pos(obj, 175, 170);
            lv_obj_set_size(obj, 88, 10);
            lv_slider_set_range(obj, -127, 127);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffb7ff61), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff606366), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 55, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_labe_device_spin_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_labe_device_spin_3 = obj;
            lv_obj_set_pos(obj, 129, 141);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "水平滚动速度:0");
        }
        {
            // ui_btn_device_spin_9
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_device_spin_9 = obj;
            lv_obj_set_pos(obj, 129, 208);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_device_spin_10
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_device_spin_10 = obj;
            lv_obj_set_pos(obj, 279, 208);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_slider_device_spin_4
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.ui_slider_device_spin_4 = obj;
            lv_obj_set_pos(obj, 175, 218);
            lv_obj_set_size(obj, 88, 10);
            lv_slider_set_range(obj, -127, 127);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffb7ff61), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff606366), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 55, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_labe_device_spin_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_labe_device_spin_4 = obj;
            lv_obj_set_pos(obj, 129, 190);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "上下滚动速度:0");
        }
        {
            // ui_btn_device_spin_11
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_device_spin_11 = obj;
            lv_obj_set_pos(obj, 279, 8);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xfff83b3b), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_checkbox_device_spin_1
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.ui_checkbox_device_spin_1 = obj;
            lv_obj_set_pos(obj, 174, 11);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, "开启长按");
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_switch_device_spin_1
            lv_obj_t *obj = lv_switch_create(parent_obj);
            objects.ui_switch_device_spin_1 = obj;
            lv_obj_set_pos(obj, 97, 11);
            lv_obj_set_size(obj, 50, 25);
            lv_obj_set_style_radius(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff7ce4fc), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff2d82ff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_CHECKED);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_FOCUSED);
        }
    }
    
    tick_screen_device_control_spin();
}

void tick_screen_device_control_spin() {
    void *flowState = getFlowState(0, 21);
    (void)flowState;
}

void create_screen_animation() {
    void *flowState = getFlowState(0, 22);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.animation = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_12
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_12 = obj;
            lv_obj_set_pos(obj, 11, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_animation_ui_back_12, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.obj10 = obj;
            lv_obj_set_pos(obj, 38, 147);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_icon_app_animation_1);
            lv_obj_add_event_cb(obj, event_handler_cb_animation_obj10, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffffa5fc), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.obj11 = obj;
            lv_obj_set_pos(obj, 140, 148);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_icon_app_animation_2);
            lv_obj_add_event_cb(obj, event_handler_cb_animation_obj11, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffffa5fc), LV_PART_MAIN | LV_STATE_PRESSED);
        }
    }
    
    tick_screen_animation();
}

void tick_screen_animation() {
    void *flowState = getFlowState(0, 22);
    (void)flowState;
}

void create_screen_animation_test_1() {
    void *flowState = getFlowState(0, 23);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.animation_test_1 = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_14
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_14 = obj;
            lv_obj_set_pos(obj, 11, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_animation_test_1_ui_back_14, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_back_15
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_15 = obj;
            lv_obj_set_pos(obj, 63, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_more);
            lv_obj_add_event_cb(obj, event_handler_cb_animation_test_1_ui_back_15, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_animation_img_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.ui_animation_img_1 = obj;
            lv_obj_set_pos(obj, 48, 80);
            lv_obj_set_size(obj, 80, 80);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_bg_img_src(obj, &img_img_xing_xing_1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_transform_pivot_x(obj, 40, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_transform_pivot_y(obj, 40, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_animation_img_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.ui_animation_img_3 = obj;
            lv_obj_set_pos(obj, 181, 80);
            lv_obj_set_size(obj, 80, 80);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_bg_img_src(obj, &img_img_start_2, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_transform_pivot_x(obj, 40, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_transform_pivot_y(obj, 40, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
    
    tick_screen_animation_test_1();
}

void tick_screen_animation_test_1() {
    void *flowState = getFlowState(0, 23);
    (void)flowState;
}

void create_screen_animation_test_set_1() {
    void *flowState = getFlowState(0, 24);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.animation_test_set_1 = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_16
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_16 = obj;
            lv_obj_set_pos(obj, 11, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_animation_test_set_1_ui_back_16, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_silder_animation_test1_1
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.ui_silder_animation_test1_1 = obj;
            lv_obj_set_pos(obj, 63, 83);
            lv_obj_set_size(obj, 201, 24);
            lv_slider_set_range(obj, 0, 300);
            lv_slider_set_value(obj, 150, LV_ANIM_OFF);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff4bdff9), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff606366), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 55, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_btn_animation_test1_jian_1
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_animation_test1_jian_1 = obj;
            lv_obj_set_pos(obj, 11, 70);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_animation_test1_jia_1
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_animation_test1_jia_1 = obj;
            lv_obj_set_pos(obj, 266, 70);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_lable_animation_test1_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_animation_test1_1 = obj;
            lv_obj_set_pos(obj, 85, 51);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "弹性系数:0");
        }
        {
            // ui_silder_animation_test1_2
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.ui_silder_animation_test1_2 = obj;
            lv_obj_set_pos(obj, 63, 182);
            lv_obj_set_size(obj, 201, 25);
            lv_slider_set_range(obj, 0, 300);
            lv_slider_set_value(obj, 80, LV_ANIM_OFF);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfff7a9cc), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff606366), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 55, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_btn_animation_test1_jian_2
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_animation_test1_jian_2 = obj;
            lv_obj_set_pos(obj, 11, 169);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_animation_test1_jia_2
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_animation_test1_jia_2 = obj;
            lv_obj_set_pos(obj, 266, 169);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_lable_animation_test1_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_animation_test1_2 = obj;
            lv_obj_set_pos(obj, 86, 150);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "阻尼系数:0");
        }
    }
    
    tick_screen_animation_test_set_1();
}

void tick_screen_animation_test_set_1() {
    void *flowState = getFlowState(0, 24);
    (void)flowState;
}

void create_screen_animation_test_2() {
    void *flowState = getFlowState(0, 25);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.animation_test_2 = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_17
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_17 = obj;
            lv_obj_set_pos(obj, 11, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_animation_test_2_ui_back_17, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_back_18
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_18 = obj;
            lv_obj_set_pos(obj, 63, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_more);
            lv_obj_add_event_cb(obj, event_handler_cb_animation_test_2_ui_back_18, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_animation_img_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.ui_animation_img_2 = obj;
            lv_obj_set_pos(obj, 99, 73);
            lv_obj_set_size(obj, 80, 80);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_bg_img_src(obj, &img_img_xing_xing_1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_transform_pivot_x(obj, 40, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_transform_pivot_y(obj, 40, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
    
    tick_screen_animation_test_2();
}

void tick_screen_animation_test_2() {
    void *flowState = getFlowState(0, 25);
    (void)flowState;
}

void create_screen_animation_test_set_2() {
    void *flowState = getFlowState(0, 26);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.animation_test_set_2 = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_19
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_19 = obj;
            lv_obj_set_pos(obj, 11, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_animation_test_set_2_ui_back_19, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_silder_animation_test2_3
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.ui_silder_animation_test2_3 = obj;
            lv_obj_set_pos(obj, 60, 83);
            lv_obj_set_size(obj, 201, 25);
            lv_slider_set_value(obj, 10, LV_ANIM_OFF);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1dd1d3), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff606366), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 55, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_btn_animation_test2_jian_3
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_animation_test2_jian_3 = obj;
            lv_obj_set_pos(obj, 8, 70);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_animation_test2_jia_3
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_animation_test2_jia_3 = obj;
            lv_obj_set_pos(obj, 263, 70);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_labe_animation_test2_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_labe_animation_test2_3 = obj;
            lv_obj_set_pos(obj, 81, 44);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "权值:0");
        }
    }
    
    tick_screen_animation_test_set_2();
}

void tick_screen_animation_test_set_2() {
    void *flowState = getFlowState(0, 26);
    (void)flowState;
}

void create_screen_dorm_monitor() {
    void *flowState = getFlowState(0, 27);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.dorm_monitor = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_img_src(obj, &img_bg_yunyun, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_20
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_20 = obj;
            lv_obj_set_pos(obj, 10, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_dorm_monitor_ui_back_20, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_container_dorm_overview_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.ui_container_dorm_overview_1 = obj;
            lv_obj_set_pos(obj, 4, 51);
            lv_obj_set_size(obj, 134, 97);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffd8fed5), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 220, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_lable_dorm_overview_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_2 = obj;
                    lv_obj_set_pos(obj, 8, 7);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff0b7e90), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "桌面灯");
                }
                {
                    // ui_switch_dorm_overview_1
                    lv_obj_t *obj = lv_switch_create(parent_obj);
                    objects.ui_switch_dorm_overview_1 = obj;
                    lv_obj_set_pos(obj, 75, 65);
                    lv_obj_set_size(obj, 55, 26);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff41d5ec), LV_PART_INDICATOR | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff41ec72), LV_PART_INDICATOR | LV_STATE_CHECKED);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_INDICATOR | LV_STATE_CHECKED);
                }
            }
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj12 = obj;
            lv_obj_set_pos(obj, 145, 177);
            lv_obj_set_size(obj, 170, 57);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_dorm_monitor_obj12, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffeffad7), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 220, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_lable_dorm_overview_7
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_7 = obj;
                    lv_obj_set_pos(obj, 5, 28);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff089f92), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "天气晴朗空气清新");
                }
                {
                    // ui_lable_dorm_overview_10
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_10 = obj;
                    lv_obj_set_pos(obj, 5, 4);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff089f92), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "温馨提示:");
                }
            }
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj19 = obj;
            lv_obj_set_pos(obj, 145, 4);
            lv_obj_set_size(obj, 170, 75);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_opa(obj, 220, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfffee0e0), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    lv_obj_set_pos(obj, -6, 28);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_img_temperature);
                }
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    lv_obj_set_pos(obj, 65, 27);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_img_humidity);
                }
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    lv_obj_set_pos(obj, 65, -7);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_img_illuminance_01);
                }
                {
                    // ui_lable_dorm_overview_13
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_13 = obj;
                    lv_obj_set_pos(obj, 101, -1);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffcc8e35), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "80lux");
                }
                {
                    // ui_lable_dorm_overview_5
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_5 = obj;
                    lv_obj_set_pos(obj, 27, 33);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff03910c), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "26°");
                }
                {
                    // ui_lable_dorm_overview_6
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_6 = obj;
                    lv_obj_set_pos(obj, 101, 32);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff087695), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "56%");
                }
                {
                    // ui_lable_dorm_overview_8
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_8 = obj;
                    lv_obj_set_pos(obj, 0, -2);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff1d5583), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "室内");
                }
            }
        }
        {
            // ui_lable_dorm_overview_15
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_dorm_overview_15 = obj;
            lv_obj_set_pos(obj, 12, 94);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff35d69c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "次数:");
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj20 = obj;
            lv_obj_set_pos(obj, 145, 84);
            lv_obj_set_size(obj, 170, 87);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffcaf3ff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 220, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    lv_obj_set_pos(obj, -6, 26);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_img_temperature);
                }
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    lv_obj_set_pos(obj, 65, 26);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_img_humidity);
                }
                {
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    lv_obj_set_pos(obj, 65, -9);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, &img_img_illuminance_02);
                }
                {
                    // ui_lable_dorm_overview_14
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_14 = obj;
                    lv_obj_set_pos(obj, 100, -5);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffe66445), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "100lux");
                }
                {
                    // ui_lable_dorm_overview_3
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_3 = obj;
                    lv_obj_set_pos(obj, 26, 31);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff037f0b), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "22°");
                }
                {
                    // ui_lable_dorm_overview_4
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_4 = obj;
                    lv_obj_set_pos(obj, 101, 31);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff0b1f91), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "38%");
                }
                {
                    // ui_lable_dorm_overview_9
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_9 = obj;
                    lv_obj_set_pos(obj, 0, -4);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff16581d), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "室外");
                }
            }
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj21 = obj;
            lv_obj_set_pos(obj, 4, 152);
            lv_obj_set_size(obj, 134, 82);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffdafff2), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 220, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_lable_dorm_overview_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_1 = obj;
                    lv_obj_set_pos(obj, -6, -9);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff08ab0b), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "宿舍灯");
                }
                {
                    // ui_btn_dorm_overview_1
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.ui_btn_dorm_overview_1 = obj;
                    lv_obj_set_pos(obj, -7, 13);
                    lv_obj_set_size(obj, 50, 50);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    // ui_btn_dorm_overview_2
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.ui_btn_dorm_overview_2 = obj;
                    lv_obj_set_pos(obj, 52, 13);
                    lv_obj_set_size(obj, 50, 50);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xfff12525), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
                }
            }
        }
        {
            // ui_back_22
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_22 = obj;
            lv_obj_set_pos(obj, 48, 11);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_more);
            lv_obj_add_event_cb(obj, event_handler_cb_dorm_monitor_ui_back_22, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_lable_dorm_overview_16
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_dorm_overview_16 = obj;
            lv_obj_set_pos(obj, 71, 58);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xffee86b5), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "时间:");
        }
        {
            // ui_lable_dorm_overview_17
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_dorm_overview_17 = obj;
            lv_obj_set_pos(obj, 55, 81);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xfffce686), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "状态:空闲");
        }
    }
    
    tick_screen_dorm_monitor();
}

void tick_screen_dorm_monitor() {
    void *flowState = getFlowState(0, 27);
    (void)flowState;
}

void create_screen_dorm_monitor_devices() {
    void *flowState = getFlowState(0, 28);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.dorm_monitor_devices = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_list_dorm_overview_1
            lv_obj_t *obj = lv_list_create(parent_obj);
            objects.ui_list_dorm_overview_1 = obj;
            lv_obj_set_pos(obj, 106, 1);
            lv_obj_set_size(obj, 213, 238);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff6cdcff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_back_21
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_21 = obj;
            lv_obj_set_pos(obj, 10, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_dorm_monitor_devices_ui_back_21, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_dorm_overview_5
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_dorm_overview_5 = obj;
            lv_obj_set_pos(obj, 34, 164);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff7eff41), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_lable_dorm_overview_12
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_dorm_overview_12 = obj;
            lv_obj_set_pos(obj, 14, 84);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "刷新");
        }
        {
            // ui_btn_dorm_overview_4
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_dorm_overview_4 = obj;
            lv_obj_set_pos(obj, 64, 54);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_add_event_cb(obj, event_handler_cb_dorm_monitor_devices_ui_btn_dorm_overview_4, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff7eff41), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_dorm_overview_3
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_dorm_overview_3 = obj;
            lv_obj_set_pos(obj, 15, 54);
            lv_obj_set_size(obj, 30, 30);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff7eff41), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_lable_dorm_overview_18
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_dorm_overview_18 = obj;
            lv_obj_set_pos(obj, 63, 84);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "发现");
        }
        {
            // ui_panel_dorm_overview_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.ui_panel_dorm_overview_1 = obj;
            lv_obj_set_pos(obj, 106, 0);
            lv_obj_set_size(obj, 214, 240);
            lv_obj_add_event_cb(obj, event_handler_cb_dorm_monitor_devices_ui_panel_dorm_overview_1, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // ui_btn_dorm_overview_8
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.ui_btn_dorm_overview_8 = obj;
                    lv_obj_set_pos(obj, 147, 68);
                    lv_obj_set_size(obj, 20, 20);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xff7eff41), LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    // ui_btn_dorm_overview_9
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.ui_btn_dorm_overview_9 = obj;
                    lv_obj_set_pos(obj, 17, 68);
                    lv_obj_set_size(obj, 20, 20);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xff7eff41), LV_PART_MAIN | LV_STATE_PRESSED);
                }
                {
                    // ui_lable_dorm_overview_21
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_21 = obj;
                    lv_obj_set_pos(obj, -15, -14);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "设备信息:\nFF:FF:FF:FF:FF:FF\n快捷键:0");
                }
                {
                    // ui_slider_dorm_overview_1
                    lv_obj_t *obj = lv_slider_create(parent_obj);
                    objects.ui_slider_dorm_overview_1 = obj;
                    lv_obj_set_pos(obj, 47, 73);
                    lv_obj_set_size(obj, 90, 10);
                    lv_slider_set_range(obj, 0, 255);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff4aff20), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff40fff9), LV_PART_INDICATOR | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
                }
                {
                    // ui_lable_dorm_overview_22
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_22 = obj;
                    lv_obj_set_pos(obj, -15, 43);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "设置快捷键");
                }
                {
                    // ui_lable_dorm_overview_23
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.ui_lable_dorm_overview_23 = obj;
                    lv_obj_set_pos(obj, 115, 24);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "删除");
                }
                {
                    // ui_btn_dorm_overview_10
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.ui_btn_dorm_overview_10 = obj;
                    lv_obj_set_pos(obj, 147, 23);
                    lv_obj_set_size(obj, 20, 20);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff0000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(0xff7eff41), LV_PART_MAIN | LV_STATE_PRESSED);
                }
            }
        }
    }
    
    tick_screen_dorm_monitor_devices();
}

void tick_screen_dorm_monitor_devices() {
    void *flowState = getFlowState(0, 28);
    (void)flowState;
}

void create_screen_dorm_monitor_devices_add() {
    void *flowState = getFlowState(0, 29);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.dorm_monitor_devices_add = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_24
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_24 = obj;
            lv_obj_set_pos(obj, 10, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_dorm_monitor_devices_add_ui_back_24, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_list_dorm_overview_2
            lv_obj_t *obj = lv_list_create(parent_obj);
            objects.ui_list_dorm_overview_2 = obj;
            lv_obj_set_pos(obj, 106, 1);
            lv_obj_set_size(obj, 213, 238);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff6cdcff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // ui_lable_dorm_overview_19
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_dorm_overview_19 = obj;
            lv_obj_set_pos(obj, 11, 101);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "监听中");
        }
        {
            lv_obj_t *obj = lv_spinner_create(parent_obj, 1000, 60);
            lv_obj_set_pos(obj, 60, 100);
            lv_obj_set_size(obj, 18, 18);
            lv_obj_set_style_arc_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_width(obj, 5, LV_PART_INDICATOR | LV_STATE_DEFAULT);
        }
        {
            // ui_switch_dorm_overview_2
            lv_obj_t *obj = lv_switch_create(parent_obj);
            objects.ui_switch_dorm_overview_2 = obj;
            lv_obj_set_pos(obj, 30, 49);
            lv_obj_set_size(obj, 55, 26);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff41d5ec), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff41ec72), LV_PART_INDICATOR | LV_STATE_CHECKED);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_INDICATOR | LV_STATE_CHECKED);
        }
        {
            // ui_lable_dorm_overview_20
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.ui_lable_dorm_overview_20 = obj;
            lv_obj_set_pos(obj, 25, 75);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_si_yuan_16, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "自动发现");
        }
    }
    
    tick_screen_dorm_monitor_devices_add();
}

void tick_screen_dorm_monitor_devices_add() {
    void *flowState = getFlowState(0, 29);
    (void)flowState;
}

void create_screen_dorm_monitor_more() {
    void *flowState = getFlowState(0, 30);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.dorm_monitor_more = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // ui_back_23
            lv_obj_t *obj = lv_img_create(parent_obj);
            objects.ui_back_23 = obj;
            lv_obj_set_pos(obj, 10, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_img_set_src(obj, &img_ctrl_back);
            lv_obj_add_event_cb(obj, event_handler_cb_dorm_monitor_more_ui_back_23, LV_EVENT_ALL, flowState);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff33f076), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_dorm_overview_6
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_dorm_overview_6 = obj;
            lv_obj_set_pos(obj, 23, 85);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
        {
            // ui_btn_dorm_overview_7
            lv_obj_t *obj = lv_btn_create(parent_obj);
            objects.ui_btn_dorm_overview_7 = obj;
            lv_obj_set_pos(obj, 23, 159);
            lv_obj_set_size(obj, 50, 50);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4dcaff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_x(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_ofs_y(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_shadow_spread(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffff2828), LV_PART_MAIN | LV_STATE_PRESSED);
        }
    }
    
    tick_screen_dorm_monitor_more();
}

void tick_screen_dorm_monitor_more() {
    void *flowState = getFlowState(0, 30);
    (void)flowState;
}


static const char *screen_names[] = { "Main", "Main_tileview_1_0", "communication_tools", "communication_tools_uart", "communication_tools_espnow", "communication_tools_espnow_setting", "album", "system_monitor", "setting", "setting_wifi_manager", "setting_wifi_manager_connect", "setting_wifi_manager_ap", "setting_system_resources", "setting_settings_onenet", "control_panel", "control_panel_tank", "control_panel_car", "control_panel_setting", "device_control", "device_control_auto_clicker", "device_control_script_controller", "device_control_spin", "animation", "animation_test_1", "animation_test_set_1", "animation_test_2", "animation_test_set_2", "dorm_monitor", "dorm_monitor_devices", "dorm_monitor_devices_add", "dorm_monitor_more" };
static const char *object_names[] = { "main", "main_tileview_1_0", "communication_tools", "communication_tools_uart", "communication_tools_espnow", "communication_tools_espnow_setting", "album", "system_monitor", "setting", "setting_wifi_manager", "setting_wifi_manager_connect", "setting_wifi_manager_ap", "setting_system_resources", "setting_settings_onenet", "control_panel", "control_panel_tank", "control_panel_car", "control_panel_setting", "device_control", "device_control_auto_clicker", "device_control_script_controller", "device_control_spin", "animation", "animation_test_1", "animation_test_set_1", "animation_test_2", "animation_test_set_2", "dorm_monitor", "dorm_monitor_devices", "dorm_monitor_devices_add", "dorm_monitor_more", "obj0", "obj1", "obj2", "obj3", "ui_icon_app_setting", "ui_icon_debug_toolbox", "ui_icon_input_device_tools_1", "ui_icon_input_device_tools", "ui_back_2", "ui_icon_debug_toolbox_1", "ui_icon_debug_toolbox_2", "ui_back_26", "ui_monitor_button_5", "ui_monitor_textarea_3", "ui_monitor_button_6", "ui_monitor_textarea_4", "ui_monitor_button_7", "ui_monitor_button_8", "ui_back_25", "ui_back_27", "ui_monitor_button_9", "ui_monitor_button_3", "ui_monitor_textarea_1", "ui_monitor_button_4", "ui_monitor_textarea_2", "ui_monitor_button_1", "ui_monitor_button_2", "ui_monitor_checkbox_4", "ui_monitor_checkbox_5", "ui_monitor_checkbox_6", "ui_monitor_checkbox_7", "ui_monitor_checkbox_8", "ui_back_28", "ui_back", "ui_back_1", "ui_back_3", "obj4", "obj5", "obj6", "ui_back_4", "ui_btn_wifi_manager_1", "ui_btn_wifi_manager_2", "ui_back_29", "ui_back_30", "ui_back_7", "ui_back_13", "obj7", "obj8", "ui_back_31", "ui_back_5", "ui_wk_back_data", "ui_test_tarea_2", "ui_test_tarea_3", "ui_test_tarea_1", "ui_test_tarea_4", "ui_back_6", "ui_back_8", "ui_icon_script_mouse_keyboard", "ui_icon_script_controller", "ui_icon_script_mouse_keyboard_1", "ui_back_9", "ui_text_area_mouse_keyboard_time", "ui_text_area_mouse_keyboard_key", "obj9", "ui_back_10", "ui_back_11", "ui_back_12", "obj10", "obj11", "ui_back_14", "ui_back_15", "ui_back_16", "ui_back_17", "ui_back_18", "ui_back_19", "ui_back_20", "obj12", "ui_back_22", "ui_back_21", "ui_btn_dorm_overview_4", "ui_panel_dorm_overview_1", "ui_back_24", "ui_back_23", "ui_main_bigimg", "obj13", "ui_label_main_1", "ui_label_main_2", "ui_text_topbar", "ui_lable_dian_liang", "ui_img_wifi", "ui_container_home_screen", "ui_container_1", "ui_monitor_label_3", "ui_monitor_btn_label_5", "ui_monitor_label_4", "ui_monitor_btn_label_6", "ui_monitor_btn_label_7", "ui_monitor_btn_label_8", "ui_monitor_keboard_2", "ui_monitor_checkbox_1", "ui_monitor_checkbox_2", "ui_monitor_checkbox_3", "ui_monitor_label_1", "ui_monitor_img_1", "ui_monitor_btn_label_9", "ui_monitor_btn_label_3", "ui_monitor_label_2", "ui_monitor_btn_label_4", "ui_monitor_btn_label_1", "ui_monitor_btn_label_2", "ui_monitor_ck_label_4", "ui_monitor_ck_label_5", "ui_monitor_ck_label_6", "ui_monitor_ck_label_7", "ui_monitor_ck_label_8", "ui_monitor_keboard_1", "ui_monitor_label_5", "ui_arction_con", "obj14", "obj15", "obj16", "obj17", "obj18", "lv_lable_system_monitor_1", "lv_lable_system_monitor_2", "lv_lable_system_monitor_3", "lv_lable_system_monitor_4", "lv_lable_system_monitor_5", "lv_lable_system_monitor_6", "lv_lable_system_monitor_7", "ui_change_touch", "ui_label_wifi_manager_1", "ui_label_wifi_manager_2", "ui_label_wifi_manager_3", "ui_switch_wifi_manager_1", "ui_label_wifi_manager_4", "ui_switch_wifi_manager_2", "ui_label_wifi_manager_5", "ui_wifi_manager_lable_1", "ui_slider_device_temp", "ui_label_device_temp_value", "ui_label_device_temp", "ui_slider_device_humi", "ui_label_device_humi_value", "ui_label_device_humi", "ui_slider_device_gas", "ui_label_device_gas_value", "ui_label_device_gas", "ui_switch_device_human", "ui_label_device_human", "ui_switch_device_open", "ui_label_device_open", "ui_switch_device_light", "ui_label_device_light", "ui_button_device_refresh", "ui_label_device_refresh", "ui_label_device_gas_1", "ui_label_device_time_1", "ui_slider_tank_1", "ui_slider_tank_2", "ui_btn_tank_1", "ui_btn_tank_2", "ui_label_tank_1", "ui_label_tank_2", "ui_btn_tank_3", "ui_label_tank_3", "ui_ys_function_1", "ui_ys_function_3", "ui_ys_function_2", "ui_ys_up", "ui_ys_down", "ui_ys_left", "ui_ys_right", "ui_ys_function_4", "ui_ys_function_5", "ui_lable_wukong1", "ui_lable_wukong1_1", "ui_lable_wukong1_2", "ui_lable_wukong1_3", "ui_lable_wukong1_4", "ui_____________", "ui_keyboard_wu_kong", "ui_switch_device_control_2", "ui_switch_device_control_5", "ui_switch_device_control_3", "ui_switch_device_control_1", "ui_switch_device_control_4", "ui_btn_auto_clicker_1", "ui_btn_auto_clicker_2", "ui_btn_auto_clicker_3", "ui_btn_auto_clicker_4", "ui_btn_auto_clicker_5", "ui_label_auto_clicker_1", "ui_btn_auto_clicker_6", "ui_cheakbox_mouse_keyboard_1", "ui_cheakbox_mouse_keyboard_right", "ui_cheakbox_mouse_keyboard_left", "ui_keboard_mouse_keyboard", "ui_lable_mouse_keyboard_tip", "ui_btn_device_spin_1", "ui_btn_device_spin_2", "ui_slider_device_spin_1", "ui_btn_device_spin_3", "ui_btn_device_spin_4", "ui_labe_device_spin_1", "ui_btn_device_spin_5", "ui_btn_device_spin_6", "ui_slider_device_spin_2", "ui_labe_device_spin_2", "ui_btn_device_spin_7", "ui_btn_device_spin_8", "ui_slider_device_spin_3", "ui_labe_device_spin_3", "ui_btn_device_spin_9", "ui_btn_device_spin_10", "ui_slider_device_spin_4", "ui_labe_device_spin_4", "ui_btn_device_spin_11", "ui_checkbox_device_spin_1", "ui_switch_device_spin_1", "ui_animation_img_1", "ui_animation_img_3", "ui_silder_animation_test1_1", "ui_btn_animation_test1_jian_1", "ui_btn_animation_test1_jia_1", "ui_lable_animation_test1_1", "ui_silder_animation_test1_2", "ui_btn_animation_test1_jian_2", "ui_btn_animation_test1_jia_2", "ui_lable_animation_test1_2", "ui_animation_img_2", "ui_silder_animation_test2_3", "ui_btn_animation_test2_jian_3", "ui_btn_animation_test2_jia_3", "ui_labe_animation_test2_3", "ui_container_dorm_overview_1", "ui_lable_dorm_overview_2", "ui_switch_dorm_overview_1", "ui_lable_dorm_overview_7", "ui_lable_dorm_overview_10", "obj19", "ui_lable_dorm_overview_13", "ui_lable_dorm_overview_5", "ui_lable_dorm_overview_6", "ui_lable_dorm_overview_8", "ui_lable_dorm_overview_15", "obj20", "ui_lable_dorm_overview_14", "ui_lable_dorm_overview_3", "ui_lable_dorm_overview_4", "ui_lable_dorm_overview_9", "obj21", "ui_lable_dorm_overview_1", "ui_btn_dorm_overview_1", "ui_btn_dorm_overview_2", "ui_lable_dorm_overview_16", "ui_lable_dorm_overview_17", "ui_list_dorm_overview_1", "ui_btn_dorm_overview_5", "ui_lable_dorm_overview_12", "ui_btn_dorm_overview_3", "ui_lable_dorm_overview_18", "ui_btn_dorm_overview_8", "ui_btn_dorm_overview_9", "ui_lable_dorm_overview_21", "ui_slider_dorm_overview_1", "ui_lable_dorm_overview_22", "ui_lable_dorm_overview_23", "ui_btn_dorm_overview_10", "ui_list_dorm_overview_2", "ui_lable_dorm_overview_19", "ui_switch_dorm_overview_2", "ui_lable_dorm_overview_20", "ui_btn_dorm_overview_6", "ui_btn_dorm_overview_7" };


typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
    tick_screen_main_tileview_1_0,
    tick_screen_communication_tools,
    tick_screen_communication_tools_uart,
    tick_screen_communication_tools_espnow,
    tick_screen_communication_tools_espnow_setting,
    tick_screen_album,
    tick_screen_system_monitor,
    tick_screen_setting,
    tick_screen_setting_wifi_manager,
    tick_screen_setting_wifi_manager_connect,
    tick_screen_setting_wifi_manager_ap,
    tick_screen_setting_system_resources,
    tick_screen_setting_settings_onenet,
    tick_screen_control_panel,
    tick_screen_control_panel_tank,
    tick_screen_control_panel_car,
    tick_screen_control_panel_setting,
    tick_screen_device_control,
    tick_screen_device_control_auto_clicker,
    tick_screen_device_control_script_controller,
    tick_screen_device_control_spin,
    tick_screen_animation,
    tick_screen_animation_test_1,
    tick_screen_animation_test_set_1,
    tick_screen_animation_test_2,
    tick_screen_animation_test_set_2,
    tick_screen_dorm_monitor,
    tick_screen_dorm_monitor_devices,
    tick_screen_dorm_monitor_devices_add,
    tick_screen_dorm_monitor_more,
};
void tick_screen(int screen_index) {
    tick_screen_funcs[screen_index]();
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen_funcs[screenId - 1]();
}

void create_screens() {
    eez_flow_init_screen_names(screen_names, sizeof(screen_names) / sizeof(const char *));
    eez_flow_init_object_names(object_names, sizeof(object_names) / sizeof(const char *));
    
    lv_disp_t *dispp = lv_disp_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), false, LV_FONT_DEFAULT);
    lv_disp_set_theme(dispp, theme);
    
    create_screen_main();
    create_screen_main_tileview_1_0();
    create_screen_communication_tools();
    create_screen_communication_tools_uart();
    create_screen_communication_tools_espnow();
    create_screen_communication_tools_espnow_setting();
    create_screen_album();
    create_screen_system_monitor();
    create_screen_setting();
    create_screen_setting_wifi_manager();
    create_screen_setting_wifi_manager_connect();
    create_screen_setting_wifi_manager_ap();
    create_screen_setting_system_resources();
    create_screen_setting_settings_onenet();
    create_screen_control_panel();
    create_screen_control_panel_tank();
    create_screen_control_panel_car();
    create_screen_control_panel_setting();
    create_screen_device_control();
    create_screen_device_control_auto_clicker();
    create_screen_device_control_script_controller();
    create_screen_device_control_spin();
    create_screen_animation();
    create_screen_animation_test_1();
    create_screen_animation_test_set_1();
    create_screen_animation_test_2();
    create_screen_animation_test_set_2();
    create_screen_dorm_monitor();
    create_screen_dorm_monitor_devices();
    create_screen_dorm_monitor_devices_add();
    create_screen_dorm_monitor_more();
}
