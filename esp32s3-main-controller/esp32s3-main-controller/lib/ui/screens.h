#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *main_tileview_1_0;
    lv_obj_t *communication_tools;
    lv_obj_t *communication_tools_uart;
    lv_obj_t *communication_tools_espnow;
    lv_obj_t *communication_tools_espnow_setting;
    lv_obj_t *album;
    lv_obj_t *system_monitor;
    lv_obj_t *setting;
    lv_obj_t *setting_wifi_manager;
    lv_obj_t *setting_wifi_manager_connect;
    lv_obj_t *setting_wifi_manager_ap;
    lv_obj_t *setting_system_resources;
    lv_obj_t *setting_settings_onenet;
    lv_obj_t *control_panel;
    lv_obj_t *control_panel_tank;
    lv_obj_t *control_panel_car;
    lv_obj_t *control_panel_setting;
    lv_obj_t *device_control;
    lv_obj_t *device_control_auto_clicker;
    lv_obj_t *device_control_script_controller;
    lv_obj_t *device_control_spin;
    lv_obj_t *animation;
    lv_obj_t *animation_test_1;
    lv_obj_t *animation_test_set_1;
    lv_obj_t *animation_test_2;
    lv_obj_t *animation_test_set_2;
    lv_obj_t *dorm_monitor;
    lv_obj_t *dorm_monitor_devices;
    lv_obj_t *dorm_monitor_devices_add;
    lv_obj_t *dorm_monitor_more;
    lv_obj_t *obj0;
    lv_obj_t *obj1;
    lv_obj_t *obj2;
    lv_obj_t *obj3;
    lv_obj_t *ui_icon_app_setting;
    lv_obj_t *ui_icon_debug_toolbox;
    lv_obj_t *ui_icon_input_device_tools_1;
    lv_obj_t *ui_icon_input_device_tools;
    lv_obj_t *ui_back_2;
    lv_obj_t *ui_icon_debug_toolbox_1;
    lv_obj_t *ui_icon_debug_toolbox_2;
    lv_obj_t *ui_back_26;
    lv_obj_t *ui_monitor_button_5;
    lv_obj_t *ui_monitor_textarea_3;
    lv_obj_t *ui_monitor_button_6;
    lv_obj_t *ui_monitor_textarea_4;
    lv_obj_t *ui_monitor_button_7;
    lv_obj_t *ui_monitor_button_8;
    lv_obj_t *ui_back_25;
    lv_obj_t *ui_back_27;
    lv_obj_t *ui_monitor_button_9;
    lv_obj_t *ui_monitor_button_3;
    lv_obj_t *ui_monitor_textarea_1;
    lv_obj_t *ui_monitor_button_4;
    lv_obj_t *ui_monitor_textarea_2;
    lv_obj_t *ui_monitor_button_1;
    lv_obj_t *ui_monitor_button_2;
    lv_obj_t *ui_monitor_checkbox_4;
    lv_obj_t *ui_monitor_checkbox_5;
    lv_obj_t *ui_monitor_checkbox_6;
    lv_obj_t *ui_monitor_checkbox_7;
    lv_obj_t *ui_monitor_checkbox_8;
    lv_obj_t *ui_back_28;
    lv_obj_t *ui_back;
    lv_obj_t *ui_back_1;
    lv_obj_t *ui_back_3;
    lv_obj_t *obj4;
    lv_obj_t *obj5;
    lv_obj_t *obj6;
    lv_obj_t *ui_back_4;
    lv_obj_t *ui_btn_wifi_manager_1;
    lv_obj_t *ui_btn_wifi_manager_2;
    lv_obj_t *ui_back_29;
    lv_obj_t *ui_back_30;
    lv_obj_t *ui_back_7;
    lv_obj_t *ui_back_13;
    lv_obj_t *obj7;
    lv_obj_t *obj8;
    lv_obj_t *ui_back_31;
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
    lv_obj_t *obj9;
    lv_obj_t *ui_back_10;
    lv_obj_t *ui_back_11;
    lv_obj_t *ui_back_12;
    lv_obj_t *obj10;
    lv_obj_t *obj11;
    lv_obj_t *ui_back_14;
    lv_obj_t *ui_back_15;
    lv_obj_t *ui_back_16;
    lv_obj_t *ui_back_17;
    lv_obj_t *ui_back_18;
    lv_obj_t *ui_back_19;
    lv_obj_t *ui_back_20;
    lv_obj_t *obj12;
    lv_obj_t *ui_back_22;
    lv_obj_t *ui_back_21;
    lv_obj_t *ui_btn_dorm_overview_4;
    lv_obj_t *ui_panel_dorm_overview_1;
    lv_obj_t *ui_back_24;
    lv_obj_t *ui_back_23;
    lv_obj_t *ui_main_bigimg;
    lv_obj_t *obj13;
    lv_obj_t *ui_label_main_1;
    lv_obj_t *ui_label_main_2;
    lv_obj_t *ui_text_topbar;
    lv_obj_t *ui_lable_dian_liang;
    lv_obj_t *ui_img_wifi;
    lv_obj_t *ui_container_home_screen;
    lv_obj_t *ui_container_1;
    lv_obj_t *ui_monitor_label_3;
    lv_obj_t *ui_monitor_btn_label_5;
    lv_obj_t *ui_monitor_label_4;
    lv_obj_t *ui_monitor_btn_label_6;
    lv_obj_t *ui_monitor_btn_label_7;
    lv_obj_t *ui_monitor_btn_label_8;
    lv_obj_t *ui_monitor_keboard_2;
    lv_obj_t *ui_monitor_checkbox_1;
    lv_obj_t *ui_monitor_checkbox_2;
    lv_obj_t *ui_monitor_checkbox_3;
    lv_obj_t *ui_monitor_label_1;
    lv_obj_t *ui_monitor_img_1;
    lv_obj_t *ui_monitor_btn_label_9;
    lv_obj_t *ui_monitor_btn_label_3;
    lv_obj_t *ui_monitor_label_2;
    lv_obj_t *ui_monitor_btn_label_4;
    lv_obj_t *ui_monitor_btn_label_1;
    lv_obj_t *ui_monitor_btn_label_2;
    lv_obj_t *ui_monitor_ck_label_4;
    lv_obj_t *ui_monitor_ck_label_5;
    lv_obj_t *ui_monitor_ck_label_6;
    lv_obj_t *ui_monitor_ck_label_7;
    lv_obj_t *ui_monitor_ck_label_8;
    lv_obj_t *ui_monitor_keboard_1;
    lv_obj_t *ui_monitor_label_5;
    lv_obj_t *ui_arction_con;
    lv_obj_t *obj14;
    lv_obj_t *obj15;
    lv_obj_t *obj16;
    lv_obj_t *obj17;
    lv_obj_t *obj18;
    lv_obj_t *lv_lable_system_monitor_1;
    lv_obj_t *lv_lable_system_monitor_2;
    lv_obj_t *lv_lable_system_monitor_3;
    lv_obj_t *lv_lable_system_monitor_4;
    lv_obj_t *lv_lable_system_monitor_5;
    lv_obj_t *lv_lable_system_monitor_6;
    lv_obj_t *lv_lable_system_monitor_7;
    lv_obj_t *ui_change_touch;
    lv_obj_t *ui_label_wifi_manager_1;
    lv_obj_t *ui_label_wifi_manager_2;
    lv_obj_t *ui_label_wifi_manager_3;
    lv_obj_t *ui_switch_wifi_manager_1;
    lv_obj_t *ui_label_wifi_manager_4;
    lv_obj_t *ui_switch_wifi_manager_2;
    lv_obj_t *ui_label_wifi_manager_5;
    lv_obj_t *ui_wifi_manager_lable_1;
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
    lv_obj_t *ui_slider_tank_1;
    lv_obj_t *ui_slider_tank_2;
    lv_obj_t *ui_btn_tank_1;
    lv_obj_t *ui_btn_tank_2;
    lv_obj_t *ui_label_tank_1;
    lv_obj_t *ui_label_tank_2;
    lv_obj_t *ui_btn_tank_3;
    lv_obj_t *ui_label_tank_3;
    lv_obj_t *ui_ys_function_1;
    lv_obj_t *ui_ys_function_3;
    lv_obj_t *ui_ys_function_2;
    lv_obj_t *ui_ys_up;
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
    lv_obj_t *ui_switch_device_control_2;
    lv_obj_t *ui_switch_device_control_5;
    lv_obj_t *ui_switch_device_control_3;
    lv_obj_t *ui_switch_device_control_1;
    lv_obj_t *ui_switch_device_control_4;
    lv_obj_t *ui_btn_auto_clicker_1;
    lv_obj_t *ui_btn_auto_clicker_2;
    lv_obj_t *ui_btn_auto_clicker_3;
    lv_obj_t *ui_btn_auto_clicker_4;
    lv_obj_t *ui_btn_auto_clicker_5;
    lv_obj_t *ui_label_auto_clicker_1;
    lv_obj_t *ui_btn_auto_clicker_6;
    lv_obj_t *ui_cheakbox_mouse_keyboard_1;
    lv_obj_t *ui_cheakbox_mouse_keyboard_right;
    lv_obj_t *ui_cheakbox_mouse_keyboard_left;
    lv_obj_t *ui_keboard_mouse_keyboard;
    lv_obj_t *ui_lable_mouse_keyboard_tip;
    lv_obj_t *ui_btn_device_spin_1;
    lv_obj_t *ui_btn_device_spin_2;
    lv_obj_t *ui_slider_device_spin_1;
    lv_obj_t *ui_btn_device_spin_3;
    lv_obj_t *ui_btn_device_spin_4;
    lv_obj_t *ui_labe_device_spin_1;
    lv_obj_t *ui_btn_device_spin_5;
    lv_obj_t *ui_btn_device_spin_6;
    lv_obj_t *ui_slider_device_spin_2;
    lv_obj_t *ui_labe_device_spin_2;
    lv_obj_t *ui_btn_device_spin_7;
    lv_obj_t *ui_btn_device_spin_8;
    lv_obj_t *ui_slider_device_spin_3;
    lv_obj_t *ui_labe_device_spin_3;
    lv_obj_t *ui_btn_device_spin_9;
    lv_obj_t *ui_btn_device_spin_10;
    lv_obj_t *ui_slider_device_spin_4;
    lv_obj_t *ui_labe_device_spin_4;
    lv_obj_t *ui_btn_device_spin_11;
    lv_obj_t *ui_checkbox_device_spin_1;
    lv_obj_t *ui_switch_device_spin_1;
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
    lv_obj_t *ui_container_dorm_overview_1;
    lv_obj_t *ui_lable_dorm_overview_2;
    lv_obj_t *ui_switch_dorm_overview_1;
    lv_obj_t *ui_lable_dorm_overview_7;
    lv_obj_t *ui_lable_dorm_overview_10;
    lv_obj_t *obj19;
    lv_obj_t *ui_lable_dorm_overview_13;
    lv_obj_t *ui_lable_dorm_overview_5;
    lv_obj_t *ui_lable_dorm_overview_6;
    lv_obj_t *ui_lable_dorm_overview_8;
    lv_obj_t *ui_lable_dorm_overview_15;
    lv_obj_t *obj20;
    lv_obj_t *ui_lable_dorm_overview_14;
    lv_obj_t *ui_lable_dorm_overview_3;
    lv_obj_t *ui_lable_dorm_overview_4;
    lv_obj_t *ui_lable_dorm_overview_9;
    lv_obj_t *obj21;
    lv_obj_t *ui_lable_dorm_overview_1;
    lv_obj_t *ui_btn_dorm_overview_1;
    lv_obj_t *ui_btn_dorm_overview_2;
    lv_obj_t *ui_lable_dorm_overview_16;
    lv_obj_t *ui_lable_dorm_overview_17;
    lv_obj_t *ui_list_dorm_overview_1;
    lv_obj_t *ui_btn_dorm_overview_5;
    lv_obj_t *ui_lable_dorm_overview_12;
    lv_obj_t *ui_btn_dorm_overview_3;
    lv_obj_t *ui_lable_dorm_overview_18;
    lv_obj_t *ui_btn_dorm_overview_8;
    lv_obj_t *ui_btn_dorm_overview_9;
    lv_obj_t *ui_lable_dorm_overview_21;
    lv_obj_t *ui_slider_dorm_overview_1;
    lv_obj_t *ui_lable_dorm_overview_22;
    lv_obj_t *ui_lable_dorm_overview_23;
    lv_obj_t *ui_btn_dorm_overview_10;
    lv_obj_t *ui_list_dorm_overview_2;
    lv_obj_t *ui_lable_dorm_overview_19;
    lv_obj_t *ui_switch_dorm_overview_2;
    lv_obj_t *ui_lable_dorm_overview_20;
    lv_obj_t *ui_btn_dorm_overview_6;
    lv_obj_t *ui_btn_dorm_overview_7;
} objects_t;

