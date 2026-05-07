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

#endif // DISPLAY_API_H