#define ENABLE_LOG_INFO 1  // 信息日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_DEBUG 0 // 调试日志开关

// 日志标签
#define LOG_TAG "ModuleLVGLBackend"

#if ENABLE_LOG_INFO
#define LOG_INFO(fmt, ...) ESP_LOGI(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(fmt, ...) \
    do                     \
    {                      \
    } while (0)
#endif

#if ENABLE_LOG_WARN
#define LOG_WARN(fmt, ...) ESP_LOGW(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(fmt, ...) \
    do                     \
    {                      \
    } while (0)
#endif

#if ENABLE_LOG_ERROR
#define LOG_ERROR(fmt, ...) ESP_LOGE(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_ERROR(fmt, ...) \
    do                      \
    {                       \
    } while (0)
#endif

#if ENABLE_LOG_DEBUG
#define LOG_DEBUG(fmt, ...) ESP_LOGD(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(fmt, ...) \
    do                      \
    {                       \
    } while (0)
#endif

#include "smart_terminal.h" // 智能终端头文件
#include "LVGLBackendManager.h"

//==========|LVGL驱动接口|==========

// 注: 正常单指触摸面积范围在0-80之间(指肚),手指贴着可以到150以下
#if 1 // 触摸相关

#define TOUCH_SDA 14 // 触摸芯片相关
#define TOUCH_SCL 19
#define TOUCH_INT 20
#define TOUCH_RST 3

BBCapTouch bbct; // 触摸芯片实例

#define TOUCH_WIDTH 320
#define TOUCH_HEIGHT 240

// #define touch_read_handele 150 // 定义触摸算法去抖的时间
// #define Distance_X_Max 320     // 用于限定触摸屏的输入范围
// #define Distance_Y_Max 240     // 坐标轴y
#define Active_time 100   // 触摸点生命周期ms
#define Touch_distance 30 // 触摸点的判定距离(半径)

// 定义触摸点的结构体
TouchPoint point[5] = {
    {1, 0, 0, 0, 0, 0, 0}, // 初始化第一个触摸点
    {2, 0, 0, 0, 0, 0, 0}, // 初始化第二个触摸点
    {3, 0, 0, 0, 0, 0, 0}, // 初始化第三个触摸点
    {4, 0, 0, 0, 0, 0, 0}, // 初始化第四个触摸点
    {5, 0, 0, 0, 0, 0, 0}  // 初始化第五个触摸点
};

// 进行多点识别，最近邻贪心算法
// 获取新坐标点时会尝试与生命周期内的触摸点对比，
void Touch_handle(int32_t x, int32_t y, uint16_t area)
{
    // 触摸屏生命周期判断
    for (int i = 0; i < 5; i++)
    {
        if ((uint32_t)(millis() - point[i].time) >= Active_time && point[i].isActive)
        {
            point[i].isActive = 0; // 触摸活跃终止
                                   // Serial.printf("触摸点：%d生命周期结束\n", i);
        }
    }

    bool state = 1; // 判断是否已经交出去坐标
    // 循环判断5个点的信息
    for (int i = 0; i < 5; i++)
    { // 如果处在生命周期内
        if (point[i].isActive)
        {
            // 勾股定理(真)计算两点的距离
            int16_t nx = x - point[i].x; //
            int16_t ny = y - point[i].y; //
            if (sqrt(nx * nx + ny * ny) <= Touch_distance)
            { // 判断两点距离是否在范围内
                // Serial.print("两点的距离为");
                // Serial.println(sqrt(nx * nx + ny * ny));
                if (state)
                {
                    state = 0;                  // 表示坐标已经被读取
                    point[i].touchstate = true; // 表示触摸已经更新
                    point[i].x = x;             // 传递新的坐标
                    point[i].y = y;             // 传递新的坐标
                    point[i].isActive = 1;      // 启用生命周期
                    point[i].time = millis();   // 更新生命周期
                    point[i].area = area;       // 更新触摸点面积
                    Serial.print("坐标已经更新到活跃点：");
                    Serial.println(i);
                    return;
                }
            }
        }
    }
    if (state)
    { // 如果点没交出去，则选择一个不在生命周期内的点激活
        for (int i = 0; i < 5; i++)
        {
            if (!point[i].isActive)
            {                               // 放入一个没有被触发的
                state = 0;                  // 表示坐标已经被读取
                point[i].touchstate = true; // 表示触摸已经更新
                point[i].x = x;             // 传递新的坐标
                point[i].y = y;             // 传递新的坐标
                point[i].isActive = 1;      // 启用生命周期
                point[i].time = millis();   // 更新生命周期
                point[i].area = area;       // 更新触摸点面积
                // Serial.print("坐标已经更新到不活跃点：");
                // Serial.println(i);
                break;
            }
        }
    }
    if (state)
    { // 如果没有找到不活跃的点，则不处理
      // Serial.println("没有可用的触摸点");
    }
}
// 选择使用多点触摸还是单点 1单点 0多点
uint8_t isOpen_Touch = 1;

