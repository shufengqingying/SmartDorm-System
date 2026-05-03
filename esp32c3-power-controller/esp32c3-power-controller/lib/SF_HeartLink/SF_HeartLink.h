#ifndef SF_HEARTLINK
#define SF_HEARTLINK
#include <Arduino.h>
#include "WiFi.h" //esp32

#define HeartSentTime 5000  // 自动发送心跳包的时间
#define ActiveTimeSet 10000 // 定义设备活跃心跳时间

// 如果统一的配置头文件 SF_Config.h 存在，则使用其中的定义，否则使用默认值
#ifndef SF_HEARTLINK_MAX_DEVICE_COUNT
/**
 * 如果没有统一的配置头文件，将使用默认的配置定义最大设备数量,
 * 12个设备大概需要1.12kb内存，可以将预分配大小改成0，节省内存但可能导致碎片*/
#define SF_HEARTLINK_MAX_DEVICE_COUNT 12
#endif

// 预分配大小定义
#define DEVICE_TYPE_RESERVE_SIZE 32 // 设备类型预分配大小 (足够容纳最长设备名)
#define MAC_ADDRESS_RESERVE_SIZE 18 // MAC地址预分配大小 (标准MAC格式: "XX:XX:XX:XX:XX:XX" + '\0')

// 所有模块定义
// 所有设备（广播）
#define DEVICE_ALL_DEVICES "ALL_DEVICES"
// 未知模块
#define DEVICE_UNKNOWN "UNKNOWN"
// 主机
#define DEVICE_HOST_BOX "Im_host_box"
// 无线串口模块
#define DEVICE_SERIAL_PORT_DEVICE "serial_port_device"
// 单路灯光控制模块
#define DEVICE_LIGHT_BOX "light_box"
// 四路开关模块
#define DEVICE_QUAD_POWER_BOX "quad_power_box"
// 户外传感器模块
#define DEVICE_OUTDOOR_SENSOR_BOX "outdoor_sensor_box"
// 临时四路开关主机
#define DEVICE_QUAD_POWER_BOX_HOST "Im_quad_power_box_host"

typedef enum
{
    SF_HEARTLINK_ERROR_NONE = 0,              // 无错误
    SF_HEARTLINK_ERROR_NEW_DEVICE_ADDED,      // 新设备已添加
    SF_HEARTLINK_ERROR_DEVICE_LIST_FULL,      // 设备列表已满
    SF_HEARTLINK_ERROR_SEND_SUCCESS,          // 发送成功
    SF_HEARTLINK_ERROR_SEND_FAIL,             // 发送失败
    SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND,      // 没有找到设备
    SF_HEARTLINK_ERROR_DEVICE_ACTIVE,         // 设备活跃
    SF_HEARTLINK_ERROR_DEVICE_INACTIVE,       // 设备不活跃
    SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET,   // 数据传输回调函数未设置
    SF_HEARTLINK_ERROR_DEVICE_TIMEOUT,        // 设备心跳超时被移除
    SF_HEARTLINK_ERROR_DEVICE_TYPE_UPDATED,   // 设备类型更新成功
    SF_HEARTLINK_ERROR_DEVICE_IP_UPDATED,     // 设备IP更新成功
    SF_HEARTLINK_ERROR_DEVICE_ADDED_MAC_ONLY, // 仅MAC地址的设备已添加
    SF_HEARTLINK_ERROR_INVALID_DEVICE_TYPE,   // 无效的设备类型字符串
} SF_HeartLink_Error;

/**
 * @brief 设备类型枚举
 */
typedef enum
{
    DEVICE_TYPE_UNKNOWN = 0,             // 未知设备
    DEVICE_TYPE_ALL_DEVICES = 1,         // 所有设备
    DEVICE_TYPE_HOST_BOX = 2,            // 主机
    DEVICE_TYPE_SERIAL_PORT = 3,         // 无线串口模块
    DEVICE_TYPE_LIGHT_BOX = 4,           // 单路灯光控制模块
    DEVICE_TYPE_QUAD_POWER_BOX = 5,      // 四路开关模块
    DEVICE_TYPE_OUTDOOR_SENSOR = 6,      // 户外传感器模块
    DEVICE_TYPE_QUAD_POWER_BOX_HOST = 7, // 临时四路开关主机
    DEVICE_TYPE_MAX = 20                 // 边界检查
} SF_HeartLink_DeviceType_t;

// 传输回调函数指针类型（统一处理心跳包和数据包传输）
typedef SF_HeartLink_Error (*TransmitCallback)(SF_HeartLink_DeviceType_t deviceType, const char *data, const char *mac, IPAddress ip, int16_t userParam);

