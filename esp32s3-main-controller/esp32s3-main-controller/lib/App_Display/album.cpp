#include "display.h"            // 显示模块聚合头文件

// 初始化
void album_init()
{
    lv_obj_set_scrollbar_mode(objects.ui_arction_con, LV_SCROLLBAR_MODE_OFF); // 隐藏滚动条

    // lv_obj_clear_flag(objects.ui_arction_con, LV_OBJ_FLAG_SCROLLABLE);        // 禁止滚动行为
}
// 循环
void album_loop()
{
}
