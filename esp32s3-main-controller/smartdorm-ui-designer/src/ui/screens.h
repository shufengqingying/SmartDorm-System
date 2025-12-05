#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *debug_toolbox;
    lv_obj_t *screen_yuan_sheng;
    lv_obj_t *system_monitor;
    lv_obj_t *setting;
    lv_obj_t *setting_wifi_set;
    lv_obj_t *setting_gpio;
    lv_obj_t *mqtt_device;
    lv_obj_t *wu_kong;
    lv_obj_t *wu_kong_setting;
    lv_obj_t *input;
    lv_obj_t *input_mouse_keyboard;
    lv_obj_t *input_script_controller;
    lv_obj_t *input_spin;
    lv_obj_t *animation;
    lv_obj_t *animation_test_1;
    lv_obj_t *animation_test_set_1;
    lv_obj_t *animation_test_2;
    lv_obj_t *animation_test_set_2;
    lv_obj_t *dorm_overview;
    lv_obj_t *dorm_overview_devices;
    lv_obj_t *dorm_overview_more;
    lv_obj_t *obj0;
    lv_obj_t *obj1;
    lv_obj_t *obj2;
    lv_obj_t *obj3;
    lv_obj_t *ui_icon_app_setting;
    lv_obj_t *ui_icon_debug_toolbox;
    lv_obj_t *ui_icon_input_device_tools;
    lv_obj_t *ui_icon_input_device_tools_1;
    lv_obj_t *ui_uart_textarea;
    lv_obj_t *ui_uart_oututsent;
    lv_obj_t *ui_uart_outputclear;
    lv_obj_t *ui_uart_inputclear;
    lv_obj_t *ui_uart_screen_return;
    lv_obj_t *ui_back;
    lv_obj_t *ui_back_1;
    lv_obj_t *ui_back_3;
    lv_obj_t *obj4;
    lv_obj_t *obj5;
    lv_obj_t *obj6;
    lv_obj_t *ui_back_4;
    lv_obj_t *ui_back_7;
    lv_obj_t *ui_back_13;
    lv_obj_t *ui_back_5;
    lv_obj_t *ui_wk_back_data;
    lv_obj_t *ui_test_tarea_2;
    lv_obj_t *ui_test_tarea_3;
    lv_obj_t *ui_test_tarea_1;
    lv_obj_t *ui_test_tarea_4;
    lv_obj_t *ui_back_6;
    lv_obj_t *ui_back_8;
    lv_obj_t *ui_icon_script_mouse_keyboard;
    lv_obj_t *ui_icon_script_controller;
    lv_obj_t *ui_icon_script_mouse_keyboard_1;
    lv_obj_t *ui_back_9;
    lv_obj_t *ui_text_area_mouse_keyboard_time;
    lv_obj_t *ui_text_area_mouse_keyboard_key;
    lv_obj_t *obj7;
    lv_obj_t *ui_back_10;
    lv_obj_t *ui_back_11;
    lv_obj_t *ui_back_12;
    lv_obj_t *obj8;
    lv_obj_t *obj9;
    lv_obj_t *ui_back_14;
    lv_obj_t *ui_back_15;
    lv_obj_t *ui_back_16;
    lv_obj_t *ui_back_17;
    lv_obj_t *ui_back_18;
    lv_obj_t *ui_back_19;
    lv_obj_t *ui_back_20;
    lv_obj_t *obj10;
    lv_obj_t *ui_back_22;
    lv_obj_t *ui_back_21;
    lv_obj_t *ui_back_23;
    lv_obj_t *ui_main_bigimg;
    lv_obj_t *ui_text_topbar;
    lv_obj_t *ui_lable_dian_liang;
    lv_obj_t *ui_img_wifi;
    lv_obj_t *obj11;
    lv_obj_t *ui_screen_bg_;
    lv_obj_t *ui_uart_textlable;
    lv_obj_t *obj12;
    lv_obj_t *obj13;
    lv_obj_t *obj14;
    lv_obj_t *obj15;
    lv_obj_t *ui_uart_udp_switch;
    lv_obj_t *ui_message_add_n;
    lv_obj_t *ui_uart_keboard;
    lv_obj_t *ui_uart_udp_switch_1;
    lv_obj_t *ui_switch_guang_bo;
    lv_obj_t *ui_arction_con;
    lv_obj_t *obj16;
    lv_obj_t *obj17;
    lv_obj_t *obj18;
    lv_obj_t *obj19;
    lv_obj_t *obj20;
    lv_obj_t *lv_lable_system_monitor_1;
    lv_obj_t *lv_lable_system_monitor_2;
    lv_obj_t *lv_lable_system_monitor_3;
    lv_obj_t *lv_lable_system_monitor_4;
    lv_obj_t *lv_lable_system_monitor_5;
    lv_obj_t *lv_lable_system_monitor_6;
    lv_obj_t *lv_lable_system_monitor_7;
    lv_obj_t *obj21;
    lv_obj_t *obj22;
    lv_obj_t *ui_slider_device_temp;
    lv_obj_t *ui_label_device_temp_value;
    lv_obj_t *ui_label_device_temp;
    lv_obj_t *ui_slider_device_humi;
    lv_obj_t *ui_label_device_humi_value;
    lv_obj_t *ui_label_device_humi;
    lv_obj_t *ui_slider_device_gas;
    lv_obj_t *ui_label_device_gas_value;
    lv_obj_t *ui_label_device_gas;
    lv_obj_t *ui_switch_device_human;
    lv_obj_t *ui_label_device_human;
    lv_obj_t *ui_switch_device_open;
    lv_obj_t *ui_label_device_open;
    lv_obj_t *ui_switch_device_light;
    lv_obj_t *ui_label_device_light;
    lv_obj_t *ui_button_device_refresh;
    lv_obj_t *ui_label_device_refresh;
    lv_obj_t *ui_label_device_gas_1;
    lv_obj_t *ui_label_device_time_1;
    lv_obj_t *ui_ys_function_1;
    lv_obj_t *ui_ys_function_3;
    lv_obj_t *ui_ys_function_2;
    lv_obj_t *ui_ys_up;
    lv_obj_t *ui_change_touch;
    lv_obj_t *ui_ys_down;
    lv_obj_t *ui_ys_left;
    lv_obj_t *ui_ys_right;
    lv_obj_t *ui_ys_function_4;
    lv_obj_t *ui_ys_function_5;
    lv_obj_t *ui_lable_wukong1;
    lv_obj_t *ui_lable_wukong1_1;
    lv_obj_t *ui_lable_wukong1_2;
    lv_obj_t *ui_lable_wukong1_3;
    lv_obj_t *ui_lable_wukong1_4;
    lv_obj_t *ui_____________;
    lv_obj_t *ui_keyboard_wu_kong;
    lv_obj_t *ui_btn_mouse_keyboard_up;
    lv_obj_t *ui_btn_mouse_keyboard_down;
    lv_obj_t *ui_btn_mouse_keyboard_left;
    lv_obj_t *ui_btn_mouse_keyboard_right;
    lv_obj_t *ui_cheakbox_mouse_keyboard_left;
    lv_obj_t *ui_cheakbox_mouse_keyboard_right;
    lv_obj_t *ui_btn_mouse_keyboard_start;
    lv_obj_t *ui_btn_mouse_keyboard_end;
    lv_obj_t *ui_keboard_mouse_keyboard;
    lv_obj_t *ui_lable_mouse_keyboard_tip;
    lv_obj_t *ui_silder_mouse_spin_speed;
    lv_obj_t *ui_btn_mouse_spin_start;
    lv_obj_t *ui_btn_mouse_spin_end;
    lv_obj_t *ui_btn_mouse_spin_jian;
    lv_obj_t *ui_btn_mouse_spin_jia;
    lv_obj_t *ui_labe_mouse_spin_speed;
    lv_obj_t *ui_animation_img_1;
    lv_obj_t *ui_animation_img_3;
    lv_obj_t *ui_silder_animation_test1_1;
    lv_obj_t *ui_btn_animation_test1_jian_1;
    lv_obj_t *ui_btn_animation_test1_jia_1;
    lv_obj_t *ui_lable_animation_test1_1;
    lv_obj_t *ui_silder_animation_test1_2;
    lv_obj_t *ui_btn_animation_test1_jian_2;
    lv_obj_t *ui_btn_animation_test1_jia_2;
    lv_obj_t *ui_lable_animation_test1_2;
    lv_obj_t *ui_animation_img_2;
    lv_obj_t *ui_silder_animation_test2_3;
    lv_obj_t *ui_btn_animation_test2_jian_3;
    lv_obj_t *ui_btn_animation_test2_jia_3;
    lv_obj_t *ui_labe_animation_test2_3;
    lv_obj_t *obj23;
    lv_obj_t *ui_lable_dorm_overview_2;
    lv_obj_t *ui_switch_dorm_overview_1;
    lv_obj_t *ui_lable_dorm_overview_7;
    lv_obj_t *ui_lable_dorm_overview_10;
    lv_obj_t *obj24;
    lv_obj_t *ui_lable_dorm_overview_13;
    lv_obj_t *ui_lable_dorm_overview_5;
    lv_obj_t *ui_lable_dorm_overview_6;
    lv_obj_t *ui_lable_dorm_overview_8;
    lv_obj_t *obj25;
    lv_obj_t *ui_lable_dorm_overview_14;
    lv_obj_t *ui_lable_dorm_overview_3;
    lv_obj_t *ui_lable_dorm_overview_4;
    lv_obj_t *ui_lable_dorm_overview_9;
    lv_obj_t *obj26;
    lv_obj_t *ui_lable_dorm_overview_1;
    lv_obj_t *ui_btn_dorm_overview_1;
    lv_obj_t *ui_btn_dorm_overview_2;
    lv_obj_t *ui_btn_dorm_overview_3;
    lv_obj_t *ui_lable_dorm_overview_12;
    lv_obj_t *ui_lable_dorm_overview_11;
} objects_t;

