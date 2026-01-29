#include "SF_HeartLink.h"

HeartLink heartLink; // 声明类后,可以在外部调用，默认只有一个设备管理类

// 广播地址定义
const IPAddress HeartLink::BROADCAST_IP(255, 255, 255, 255);
const String HeartLink::BROADCAST_MAC = "FF:FF:FF:FF:FF:FF";
// 检查传入的设备是否已经存在,不存在则添加新的设备 inspec 检查,巡视,查看(这也要卷?)
SF_HeartLink_Error HeartLink::inspectDevice(const String &type, const IPAddress &ip, const String &mac)
{
    // 检查是否已经存在该设备,存在则更新心跳时间
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        if (deviceRegistry[i].isActive)
        {
            if (deviceRegistry[i].deviceType == type)
            {
                if (deviceRegistry[i].ipAddress == ip)
                {
                    if (deviceRegistry[i].macAddress == mac)
                    {
                        deviceRegistry[i].lastHeartbeat = millis(); // 更新活跃状态
                        return SF_HEARTLINK_ERROR_NONE;             // 无错误
                    }
                } // end ip
            } // end typ
        } // end cat
    } // end for

    // 如果没有找到,则添加新设备
    return addDevice(type, ip, mac); // 添加设备
}

// 添加设备,自动覆盖isActive=false项或新增空位
SF_HeartLink_Error HeartLink::addDevice(String type, const IPAddress &ip, const String &mac)
{ // for循环存入信息
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    { // 如果设备不活跃
        if (!deviceRegistry[i].isActive)
        {
            deviceRegistry[i].isActive = true;          // 标记为活跃
            deviceRegistry[i].deviceType = type;        // 记录设备类型
            deviceRegistry[i].ipAddress = ip;           // 记录IP地址
            deviceRegistry[i].macAddress = mac;         // 记录Mac地址
            deviceRegistry[i].lastHeartbeat = millis(); // 记录时间
            return SF_HEARTLINK_ERROR_NEW_DEVICE_ADDED; // 新设备已添加
        }
    }
    return SF_HEARTLINK_ERROR_DEVICE_LIST_FULL; // 设备列表已满
}

// 初始化心跳链接管理系统，绑定传输回调函数
SF_HeartLink_Error HeartLink::begin(TransmitCallback transmitCallback)
{
    if (transmitCallback == nullptr)
    {
        // Serial.println("错误: 传输回调函数指针不能为空");
        return SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET;
    }
    onTransmitCB = transmitCallback;
    return SF_HEARTLINK_ERROR_NONE;
}

// 心跳管理系统主运行函数，内部定时器作为保底定时器，保证即时外部没有加延时的情况下，依然能按照最低设置正常运行
SF_HeartLink_Error HeartLink::run()
{
    SF_HeartLink_Error result = SF_HEARTLINK_ERROR_NONE; // 运行结果

    // (uint32_t)(...)用于时间戳溢出处理
    if ((uint32_t)(millis() - heartbeatSendTimer) >= HeartSentTime)
    {
        heartbeatSendTimer = millis();

        // 使用sendData函数发送心跳包，而不是直接调用回调函数
        result = sendToDeviceType(
            "ALL_DEVICES", // 设备类型为所有设备
            "",            // 心跳数据为空
            -1             // 设备编号为-1表示系统默认
        );
    }

    // 运行设备超时检测定时器
    static uint32_t heartbeatCheckTimer; // 心跳检测定时器
    if ((uint32_t)(millis() - heartbeatCheckTimer) >= 100)
    {
        heartbeatCheckTimer = millis();

        for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
        {
            // 心跳检测
            if (deviceRegistry[i].isActive)
            {
                if ((uint32_t)(millis() - deviceRegistry[i].lastHeartbeat) >= ActiveTimeSet)
                {
                    deviceRegistry[i].isActive = false; // 设备心跳超时,取消活跃

                    // 设备超时优先级最高，覆盖其他错误
                    result = SF_HEARTLINK_ERROR_DEVICE_TIMEOUT;
                }
            }
        }
    }

    return result; // 返回运行结果
}