// 读取触摸屏触摸点1
void my_touchpad_read(lv_indev_drv_t *indev_driver, lv_indev_data_t *data)
{
    TOUCHINFO ti;
    int16_t x, y;
    // 当触摸点更新后再读取
    if (bbct.getSamples(&ti))
    {
        if (isOpen_Touch)
        {
            // 单点触摸
            y = ti.x[0];                      // 校准X轴
            x = map(ti.y[0], 0, 320, 320, 0); // 校准Y轴

            if (y < 0 || y > TOUCH_HEIGHT || x < 0 || x > TOUCH_WIDTH)
            {
                Serial.println("触摸点超出范围");
                return; // 如果触摸点超出范围，则不处理
            }

            data->state = LV_INDEV_STATE_PR;
            data->point.x = x;          // 传入x坐标
            data->point.y = y;          // 传入y坐标
            point[0].y = y;             // 传入y坐标
            point[0].x = x;             // 传入x坐标
            point[0].area = ti.area[0]; // 更新触摸点面积
        }
        else
        {
            // 多点触摸
            for (int i = 0; i < ti.count; i++)
            {
                y = ti.x[i];                      // 校准X轴
                x = map(ti.y[i], 0, 320, 320, 0); // 校准Y轴

                if (y < 0 || y > TOUCH_HEIGHT || x < 0 || x > TOUCH_WIDTH)
                {
                    Serial.println("触摸点超出范围");
                    continue; // 不处理超过范围的点
                }
                Touch_handle(x, y, ti.area[i]); // 处理触摸点

                // Serial.print("Touch ");
                // Serial.print(i + 1);
                // Serial.print(": ");
                // Serial.print("  x: ");
                // Serial.print(x);
                // Serial.print("  y: ");
                // Serial.print(y);
                // Serial.print("  size: ");
                // Serial.println(ti.area[i]);
                // Serial.println(' ');

            } // for each touch point

            if (point[0].touchstate)
            { // 如果触摸点0有更新
                data->state = LV_INDEV_STATE_PR;
                data->point.y = point[0].y;  // 传入y坐标
                data->point.x = point[0].x;  // 传入x坐标
                point[0].touchstate = false; // 读取结束，清空标志位
            }
            else
            {
                data->state = LV_INDEV_STATE_REL;
            }
        }
    }
    else
    {
        data->state = LV_INDEV_STATE_REL;
    }
}
// 读取触摸屏触摸点2
void my_touchpad_read2(lv_indev_drv_t *indev_driver, lv_indev_data_t *data)
{
    if (isOpen_Touch)
    {
        return; // 如果是单点触摸，则不读取
    }

    // 当触摸点1更新后再读取
    if (point[1].touchstate)
    {
        data->state = LV_INDEV_STATE_PR;
        data->point.y = point[1].y;  // 传入y坐标
        data->point.x = point[1].x;  // 传入x坐标
        point[1].touchstate = false; // 读取结束，清空标志位
    }
    else
    {
        data->state = LV_INDEV_STATE_REL; // 如果没有触摸点，设置为释放状态
    }
}
// 读取触摸屏触摸点3
void my_touchpad_read3(lv_indev_drv_t *indev_driver, lv_indev_data_t *data)
{
    if (isOpen_Touch)
    {
        return; // 如果是单点触摸，则不读取
    }
    // 当触摸点2更新后再读取
    if (point[2].touchstate)
    {
        data->state = LV_INDEV_STATE_PR;
        data->point.y = point[2].y;  // 传入y坐标
        data->point.x = point[2].x;  // 传入x坐标
        point[2].touchstate = false; // 读取结束，清空标志位
    }
    else
    {
        data->state = LV_INDEV_STATE_REL; // 如果没有触摸点，设置为释放状态
    }
}
// 读取触摸屏触摸点4
void my_touchpad_read4(lv_indev_drv_t *indev_driver, lv_indev_data_t *data)
{
    if (isOpen_Touch)
    {
        return; // 如果是单点触摸，则不读取
    }
    // 当触摸点3更新后再读取
    if (point[3].touchstate)
    {
        data->state = LV_INDEV_STATE_PR;
        data->point.y = point[3].y;  // 传入y坐标
        data->point.x = point[3].x;  // 传入x坐标
        point[3].touchstate = false; // 读取结束，清空标志位
    }
    else
    {
        data->state = LV_INDEV_STATE_REL; // 如果没有触摸点，设置为释放状态
    }
}
// 读取触摸屏触摸点5
void my_touchpad_read5(lv_indev_drv_t *indev_driver, lv_indev_data_t *data)
{
    if (isOpen_Touch)
    {
        return; // 如果是单点触摸，则不读取
    }
    // 当触摸点4更新后再读取
    if (point[4].touchstate)
    {
        data->state = LV_INDEV_STATE_PR;
        data->point.y = point[4].y;  // 传入y坐标
        data->point.x = point[4].x;  // 传入x坐标
        point[4].touchstate = false; // 读取结束，清空标志位
    }
    else
    {
        data->state = LV_INDEV_STATE_REL; // 如果没有触摸点，设置为释放状态
    }
}
#endif