extern objects_t objects;

enum ScreensEnum {
    SCREEN_ID_MAIN = 1,
    SCREEN_ID_DEBUG_TOOLBOX = 2,
    SCREEN_ID_SCREEN_YUAN_SHENG = 3,
    SCREEN_ID_SYSTEM_MONITOR = 4,
    SCREEN_ID_SETTING = 5,
    SCREEN_ID_SETTING_WIFI_SET = 6,
    SCREEN_ID_SETTING_GPIO = 7,
    SCREEN_ID_MQTT_DEVICE = 8,
    SCREEN_ID_WU_KONG = 9,
    SCREEN_ID_WU_KONG_SETTING = 10,
    SCREEN_ID_INPUT = 11,
    SCREEN_ID_INPUT_MOUSE_KEYBOARD = 12,
    SCREEN_ID_INPUT_SCRIPT_CONTROLLER = 13,
    SCREEN_ID_INPUT_SPIN = 14,
    SCREEN_ID_ANIMATION = 15,
    SCREEN_ID_ANIMATION_TEST_1 = 16,
    SCREEN_ID_ANIMATION_TEST_SET_1 = 17,
    SCREEN_ID_ANIMATION_TEST_2 = 18,
    SCREEN_ID_ANIMATION_TEST_SET_2 = 19,
    SCREEN_ID_DORM_OVERVIEW = 20,
    SCREEN_ID_DORM_OVERVIEW_DEVICES = 21,
    SCREEN_ID_DORM_OVERVIEW_MORE = 22,
};