extern objects_t objects;

enum ScreensEnum {
    SCREEN_ID_MAIN = 1,
    SCREEN_ID_MAIN_TILEVIEW_1_0 = 2,
    SCREEN_ID_COMMUNICATION_TOOLS = 3,
    SCREEN_ID_COMMUNICATION_TOOLS_UART = 4,
    SCREEN_ID_COMMUNICATION_TOOLS_ESPNOW = 5,
    SCREEN_ID_COMMUNICATION_TOOLS_ESPNOW_SETTING = 6,
    SCREEN_ID_ALBUM = 7,
    SCREEN_ID_SYSTEM_MONITOR = 8,
    SCREEN_ID_SETTING = 9,
    SCREEN_ID_SETTING_WIFI_MANAGER = 10,
    SCREEN_ID_SETTING_WIFI_MANAGER_CONNECT = 11,
    SCREEN_ID_SETTING_WIFI_MANAGER_AP = 12,
    SCREEN_ID_SETTING_SYSTEM_RESOURCES = 13,
    SCREEN_ID_SETTING_SETTINGS_ONENET = 14,
    SCREEN_ID_CONTROL_PANEL = 15,
    SCREEN_ID_CONTROL_PANEL_TANK = 16,
    SCREEN_ID_CONTROL_PANEL_CAR = 17,
    SCREEN_ID_CONTROL_PANEL_SETTING = 18,
    SCREEN_ID_DEVICE_CONTROL = 19,
    SCREEN_ID_DEVICE_CONTROL_AUTO_CLICKER = 20,
    SCREEN_ID_DEVICE_CONTROL_SCRIPT_CONTROLLER = 21,
    SCREEN_ID_DEVICE_CONTROL_SPIN = 22,
    SCREEN_ID_ANIMATION = 23,
    SCREEN_ID_ANIMATION_TEST_1 = 24,
    SCREEN_ID_ANIMATION_TEST_SET_1 = 25,
    SCREEN_ID_ANIMATION_TEST_2 = 26,
    SCREEN_ID_ANIMATION_TEST_SET_2 = 27,
    SCREEN_ID_DORM_MONITOR = 28,
    SCREEN_ID_DORM_MONITOR_DEVICES = 29,
    SCREEN_ID_DORM_MONITOR_DEVICES_ADD = 30,
    SCREEN_ID_DORM_MONITOR_MORE = 31,
};

