#include "LVGLBackendManager.h"

Adafruit_MAX17048 maxlipo; // 电量监测

// 电量检测
void Battery_level_monitoring()
{
    float cellVoltage = maxlipo.cellVoltage();
    if (isnan(cellVoltage))
    {
        Serial.println("Failed to read cell voltage, check battery is connected!");
        delay(2000);
        return;
    }
    // Serial.print(F("Batt Voltage: "));
    // Serial.print(cellVoltage, 3);
    // Serial.println(" V");
    // Serial.print(F("Batt Percent: "));
    // Serial.print(maxlipo.cellPercent(), 1);
    // Serial.println(" %");
    // Serial.println();


    //=-=|将电量显示到组件|=-=//
    int battery = maxlipo.cellPercent();
    if (battery > 100)
        battery = 100;

    map(battery, 0, 97, 0, 100);
    lv_label_set_text_fmt(objects.ui_lable_dian_liang, "%d", battery);
}

// 初始化
void screen_main_init()
{
    maxlipo.begin(); // 电量监测
}
// 循环
void screen_main_loop()
{
    //=-=|二级时间轮 1000ms|=-=//
    static uint32_t time_1000;
    if ((uint32_t)(millis() - time_1000) >= 1000)
    {
        time_1000 = millis();

        Battery_level_monitoring();
    }
}