#if 1 // 显示相关
/*Change to your screen resolution*/
static const uint16_t screenWidth = 320;
static const uint16_t screenHeight = 240;
static lv_disp_draw_buf_t draw_buf;

// 在PSRAM中创建全缓冲区（启用8位对齐）
lv_color_t *buf_1 = (lv_color_t *)heap_caps_malloc(
    screenWidth * screenHeight * sizeof(lv_color_t),
    MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
lv_color_t *buf_2 = (lv_color_t *)heap_caps_malloc(
    screenWidth * screenHeight * sizeof(lv_color_t),
    MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);

// 在内存中创建缓冲区,双缓冲局部刷新
// static lv_color_t buf_1[screenWidth * screenHeight / 10];
// static lv_color_t buf_2[screenWidth * screenHeight / 10];

TFT_eSPI tft = TFT_eSPI(screenWidth, screenHeight); /* TFT instance */

/* Display flushing */
void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p)
{
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors((uint16_t *)&color_p->full, w * h, true);
    tft.endWrite();

    lv_disp_flush_ready(disp);
}

void lvgl_init()
{
    lv_init();

    tft.begin();        /* TFT init */
    tft.setRotation(3); /* Landscape orientation, flipped */

    // 储存句柄,缓存1,缓存2,储存大小
    // lv_disp_draw_buf_init(&draw_buf, buf_1, buf_2, screenWidth * screenHeight / 10);//RAM双刷
    lv_disp_draw_buf_init(&draw_buf, buf_1, buf_2, screenWidth * screenHeight); // PSRAM双全刷

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);

    disp_drv.full_refresh = 0; // 是否开启全屏刷新，这需要很高的新能+dam开启才行，这里使用默认的局部刷新

    disp_drv.hor_res = screenWidth;
    disp_drv.ver_res = screenHeight;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    // 注册第一个点的触摸设备
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER; // 定义输入设备的类型，当前为触摸板或者鼠标
    indev_drv.read_cb = my_touchpad_read;   // 要绑定的触摸回调函数
    lv_indev_drv_register(&indev_drv);

    // 注册第二个点的触摸设备
    static lv_indev_drv_t indev_drv2;
    lv_indev_drv_init(&indev_drv2);
    indev_drv2.type = LV_INDEV_TYPE_POINTER; // 定义输入设备的类型，当前为触摸板或者鼠标
    indev_drv2.read_cb = my_touchpad_read2;  // 要绑定的触摸回调函数
    lv_indev_drv_register(&indev_drv2);

    // 注册第3个点的触摸设备
    static lv_indev_drv_t indev_drv3;
    lv_indev_drv_init(&indev_drv3);
    indev_drv3.type = LV_INDEV_TYPE_POINTER; // 定义输入设备的类型，当前为触摸板或者鼠标
    indev_drv3.read_cb = my_touchpad_read3;  // 要绑定的触摸回调函数
    lv_indev_drv_register(&indev_drv3);

    // 注册第4个点的触摸设备
    static lv_indev_drv_t indev_drv4;
    lv_indev_drv_init(&indev_drv4);
    indev_drv4.type = LV_INDEV_TYPE_POINTER; // 定义输入设备的类型，当前为触摸板或者鼠标
    indev_drv4.read_cb = my_touchpad_read4;  // 要绑定的触摸回调函数
    lv_indev_drv_register(&indev_drv4);

    // 注册第5个点的触摸设备
    static lv_indev_drv_t indev_drv5;
    lv_indev_drv_init(&indev_drv5);
    indev_drv5.type = LV_INDEV_TYPE_POINTER; // 定义输入设备的类型，当前为触摸板或者鼠标
    indev_drv5.read_cb = my_touchpad_read5;  // 要绑定的触摸回调函数
    lv_indev_drv_register(&indev_drv5);

    // LVGL刷新缓冲区在内部时才能启用，如果定义在外部psram，启用会报错
    // S3的内部RAM仅为512kb 追求极致速率可以启用双十分之一刷新+dma传输 本程序使用psram+双全刷，画面稳定性更好
    // tft.initDMA(); // 启用DMA加速

    ui_init();
}
#endif