void create_screen_main();
void tick_screen_main();

void create_screen_main_tileview_1_0();
void tick_screen_main_tileview_1_0();

void create_screen_communication_tools();
void tick_screen_communication_tools();

void create_screen_communication_tools_uart();
void tick_screen_communication_tools_uart();

void create_screen_communication_tools_espnow();
void tick_screen_communication_tools_espnow();

void create_screen_communication_tools_espnow_setting();
void tick_screen_communication_tools_espnow_setting();

void create_screen_album();
void tick_screen_album();

void create_screen_system_monitor();
void tick_screen_system_monitor();

void create_screen_setting();
void tick_screen_setting();

void create_screen_setting_wifi_manager();
void tick_screen_setting_wifi_manager();

void create_screen_setting_wifi_manager_connect();
void tick_screen_setting_wifi_manager_connect();

void create_screen_setting_wifi_manager_ap();
void tick_screen_setting_wifi_manager_ap();

void create_screen_setting_system_resources();
void tick_screen_setting_system_resources();

void create_screen_setting_settings_onenet();
void tick_screen_setting_settings_onenet();

void create_screen_control_panel();
void tick_screen_control_panel();

void create_screen_control_panel_tank();
void tick_screen_control_panel_tank();

void create_screen_control_panel_car();
void tick_screen_control_panel_car();

void create_screen_control_panel_setting();
void tick_screen_control_panel_setting();

void create_screen_device_control();
void tick_screen_device_control();

void create_screen_device_control_auto_clicker();
void tick_screen_device_control_auto_clicker();

void create_screen_device_control_script_controller();
void tick_screen_device_control_script_controller();

void create_screen_device_control_spin();
void tick_screen_device_control_spin();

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

void create_screen_dorm_monitor();
void tick_screen_dorm_monitor();

void create_screen_dorm_monitor_devices();
void tick_screen_dorm_monitor_devices();

void create_screen_dorm_monitor_devices_add();
void tick_screen_dorm_monitor_devices_add();

void create_screen_dorm_monitor_more();
void tick_screen_dorm_monitor_more();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/