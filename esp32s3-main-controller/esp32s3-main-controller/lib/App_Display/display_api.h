#ifndef DISPLAY_API_H
#define DISPLAY_API_H

/**
 * @brief 更新最新通讯设备MAC地址标签
 * @param src_mac 源设备MAC地址（6字节数组）
 */
extern void update_last_device_label(const uint8_t *src_mac);

/**
 * @brief 更新宿舍概览界面的传感器数据显示
 * @param temperature 温度字符串（如 "26.8°C"）
 * @param humidity 湿度字符串（如 "62.1%"）
 * @param light_level 光照字符串（如 "3544.2 lux"）
 */
extern void update_sensor_labels(const char *temperature, const char *humidity, const char *light_level);



/**
 * @brief 更新时间显示
 * @param hour 小时 (0-23)
 * @param minute 分钟 (0-59)
 * @param month 月份 (1-12)
 * @param day 日期 (1-31)
 * @param weekday 星期 (0-6, 0=星期日)
 */
extern void display_update_time(uint8_t hour, uint8_t minute, uint8_t month, uint8_t day, uint8_t weekday);

#endif // DISPLAY_API_H