#include "Network.h"
#include "network_api.h"

#define ENABLE_LOG_ERROR 1 // 错误日志开关
#define ENABLE_LOG_WARN 1  // 警告日志开关
#define ENABLE_LOG_DEBUG 1 // 调试日志开关
#define ENABLE_LOG_INFO 1  // 信息日志开关

// 日志标签
#define LOG_TAG "DeviceList"

#if ENABLE_LOG_INFO
#define LOG_INFO(fmt, ...) SF_Log_Info(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(fmt, ...) \
    do                     \
    {                      \
    } while (0)
#endif

#if ENABLE_LOG_WARN
#define LOG_WARN(fmt, ...) SF_Log_Warn(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(fmt, ...) \
    do                     \
    {                      \
    } while (0)
#endif

#if ENABLE_LOG_ERROR
#define LOG_ERROR(fmt, ...) SF_Log_Error(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_ERROR(fmt, ...) \
    do                      \
    {                       \
    } while (0)
#endif

#if ENABLE_LOG_DEBUG
#define LOG_DEBUG(fmt, ...) SF_Log_Debug(LOG_TAG, fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(fmt, ...) \
    do                      \
    {                       \
    } while (0)
#endif

DeviceConfig_t deviceConfigs[MAX_DEVICE_CONFIG];

void loadDeviceConfigs(void)
{
    // 遍历所有设备配置槽位
    for (uint8_t i = 0; i < MAX_DEVICE_CONFIG; i++)
    {
        // 从Flash读取数据字符串
        String data = sf_table.readString(STORAGE_DEVICE_CONFIG_START + i);

        // 数据长度不足6字节（MAC），跳过
        if (data.length() < 6)
            continue;

        // 读取MAC地址（前6字节）
        memcpy(deviceConfigs[i].macAddress, data.c_str(), 6);

        // 将MAC地址转为字符串
        char macStr[18];
        sprintf(macStr, "%02X:%02X:%02X:%02X:%02X:%02X",
                deviceConfigs[i].macAddress[0], deviceConfigs[i].macAddress[1],
                deviceConfigs[i].macAddress[2], deviceConfigs[i].macAddress[3],
                deviceConfigs[i].macAddress[4], deviceConfigs[i].macAddress[5]);

        // 注册到心跳库（仅注册MAC，不激活）
        heartLink.addDevice(macStr);
    }
}

void saveDeviceConfigs(void)
{
    // 遍历所有设备配置槽位
    for (uint8_t i = 0; i < MAX_DEVICE_CONFIG; i++)
    {
        // 构建包含6字节MAC的字符串
        String macData = "";
        for (int j = 0; j < 6; j++)
        {
            macData += (char)deviceConfigs[i].macAddress[j];
        }

        // 写入Flash
        // sf_table.write(STORAGE_DEVICE_CONFIG_START + i, macData);
    }

    // 通知存储服务立即保存
    if (system_event_group != NULL)
    {
        // xEventGroupSetBits(system_event_group, EVENT_SAVE_IMMEDIATE);
    }
}

void delete_device(uint16_t index)
{
    if (index >= MAX_DEVICE_CONFIG)
        return;

    uint8_t zeroMac[6] = {0};
    if (memcmp(deviceConfigs[index].macAddress, zeroMac, 6) == 0)
        return; // 已是空槽位

    // 将MAC转为字符串
    char macStr[18];
    sprintf(macStr, "%02X:%02X:%02X:%02X:%02X:%02X",
            deviceConfigs[index].macAddress[0], deviceConfigs[index].macAddress[1],
            deviceConfigs[index].macAddress[2], deviceConfigs[index].macAddress[3],
            deviceConfigs[index].macAddress[4], deviceConfigs[index].macAddress[5]);

    // 从心跳库删除
    heartLink.removeDevice(macStr);

    // 清除配置槽位
    memset(&deviceConfigs[index], 0, sizeof(DeviceConfig_t));
    LOG_INFO("[设备管理] 设备已删除: 索引=%d, MAC=%s", index, macStr);
}