//==========|蓝牙鼠标接口|==========

// 蓝牙鼠标属于无线类应用库，所以需要二次中转到network模块进行初始化和管理，避免直接依赖蓝牙库导致本模块影响网络模块的管理

void dev_ctrl_BleMouse_init()
{
    network_BleMouse_init();
}
void dev_ctrl_BleMouse_end()
{
    network_BleMouse_end();
}
bool dev_ctrl_BleMouse_is_enabled(void)
{
    return ble_mouse_is_enabled();
}
bool dev_ctrl_BleMouse_is_initialized(void)
{
    return ble_mouse_is_initialized();
}
void dev_ctrl_BleMouse_set_mode(DeviceMouseMode_t mode)
{
    ble_hid_set_mode(mode);
}
dev_ctrl_ble_mouse_status_t dev_ctrl_BleMouse_get_status(void)
{
    return network_BleMouse_get_status() ? BLE_MOUSE_CONNECTED : BLE_MOUSE_DISCONNECTED;
}
dev_ctrl_ble_mouse_status_t dev_ctrl_BleMouse_is_pressed(dev_ctrl_ble_mouse_button_t button = BLE_MOUSE_BUTTON_LEFT)
{
    return network_BleMouse_is_pressed((uint8_t)button) ? BLE_MOUSE_BUTTON_PRESSED : BLE_MOUSE_BUTTON_RELEASED;
}
void dev_ctrl_BleMouse_set_battery(uint8_t level)
{
    network_BleMouse_set_battery(level);
}
void dev_ctrl_BleMouse_move(int16_t x, int16_t y, int16_t wheel, int16_t hWheel)
{
    network_BleMouse_move((signed char)x, (signed char)y, (signed char)wheel, (signed char)hWheel);
}
void dev_ctrl_BleMouse_click(dev_ctrl_ble_mouse_button_t button)
{
    network_BleMouse_click((uint8_t)button);
}
void dev_ctrl_BleMouse_press(dev_ctrl_ble_mouse_button_t button)
{
    network_BleMouse_press((uint8_t)button);
}
void dev_ctrl_BleMouse_release(dev_ctrl_ble_mouse_button_t button)
{
    network_BleMouse_release((uint8_t)button);
}

//==========|WiFi相关接口|==========

void set_sta_enable(uint8_t enable)
{
    wifi_config_set_sta_enable(enable);
}
void set_ap_enable(uint8_t enable)
{
    wifi_config_set_ap_enable(enable);
}

uint8_t lvgl_wifi_get_sta_enable(void)
{
    return wifi_config_get_sta_enable();
}

uint8_t lvgl_wifi_get_ap_enable(void)
{
    return wifi_config_get_ap_enable();
}

//==========|其他工具|==========

void switch_screen_with_anim(lv_obj_t **target,
                             lv_scr_load_anim_t anim_type,
                             uint32_t time,
                             uint32_t delay,
                             void (*target_init)(void),
                             bool auto_del = false)
{
    if (*target == nullptr && target_init != nullptr)
    {
        target_init();
    }

    lv_scr_load_anim(*target, anim_type, time, delay, auto_del);
}

