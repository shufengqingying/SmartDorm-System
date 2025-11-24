#include "LVGLBackendManager.h"


// 弹性物理参数
float stiffness = 200; // 弹性刚度,越大弹性越强
float damping = 10;    // 速度阻尼

// 安全的map函数实现
long safe_map(long x, long in_min, long in_max, long out_min, long out_max)
{
    // 防止除零错误
    if (in_max == in_min)
        return out_min;
    // 限制输入范围
    x = constrain(x, in_min, in_max);
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
// 弹性系数
void lv_event_cb_screen_animation_test_btn_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        stiffness += 5; // 减少速度
        int stiffness_d = stiffness;
        lv_slider_set_value(objects.ui_silder_animation_test1_1, stiffness, LV_ANIM_OFF);
        lv_label_set_text_fmt(objects.ui_lable_animation_test1_1, "弹性系数:%d", stiffness_d);
    }
}
void lv_event_cb_screen_animation_test_btn_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        stiffness -= 5; // 减少速度
        int stiffness_d = stiffness;
        lv_slider_set_value(objects.ui_silder_animation_test1_1, stiffness, LV_ANIM_OFF);
        lv_label_set_text_fmt(objects.ui_lable_animation_test1_1, "弹性系数:%d", stiffness_d);
    }
}
void lv_event_cb_screen_animation_test_slider_1(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        stiffness = lv_slider_get_value(objects.ui_silder_animation_test1_1);
        int stiffness_d = stiffness;
        lv_label_set_text_fmt(objects.ui_lable_animation_test1_1, "弹性系数:%d", stiffness_d);

        Serial.println("当前弹性系数: " + String(stiffness));
    }
}
// 阻尼系数
void lv_event_cb_screen_animation_test_btn_3(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        damping += 1;
        int damping_d = damping;
        lv_slider_set_value(objects.ui_silder_animation_test1_2, damping, LV_ANIM_OFF);
        lv_label_set_text_fmt(objects.ui_lable_animation_test1_2, "阻尼系数:%d", damping_d);
    }
}
void lv_event_cb_screen_animation_test_btn_4(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // lv_anim_path_overshoot;//动画效果

    // 放开时
    if (event_code == LV_EVENT_RELEASED)
    {
        if (damping > 1)
        {
            damping -= 1;
        }
        else if (damping <= 1 && damping > 0)
        {
            damping -= 0.1;
        }
        else if (damping <= 0)
        {
            damping = 0;
        }

        int damping_d = damping;
        lv_slider_set_value(objects.ui_silder_animation_test1_2, damping, LV_ANIM_OFF);
        lv_label_set_text_fmt(objects.ui_lable_animation_test1_2, "阻尼系数:%d", damping_d);
    }
}
void lv_event_cb_screen_animation_test_slider_2(lv_event_t *e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);

    // 放开时
    if (event_code == LV_EVENT_VALUE_CHANGED)
    {
        damping = lv_slider_get_value(objects.ui_silder_animation_test1_2);
        int damping_d = damping;
        lv_label_set_text_fmt(objects.ui_lable_animation_test1_2, "阻尼系数:%d", damping_d);

        Serial.println("当前阻尼系数: " + String(damping));
    }
}

