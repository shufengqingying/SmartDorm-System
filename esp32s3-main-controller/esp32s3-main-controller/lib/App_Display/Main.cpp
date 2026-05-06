#include "display.h"            // 显示模块聚合头文件

// 注意:
// 电量显示在system_monitor.cpp中实现和更新
// lv_label_set_text_fmt(objects.ui_lable_dian_liang, "%d", battery);

lv_obj_t *Main_tileview_1;
// 初始化
void Main_init()
{
    // 创建一个新的 TileView
    Main_tileview_1 = lv_tileview_create(lv_scr_act());

    // 设置 TileView 的背景透明
    lv_obj_set_style_bg_opa(Main_tileview_1, 0, LV_PART_MAIN);

    // lv_obj_clear_flag(Main_tileview_1, LV_OBJ_FLAG_SCROLLABLE);// 不可添加这句，否则屏幕划不动
    // 禁用 TileView 自身的滚动条显示
    lv_obj_set_scrollbar_mode(Main_tileview_1, LV_SCROLLBAR_MODE_OFF);

    // 添加第一个 tile 给 ui_container_home_screen 使用
    lv_obj_t *homeScreenTile = lv_tileview_add_tile(Main_tileview_1, 0, 0, LV_DIR_ALL); // (0,0)位置
    lv_obj_set_size(homeScreenTile, 320, 240);                                          // 设置大小
    lv_obj_set_style_bg_opa(homeScreenTile, 0, LV_PART_MAIN);                           // 背景透明

    // 将 ui_container_home_screen 的父对象设置为新创建的 tile
    lv_obj_set_parent(objects.ui_container_home_screen, homeScreenTile);
    lv_obj_set_pos(objects.ui_container_home_screen, 0, 0); // 重置位置

    // 添加第二个 tile 给 ui_container_1 使用
    lv_obj_t *containerTile = lv_tileview_add_tile(Main_tileview_1, 1, 0, LV_DIR_ALL); // (1,0)位置，右侧
    lv_obj_set_size(containerTile, 320, 240);                                          // 设置大小
    lv_obj_set_style_bg_opa(containerTile, 0, LV_PART_MAIN);                           // 背景透明

    // 将 ui_container_1 的父对象设置为新创建的 tile
    lv_obj_set_parent(objects.ui_container_1, containerTile);
    lv_obj_set_pos(objects.ui_container_1, 0, 0); // 重置位置
}

// 循环
void Main_loop()
{
}
