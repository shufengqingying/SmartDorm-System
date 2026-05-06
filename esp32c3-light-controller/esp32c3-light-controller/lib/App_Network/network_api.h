#ifndef NETWORK_API_H
#define NETWORK_API_H


//==--==|设备认证列表|==--==
// 因为只连接主机，所以只需要一个设备,为了匹配存储地址，写成5个
#define MAX_DEVICE_CONFIG 5

/**
 * @brief 设备配置信息结构体
 */
typedef struct
{
    uint8_t macAddress[6]; // MAC地址
} DeviceConfig_t;
extern DeviceConfig_t deviceConfigs[MAX_DEVICE_CONFIG];

/**
 * @brief 从Flash存储中恢复设备配置数据
 * @note 读取存储的设备MAC地址并注册到心跳库
 */
extern void loadDeviceConfigs(void);
/**
 * @brief 将设备配置数据写入Flash存储
 * @note 保存设备MAC地址到Flash，并立即写入存储介质
 */
extern void saveDeviceConfigs(void);
/**
 * @brief 删除设备（按索引）
 * @param index 设备在数组中的索引位置
 * @note 清除指定索引的设备配置，从心跳库移除，并触发立即保存事件
 */
extern void delete_device(uint16_t index);

#endif // NETWORK_API_H
