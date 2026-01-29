#ifndef SF_HEARTLINK
#define SF_HEARTLINK
#include <Arduino.h>
#include "WiFi.h" //esp32

#define HeartSentTime 5000   // 自动发送心跳包的时间
#define ActiveTimeSet 120000 // 定义设备活跃心跳时间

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
    SF_HEARTLINK_ERROR_NONE = 0,                // 无错误
    SF_HEARTLINK_ERROR_NEW_DEVICE_ADDED = 1,    // 新设备已添加
    SF_HEARTLINK_ERROR_DEVICE_LIST_FULL = 2,    // 设备列表已满
    SF_HEARTLINK_ERROR_SEND_SUCCESS = 3,        // 发送成功
    SF_HEARTLINK_ERROR_SEND_FAIL = 4,           // 发送失败
    SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND = 5,    // 没有找到设备
    SF_HEARTLINK_ERROR_DEVICE_ACTIVE = 6,       // 设备活跃
    SF_HEARTLINK_ERROR_DEVICE_INACTIVE = 7,     // 设备不活跃
    SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET = 8, // 数据传输回调函数未设置
    SF_HEARTLINK_ERROR_DEVICE_TIMEOUT = 9,      // 设备心跳超时被移除
} SF_HeartLink_Error;

// 传输回调函数指针类型（统一处理心跳包和数据包传输）
typedef SF_HeartLink_Error (*TransmitCallback)(String data, int16_t number, String type, IPAddress ip, String mac);

class HeartLink
{
private:
    struct HeartLinkDevice // 心跳设备管理结构体
    {
        uint8_t isActive;       // 存活状态标志(true=有效设备, false=可覆盖)
        String deviceType;      // 设备类型(自定义字符串如"门锁"/"吊灯")
        IPAddress ipAddress;    // IP地址(WiFi连接时有效)
        String macAddress;      // MAC地址(存储为字符串格式如"3D:F2:C9:A6:B3:4F")
        uint32_t lastHeartbeat; // 最后心跳时间戳(millis()值)

        // 构造函数：预分配字符串内存
        HeartLinkDevice()
        {
            deviceType.reserve(DEVICE_TYPE_RESERVE_SIZE);
            macAddress.reserve(MAC_ADDRESS_RESERVE_SIZE);
        }
    };
    HeartLinkDevice deviceRegistry[SF_HEARTLINK_MAX_DEVICE_COUNT]; // 结构体数组

    uint32_t heartbeatSendTimer; // 心跳包发送定时器

    // 广播地址常量
    static const IPAddress BROADCAST_IP;
    static const String BROADCAST_MAC;

    // 统一传输回调函数指针
    TransmitCallback onTransmitCB;

public:
    /**
     * @brief 检查并管理心跳设备
     *
     * 此函数检查传入的设备信息是否已存在于设备列表中。如果设备已存在，则更新其最后心跳时间；
     * 如果设备不存在，则自动调用addDevice()添加新设备。
     *
     * @param type 设备类型标识字符串，用于区分不同种类的设备（如"light_box"、"quad_power_box"等）
     * @param ip 设备的IP地址，用于网络通信和身份验证
     * @param mac 设备的MAC地址，作为设备的唯一硬件标识符
     *
     * @return SF_HeartLink_Error 返回操作状态码：
     *         - SF_HEARTLINK_ERROR_NONE: 设备已存在且心跳时间已更新
     *         - SF_HEARTLINK_ERROR_NEW_DEVICE_ADDED: 新设备已成功添加
     *         - SF_HEARTLINK_ERROR_DEVICE_LIST_FULL: 设备列表已满，无法添加新设备
     *
     * @note 此函数会遍历整个设备列表，在频繁调用时可能影响性能
     * @see addDevice()
     */
    SF_HeartLink_Error inspectDevice(const String &type, const IPAddress &ip, const String &mac);