class HeartLink
{
private:
    struct HeartLinkDevice // 心跳设备管理结构体
    {
        uint8_t isActive;                     // 活跃状态
        SF_HeartLink_DeviceType_t deviceType; // 设备类型
        uint8_t ipAddress[4];                 // IP地址
        uint8_t macAddress[6];                // MAC地址
        uint32_t lastHeartbeat;               // 最后心跳时间戳
    };

    uint32_t heartbeatSendTimer; // 心跳包发送定时器

    // 广播地址常量
    static const IPAddress BROADCAST_IP;
    static const String BROADCAST_MAC;

    // 统一传输回调函数指针
    TransmitCallback onTransmitCB;

public:
    HeartLinkDevice deviceRegistry[SF_HEARTLINK_MAX_DEVICE_COUNT]; // 结构体数组

    /**
     * @brief 将设备类型字符串转换为枚举
     *
     * @param deviceType 设备类型枚举指针，用于接收转换结果
     * @param typeStr 设备类型字符串
     * @return SF_HeartLink_Error 操作结果状态码：
     *         - SF_HEARTLINK_ERROR_NONE: 转换成功
     *         - SF_HEARTLINK_ERROR_INVALID_DEVICE_TYPE: 无效的设备类型字符串
     */
    SF_HeartLink_Error stringToDeviceType(SF_HeartLink_DeviceType_t *deviceType, const char *typeStr);

    /**
     * @brief 根据MAC地址查找设备并检查其活跃状态
     * @param mac 要查询的MAC地址字符串，格式为 "XX:XX:XX:XX:XX:XX"（大写十六进制，冒号分隔）
     *            示例: "3D:F2:C9:A6:B3:4F"
     * @return SF_HeartLink_Error 查询结果状态码：
     *         - SF_HEARTLINK_ERROR_DEVICE_ACTIVE: 设备存在且活跃
     *         - SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND: 未找到该MAC地址的设备
     *         - SF_HEARTLINK_ERROR_DEVICE_INACTIVE: 设备存在但不活跃
     */
    SF_HeartLink_Error isMACActive(const char *mac);

    /**
     * @brief 查询指定MAC地址的设备类型
     *
     * @param deviceType 设备类型指针，用于接收查询结果
     * @param mac 要查询的MAC地址字符串，格式为 "XX:XX:XX:XX:XX:XX"
     * @return SF_HeartLink_Error 查询结果状态码：
     *         - SF_HEARTLINK_ERROR_NONE: 查询成功，deviceType已更新
     *         - SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND: 未找到该MAC地址的设备
     */
    SF_HeartLink_Error getDeviceType(SF_HeartLink_DeviceType_t *deviceType, const char *mac);

    /**
     * @brief 更新指定MAC地址的设备类型
     *
     * @param mac 要查询的MAC地址字符串，格式为 "XX:XX:XX:XX:XX:XX"
     * @param deviceType 新的设备类型
     * @return SF_HeartLink_Error 操作结果状态码：
     *         - SF_HEARTLINK_ERROR_DEVICE_TYPE_UPDATED: 设备类型更新成功
     *         - SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND: 未找到该MAC地址的设备
     */
    SF_HeartLink_Error updateDeviceType(const char *mac, SF_HeartLink_DeviceType_t deviceType);

    /**
     * @brief 更新指定MAC地址的设备的IP地址
     *
     * @param ip 新的IP地址字符串，格式为 "XXX.XXX.XXX.XXX"
     * @param mac 要查询的MAC地址字符串，格式为 "XX:XX:XX:XX:XX:XX"
     * @return SF_HeartLink_Error 操作结果状态码：
     *         - SF_HEARTLINK_ERROR_DEVICE_IP_UPDATED: IP地址更新成功
     *         - SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND: 未找到该MAC地址的设备
     */
    SF_HeartLink_Error updateDeviceIP(const char *ip, const char *mac);

    /**
     * @brief 添加设备到注册表（仅注册，不激活）
     *
     * 将设备MAC地址注册到列表中，不影响活跃状态。
     * 若设备已存在则直接返回，不做修改。
     *
     * @param mac 设备的MAC地址字符串，格式 "XX:XX:XX:XX:XX:XX"
     * @param ip 设备的IP地址字符串，格式 "XXX.XXX.XXX.XXX"，默认为NULL
     * @param deviceType 设备类型枚举指针，默认为NULL
     * @return SF_HeartLink_Error 操作结果状态码：
     *         - SF_HEARTLINK_ERROR_NONE: 设备已存在，未做修改
     *         - SF_HEARTLINK_ERROR_NEW_DEVICE_ADDED: 新设备注册成功
     *         - SF_HEARTLINK_ERROR_DEVICE_LIST_FULL: 注册表已满
     */
    SF_HeartLink_Error addDevice(const char *mac, const char *ip = NULL, SF_HeartLink_DeviceType_t *deviceType = NULL);