// 发送函数 - 使用字符串直接匹配设备类型
SF_HeartLink_Error HeartLink::sendToDeviceType(String deviceTypeStr,
                                               String data,
                                               int16_t userParam)
{
    // 检查传输回调函数是否已设置
    if (onTransmitCB == nullptr)
    {
        return SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET;
    }

    // 模式1: 向所有设备广播发送
    if (deviceTypeStr == "ALL" || deviceTypeStr == "ALL_DEVICES")
    {
        // 使用广播地址发送，只调用一次回调函数
        return onTransmitCB(
            data,
            userParam,     // 直接使用用户传入的userParam
            "ALL_DEVICES", // 广播类型标识
            BROADCAST_IP,
            BROADCAST_MAC);
    }

    bool foundAnyDevice = false;
    bool foundActiveDevice = false;
    SF_HeartLink_Error result = SF_HEARTLINK_ERROR_SEND_FAIL;

    // 遍历设备注册表，查找匹配的设备类型字符串
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        // 检查设备类型是否匹配（精确匹配）
        if (deviceRegistry[i].deviceType == deviceTypeStr)
        {
            foundAnyDevice = true;

            // 检查设备是否活跃
            if (deviceRegistry[i].isActive)
            {
                foundActiveDevice = true;

                // 调用传输回调函数，直接使用用户传入的userParam
                SF_HeartLink_Error sendResult = onTransmitCB(
                    data,
                    userParam, // 直接使用用户参数
                    deviceTypeStr,
                    deviceRegistry[i].ipAddress,
                    deviceRegistry[i].macAddress);

                // 如果至少有一次发送成功，就记录成功状态
                if (sendResult == SF_HEARTLINK_ERROR_SEND_SUCCESS &&
                    result != SF_HEARTLINK_ERROR_SEND_SUCCESS)
                {
                    result = SF_HEARTLINK_ERROR_SEND_SUCCESS;
                }
            }
        }
    }

    // 返回结果处理
    if (!foundAnyDevice)
    {
        return SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND;
    }

    if (!foundActiveDevice)
    {
        return SF_HEARTLINK_ERROR_DEVICE_INACTIVE;
    }

    // 返回发送结果（如果至少有一个设备发送成功，就返回成功）
    return result;
}

// 检查指定设备类型是否有活跃设备
SF_HeartLink_Error HeartLink::isDeviceTypeActive(const String &deviceType)
{
    bool foundAnyDevice = false;

    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        if (deviceRegistry[i].deviceType == deviceType)
        {
            foundAnyDevice = true;
            if (deviceRegistry[i].isActive)
            {
                return SF_HEARTLINK_ERROR_DEVICE_ACTIVE;
            }
        }
    }

    if (foundAnyDevice)
    {
        return SF_HEARTLINK_ERROR_DEVICE_INACTIVE;
    }

    return SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND;
}

// 检查指定IP地址的设备是否活跃
SF_HeartLink_Error HeartLink::isIPActive(const IPAddress &ip)
{
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        if (deviceRegistry[i].deviceType.length() > 0 &&
            deviceRegistry[i].ipAddress == ip)
        {
            if (deviceRegistry[i].isActive)
            {
                return SF_HEARTLINK_ERROR_DEVICE_ACTIVE;
            }
            else
            {
                return SF_HEARTLINK_ERROR_DEVICE_INACTIVE;
            }
        }
    }

    return SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND;
}

// 检查指定MAC地址的设备是否活跃
SF_HeartLink_Error HeartLink::isMACActive(const String &mac)
{
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        if (deviceRegistry[i].deviceType.length() > 0 &&
            deviceRegistry[i].macAddress == mac)
        {
            if (deviceRegistry[i].isActive)
            {
                return SF_HEARTLINK_ERROR_DEVICE_ACTIVE;
            }
            else
            {
                return SF_HEARTLINK_ERROR_DEVICE_INACTIVE;
            }
        }
    }

    return SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND;
}