    /**
     * @brief 添加新设备到心跳管理列表
     *
     * 在设备列表中寻找第一个空闲位置（isActive=false的位置），将新设备信息存入。
     * 如果找到空闲位置，则标记设备为活跃状态并记录当前时间戳。
     *
     * @param type 设备类型字符串，描述设备功能类别
     * @param ip 设备的IPv4地址，用于后续网络通信
     * @param mac 设备的物理地址，格式应为"XX:XX:XX:XX:XX:XX"
     *
     * @return SF_HeartLink_Error 返回操作结果状态：
     *         - SF_HEARTLINK_ERROR_NEW_DEVICE_ADDED: 新设备成功添加到空闲位置
     *         - SF_HEARTLINK_ERROR_DEVICE_LIST_FULL: 设备列表已满，无可用位置
     *
     * @note 设备列表大小由HeartLinkNumber宏定义，默认为12个设备
     * @warning 如果设备列表已满，新设备将无法添加，需要先有设备超时移除
     */
    SF_HeartLink_Error addDevice(String type, const IPAddress &ip, const String &mac);

    /**
     * @brief 向指定类型的所有设备发送数据（仅限活跃设备）
     *
     * 此函数会遍历设备注册表，向所有匹配指定设备类型字符串且处于活跃状态的设备发送数据。
     * 支持广播模式（"ALL"或"ALL_DEVICES"）和特定设备类型发送。
     *
     * @param deviceTypeStr 目标设备类型字符串（如"light_box"、"quad_power_box"等）
     * @param data 要发送的数据内容
     * @param userParam 用户自定义参数，会原样传递给回调函数
     * @return SF_HeartLink_Error 发送结果状态码：
     *         - SF_HEARTLINK_ERROR_SEND_SUCCESS: 至少一个设备发送成功
     *         - SF_HEARTLINK_ERROR_SEND_FAIL: 所有设备发送失败
     *         - SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND: 未找到匹配设备
     *         - SF_HEARTLINK_ERROR_DEVICE_INACTIVE: 找到设备但均不活跃
     *         - SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET: 传输回调未设置
     *
     * @note 当向多个同类型设备发送时，传输回调函数会被快速连续调用多次
     * @warning 如需控制发送间隔避免网络拥堵，请在传输回调函数内实现延时逻辑
     */
    SF_HeartLink_Error sendToDeviceType(String deviceTypeStr,
                                        String data,
                                        int16_t userParam = 0);

    /**
     * @brief 检查指定设备类型是否有活跃设备
     *
     * 遍历设备注册表，检查是否存在至少一个指定类型的活跃设备。
     *
     * @param deviceType 要查询的设备类型字符串
     * @return SF_HeartLink_Error 查询结果状态码：
     *         - SF_HEARTLINK_ERROR_DEVICE_ACTIVE: 找到至少一个该类型的活跃设备
     *         - SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND: 未找到该类型的任何设备
     *         - SF_HEARTLINK_ERROR_DEVICE_INACTIVE: 找到设备但均不活跃
     */
    SF_HeartLink_Error isDeviceTypeActive(const String &deviceType);

    /**
     * @brief 检查指定IP地址的设备是否活跃
     *
     * 根据IP地址查找设备并检查其活跃状态。
     *
     * @param ip 要查询的IP地址
     * @return SF_HeartLink_Error 查询结果状态码：
     *         - SF_HEARTLINK_ERROR_DEVICE_ACTIVE: 设备存在且活跃
     *         - SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND: 未找到该IP地址的设备
     *         - SF_HEARTLINK_ERROR_DEVICE_INACTIVE: 设备存在但不活跃
     */
    SF_HeartLink_Error isIPActive(const IPAddress &ip);

    /**
     * @brief 检查指定MAC地址的设备是否活跃
     *
     * 根据MAC地址查找设备并检查其活跃状态。
     *
     * @param mac 要查询的MAC地址
     * @return SF_HeartLink_Error 查询结果状态码：
     *         - SF_HEARTLINK_ERROR_DEVICE_ACTIVE: 设备存在且活跃
     *         - SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND: 未找到该MAC地址的设备
     *         - SF_HEARTLINK_ERROR_DEVICE_INACTIVE: 设备存在但不活跃
     */
    SF_HeartLink_Error isMACActive(const String &mac);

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
    2026-1-12
    添加了统一的配置头文件支持

    B站主页链接：【疏风轻影的个人空间-哔哩哔哩】 https://b23.tv/c9Fy7Dj 按住Ctrl+单击打开
    QQ群：疏风的嵌入式交流群【378338535】 答案：疏风
*/

#endif