void animation_touch1()
{
    /////////////////////////////////////////////////////////////////////////////////
    // 第一个弹性动画
    static float animPosX = 0, velocityX = 0;
    // x坐标插帧
    float targetX = point[0].x;
    float forceX = stiffness * (targetX - animPosX) - damping * velocityX;
    velocityX += forceX * 0.033f;
    animPosX += velocityX * 0.033f;
    // y坐标插帧
    static float animPosY = 0, velocityY = 0;
    float targetY = point[0].y;
    float forceY = stiffness * (targetY - animPosY) - damping * velocityY;
    velocityY += forceY * 0.033f;
    animPosY += velocityY * 0.033f;
    // 应用位置
    lv_obj_set_pos(objects.ui_animation_img_1, animPosX - 40, animPosY - 40);

    /////////////////////////////
    // 第二个弹性动画
    static float animPosX2 = 0, velocityX2 = 0;
    // x坐标插帧
    float targetX2 = point[1].x;
    float forceX2 = stiffness * (targetX2 - animPosX2) - damping * velocityX2;
    velocityX2 += forceX2 * 0.033f;
    animPosX2 += velocityX2 * 0.033f;
    // y坐标插帧
    static float animPosY2 = 0, velocityY2 = 0;
    float targetY2 = point[1].y;
    float forceY2 = stiffness * (targetY2 - animPosY2) - damping * velocityY2;
    velocityY2 += forceY2 * 0.033f;
    animPosY2 += velocityY2 * 0.033f;
    // 应用第二个组件位置
    lv_obj_set_pos(objects.ui_animation_img_3, animPosX2 - 40, animPosY2 - 40);

    /////////////////////////////////////////////////////////////////////////////////

    // 根据触摸面积调整组件大小
    if (point[0].area < 150 && point[0].area > 0)
    {
        // Serial.printf("正在缩放：%d %d\r\n", point[0].area, point[1].area);
        static float animArea1 = 0, animArea2 = 0;
        float targetArea1 = point[0].area; // 目标面积
        float forceY2 = 170 * (targetArea1 - animArea1) - 3 * animArea2;
        animArea2 += forceY2 * 0.033f;
        animArea1 += animArea2 * 0.033f;

        lv_obj_set_style_transform_zoom(objects.ui_animation_img_1, safe_map(animArea1, 0, 80, 100, 455), LV_PART_MAIN | LV_STATE_DEFAULT);
    }

    if (point[1].area < 150 && point[1].area > 0)
    {
        // Serial.printf("正在缩放：%d %d\r\n", point[0].area, point[1].area);
        static float animArea1 = 0, animArea2 = 0;
        float targetArea1 = point[1].area; // 目标面积
        float forceY2 = 170 * (targetArea1 - animArea1) - 3 * animArea2;
        animArea2 += forceY2 * 0.033f;
        animArea1 += animArea2 * 0.033f;

        lv_obj_set_style_transform_zoom(objects.ui_animation_img_3, safe_map(animArea1, 0, 80, 100, 455), LV_PART_MAIN | LV_STATE_DEFAULT);
    }
    // lv_obj_set_style_transform_zoom(objects.ui_animation_img_3, safe_map(point[1].area, 0, 80, 100, 455)
    //, LV_PART_MAIN | LV_STATE_DEFAULT);

    /////////////////////////////////////////////////////////////////////////////////
    // 指数衰减动画算法
    static float oldx_, oldy_;                       // 储存上一次的坐标
    float k = 0.5;                                   // 衰减系数
    oldx_ = float((1 - k) * oldx_ + k * point[0].x); // 计算新的x坐标
    oldy_ = float((1 - k) * oldy_ + k * point[0].y); // 计算新的y坐标

    float x__ = oldx_ - 40; // 调整坐标偏移
    float y__ = oldy_ - 40; // 调整坐标偏移

    lv_obj_set_pos(objects.ui_animation_img_2, x__, y__);
}

void animation_touch2()
{
}

// 初始化
void screen_animation_test_init()
{
    // 弹性动画测试
    lv_obj_add_event_cb(objects.ui_btn_animation_test1_jian_1, lv_event_cb_screen_animation_test_btn_1, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_btn_animation_test1_jia_1, lv_event_cb_screen_animation_test_btn_2, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_silder_animation_test1_1, lv_event_cb_screen_animation_test_slider_1, LV_EVENT_ALL, NULL);
    int stiffness_d = stiffness;
    lv_label_set_text_fmt(objects.ui_lable_animation_test1_1, "弹性系数:%d", stiffness_d);

    lv_obj_add_event_cb(objects.ui_btn_animation_test1_jian_2, lv_event_cb_screen_animation_test_btn_3, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_btn_animation_test1_jia_2, lv_event_cb_screen_animation_test_btn_4, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ui_silder_animation_test1_2, lv_event_cb_screen_animation_test_slider_2, LV_EVENT_ALL, NULL);
    int damping_d = damping;
    lv_label_set_text_fmt(objects.ui_lable_animation_test1_2, "阻尼系数:%d", damping_d);
}

// 循环
void screen_animation_test_loop()
{
    //=-=|Task3 33ms|=-=//
    static uint32_t time_33;
    if ((uint32_t)(millis() - time_33) >= 33)
    {
        time_33 = millis();
        animation_touch1();
        animation_touch2();
    }
}

// lv_obj_set_style_transform_zoom(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