    /**
     * @brief 从注册表中删除指定MAC地址的设备
     *
     * @param mac 要删除的MAC地址字符串，格式 "XX:XX:XX:XX:XX:XX"
     * @return SF_HeartLink_Error 操作结果状态码：
     *         - SF_HEARTLINK_ERROR_NONE: 设备已删除
     *         - SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND: 未找到该MAC地址的设备
     */
    SF_HeartLink_Error removeDevice(const char *mac);

    /**
     * @brief 检查设备是否已注册，存在则更新活跃状态
     *
     * 根据MAC和/或IP地址查找设备，匹配成功则标记为活跃并更新心跳时间。
     * 可单独传入MAC或IP，也可同时传入，均传入时需两者同时匹配。
     * 此函数不添加新设备，仅更新已注册设备的状态。
     *
     * @param mac 设备的MAC地址字符串，格式 "XX:XX:XX:XX:XX:XX"，可为NULL
     * @param ip 设备的IP地址字符串，格式 "XXX.XXX.XXX.XXX"，可为NULL
     * @return SF_HeartLink_Error 操作结果状态码：
     *         - SF_HEARTLINK_ERROR_NONE: 设备已存在，活跃状态和心跳时间已更新
     *         - SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND: 未找到匹配的设备
     */
    SF_HeartLink_Error inspectDevice(const char *mac, const char *ip = nullptr);

    /**
     * @brief 向设备发送数据（仅限活跃设备）
     *
     * 三种工作模式：
     * 1. 广播模式：deviceType = DEVICE_TYPE_ALL_DEVICES 时，向广播地址发送一次
     * 2. 指定类型：deviceType = 具体设备类型时，向所有匹配且活跃的设备逐个发送
     * 3. 模糊匹配：deviceType = DEVICE_TYPE_UNKNOWN 时，根据传入的MAC或IP查找设备并补全信息发送
     *
     * @param deviceType 目标设备类型
     * @param data 要发送的数据，可为 NULL
     * @param mac 设备的MAC地址字符串，模糊匹配时使用，可为 NULL
     * @param ip 设备的IP地址字符串，模糊匹配时使用，可为 NULL
     * @param userParam 用户自定义参数，传递给回调函数
     * @return SF_HeartLink_Error 发送结果状态码
     */
    SF_HeartLink_Error sendToDeviceType(SF_HeartLink_DeviceType_t deviceType = DEVICE_TYPE_UNKNOWN, const char *data = NULL, const char *mac = NULL, const char *ip = NULL, int16_t userParam = 0);

    /**
     * @brief 初始化心跳链接管理系统
     *
     * 设置统一的传输回调函数，用于发送心跳包和数据包。
     *
     * @param transmitCallback 统一传输回调函数指针
     *
     * @return SF_HeartLink_Error 返回操作状态码
     */
    SF_HeartLink_Error begin(TransmitCallback transmitCallback);

    /**
     * @brief 心跳管理系统主运行函数
     *
     * 负责心跳包发送和设备超时检测，将错误信息通过返回值传递。
     * 移除了内部串口输出，避免频繁打印影响性能。
     *
     * @return SF_HeartLink_Error 返回运行状态码：
     *         - SF_HEARTLINK_ERROR_NONE: 运行正常
     *         - SF_HEARTLINK_ERROR_HEARTBEAT_CB_NOT_SET: 心跳包回调函数未设置
     *         - SF_HEARTLINK_ERROR_DEVICE_TIMEOUT: 有设备因超时被移除
     *         - SF_HEARTLINK_ERROR_SEND_SUCCESS: 心跳包发送成功
     *         - SF_HEARTLINK_ERROR_SEND_FAIL: 心跳包发送失败
     */
    SF_HeartLink_Error run();
};

extern HeartLink heartLink; // 声明类后,可以在外部调用

/*******
---------
  SFQY:
    创建库 2025.3.14
    2025.10.28 新增回调函数，完善变量命名，重构心跳包发送逻辑，增加心跳包发送方法，增加函数文档注释，增加begin函数，错误枚举，事件枚举
    2025.11.8  修改查询函数，完善发送函数
    2025.11.9  删除查询与获取函数，使库职能更加单一,新增设备状态查询函数
    2025.11.20 修复一个bug，给发送函数的用户参数设置默认值0
    2025.12.13 添加了模块名称的Define定义
    2026.1.12  添加了统一的配置头文件支持
    2026.4.25  重构设备类型为枚举，IP/MAC改用定长数组，优化函数参数避免堆分配，新增设备注册/查询/更新API

    B站主页链接：【疏风轻影的个人空间-哔哩哔哩】 https://b23.tv/c9Fy7Dj 按住Ctrl+单击打开
    QQ群：疏风的嵌入式交流群【378338535】 答案：疏风
*/

#endif