void create_screen_main();
void tick_screen_main();

void create_screen_debug_toolbox();
void tick_screen_debug_toolbox();

void create_screen_screen_yuan_sheng();
void tick_screen_screen_yuan_sheng();

void create_screen_system_monitor();
void tick_screen_system_monitor();

void create_screen_setting();
void tick_screen_setting();

void create_screen_setting_wifi_set();
void tick_screen_setting_wifi_set();

void create_screen_setting_gpio();
void tick_screen_setting_gpio();

void create_screen_mqtt_device();
void tick_screen_mqtt_device();

void create_screen_wu_kong();
void tick_screen_wu_kong();

void create_screen_wu_kong_setting();
void tick_screen_wu_kong_setting();

void create_screen_input();
void tick_screen_input();

void create_screen_input_mouse_keyboard();
void tick_screen_input_mouse_keyboard();

void create_screen_input_script_controller();
void tick_screen_input_script_controller();

void create_screen_input_spin();
void tick_screen_input_spin();

void create_screen_animation();
void tick_screen_animation();

void create_screen_animation_test_1();
void tick_screen_animation_test_1();

void create_screen_animation_test_set_1();
void tick_screen_animation_test_set_1();

void create_screen_animation_test_2();
void tick_screen_animation_test_2();

void create_screen_animation_test_set_2();
void tick_screen_animation_test_set_2();

void create_screen_dorm_overview();
void tick_screen_dorm_overview();

void create_screen_dorm_overview_devices();
void tick_screen_dorm_overview_devices();

void create_screen_dorm_overview_more();
void tick_screen_dorm_overview_more();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/