void lvgl_backend_init()
{
    LOG_INFO("[LVGL服务] 开始初始化...");

    // ==========|初始化准备|=========

    // 等待存储初始化完成事件
    if (system_events != NULL)
    {
        EventBits_t bits = xEventGroupWaitBits(
            system_events,
            EVENT_STORAGE_INIT_DONE,
            pdFALSE,        // 不清除事件位
            pdTRUE,         // 等待所有指定位置位
            portMAX_DELAY); // 无限期等待

        if (bits & EVENT_STORAGE_INIT_DONE)
        {
            Serial.println("[LVGL服务] 存储系统已就绪，开始初始化WiFi网络服务...");
        }
    }

    // ==========|初始化开始|=========

    // LVGL初始化
    lvgl_init();

    // 触摸屏初始化
    bbct.init(TOUCH_SDA, TOUCH_SCL, TOUCH_RST, TOUCH_INT);

    // LVGL后端页面初始化
    Main_init();
    setting_wifi_manager_setup();         // 设置模块 -> WiFi管理
    setting_wifi_manager_connect_setup(); // 设置模块 -> WiFi连接管理
    setting_wifi_manager_ap_setup();      // 设置模块 -> WiFi AP模式配置
    com_tools_espnow_init();              // 通讯工具 -> ESP-NOW 通信工具
    com_tools_uart_init();                // 通讯工具 -> 串口通讯工具
    animation_test_init();                // 动画测试
    album_init();                         // 相册
    control_panel_init();                 // 控制器
    device_control_init();                // 设备控制管理页面
    dev_ctrl_mouse_keyboard_init();       // 键鼠连点器
    dev_ctrl_mouse_spin_init();           // 原神那维莱特高速鼠标视角旋转器
    settings_onenet_init();               // 设置 -> OneNet物联网平台设置
    dorm_monitor_setup();                 // 智能宿舍控制管理系统
    dorm_monitor_devices_init();          // 智能宿舍控制管理系统设备页面
    dorm_monitor_devices_add_init();      // 智能宿舍控制管理系统设备添加页面
    dorm_monitor_more_init();             // 智能宿舍控制管理系统更多设置页面
    system_monitor_init();                // 系统资源监视

    // ==========|初始化结束通知|=========

    // 初始化完成，设置事件标志
    if (system_events != NULL)
    {
        xEventGroupSetBits(system_events, EVENT_UI_INIT_DONE);
        LOG_INFO("[LVGL服务] 初始化完成，已通知系统");
    }
}

void lvgl_backend_loop()
{
    /*==--==|系统底层核心调度|==--==
     *注意：以下两行是系统基础设施，必须先于所有页面循环执行
     *负责界面渲染引擎的心跳和事件处理*/

    // 执行LVGL主循环，处理所有定时器和事件（应在loop中周期性调用）
    lv_timer_handler();
    // 执行EEZ界面系统定时任务
    ui_tick();

    /*==--==|页面主循环调度|==--==
     *说明：每个页面的loop()函数处理该页面的状态更新、动画和用户交互
     *执行顺序按页面优先级排列，高优先级页面先执行*/

    // 主页面
    Main_loop(); // 主页面循环

    // 设置页面
    setting_wifi_manager_loop();         // WiFi管理页面循环
    setting_wifi_manager_connect_loop(); // WiFi连接页面循环
    setting_wifi_manager_ap_loop();      // WiFi AP模式配置页面循环

    // 工具页面
    com_tools_uart_loop();   // 串口通讯工具页面循环
    com_tools_espnow_loop(); // ESP-NOW 通信工具页面循环
    animation_test_loop();   // 动画测试页面循环
    album_loop();            // 相册页面循环
    control_panel_loop();    // 控制器页面循环

    // 宿舍控制系统页面
    dorm_monitor_loop();         // 智能宿舍控制管理系统页面更新
    dorm_monitor_devices_loop(); // 智能宿舍控制管理系统设备页面更新
    dorm_monitor_devices_add_loop(); // 智能宿舍控制管理系统设备添加页面更新
    dorm_monitor_more_loop();    // 智能宿舍控制管理系统更多设置页面更新

    // 设备控制脚本页面
    device_control_loop();          // 设备控制管理页面循环
    dev_ctrl_mouse_keyboard_loop(); // 键鼠连点器页面循环
    dev_ctrl_mouse_spin_loop();     // 原神龙王高速鼠标视角旋转器页面循环

    // 设置页面
    settings_onenet_loop(); // OneNet物联网平台设置页面循环

    // 监控页面
    system_monitor_loop(); // 系统资源监视页面循环
}