#ifndef EEZ_LVGL_UI_IMAGES_H
#define EEZ_LVGL_UI_IMAGES_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const lv_img_dsc_t img_bg_nahida;
extern const lv_img_dsc_t img_icon_mc;
extern const lv_img_dsc_t img_icon_taptap;
extern const lv_img_dsc_t img_icon_app_animastion;
extern const lv_img_dsc_t img_icon_dmkj;
extern const lv_img_dsc_t img_icon_jmc;
extern const lv_img_dsc_t img_icon_teerl;
extern const lv_img_dsc_t img_icon_vin;
extern const lv_img_dsc_t img_icon_wx;
extern const lv_img_dsc_t img_icon_yuanshen;
extern const lv_img_dsc_t img_bg_yunyun;
extern const lv_img_dsc_t img_icon_hei_shen_hua;
extern const lv_img_dsc_t img_status_battery;
extern const lv_img_dsc_t img_ctrl_back;
extern const lv_img_dsc_t img_img_xing_xing_1;
extern const lv_img_dsc_t img_img_yun_yun;
extern const lv_img_dsc_t img_img_start_2;
extern const lv_img_dsc_t img_icon_app_debug_toolbox;
extern const lv_img_dsc_t img_icon_wifi_setting;
extern const lv_img_dsc_t img_ctrl_home;
extern const lv_img_dsc_t img_img_gpio;
extern const lv_img_dsc_t img_status_wifi;
extern const lv_img_dsc_t img_icon_app_setting;
extern const lv_img_dsc_t img_icon_app_script_controller;
extern const lv_img_dsc_t img_icon_app_mouse_keyboard;
extern const lv_img_dsc_t img_icon_app_input_device_tools;
extern const lv_img_dsc_t img_icon_app_spin;
extern const lv_img_dsc_t img_ctrl_more;
extern const lv_img_dsc_t img_icon_app_animation_1;
extern const lv_img_dsc_t img_icon_app_animation_2;
extern const lv_img_dsc_t img_img_jv_xing_8080;
extern const lv_img_dsc_t img_icon_mqtt_device;
extern const lv_img_dsc_t img_img_line_bg;
extern const lv_img_dsc_t img_img_illuminance_01;
extern const lv_img_dsc_t img_img_illuminance_02;
extern const lv_img_dsc_t img_img_temperature;
extern const lv_img_dsc_t img_img_humidity;
extern const lv_img_dsc_t img_icon_app_dorm;
extern const lv_img_dsc_t img_icon_app_monitor;
extern const lv_img_dsc_t img_icon_app_control;
extern const lv_img_dsc_t img_icon_app_album;
extern const lv_img_dsc_t img_status_on_30x30;
extern const lv_img_dsc_t img_status_off_30x30;

#ifndef EXT_IMG_DESC_T
#define EXT_IMG_DESC_T
typedef struct _ext_img_desc_t {
    const char *name;
    const lv_img_dsc_t *img_dsc;
} ext_img_desc_t;
#endif

extern const ext_img_desc_t images[43];


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_IMAGES_H*/