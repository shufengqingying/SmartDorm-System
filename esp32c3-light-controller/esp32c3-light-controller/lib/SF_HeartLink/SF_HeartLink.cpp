#include "SF_HeartLink.h"

HeartLink heartLink; // 声明类后,可以在外部调用，默认只有一个设备管理类

// 广播地址定义
const IPAddress HeartLink::BROADCAST_IP(255, 255, 255, 255);
const String HeartLink::BROADCAST_MAC = "FF:FF:FF:FF:FF:FF";

SF_HeartLink_Error HeartLink::inspectDevice(const char *mac, const char *ip)
{
    // 将字符串MAC转为6字节数组（如果提供）
    uint8_t macBytes[6];
    bool hasMAC = (mac != NULL);
    if (hasMAC)
    {
        sscanf(mac, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
               &macBytes[0], &macBytes[1], &macBytes[2],
               &macBytes[3], &macBytes[4], &macBytes[5]);
    }

    // 将字符串IP转为4字节数组（如果提供）
    uint8_t ipBytes[4];
    bool hasIP = (ip != NULL);
    if (hasIP)
    {
        sscanf(ip, "%hhu.%hhu.%hhu.%hhu",
               &ipBytes[0], &ipBytes[1], &ipBytes[2], &ipBytes[3]);
    }

    // 遍历设备注册表
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        bool macMatch = hasMAC ? (memcmp(deviceRegistry[i].macAddress, macBytes, 6) == 0) : true;
        bool ipMatch = hasIP ? (memcmp(deviceRegistry[i].ipAddress, ipBytes, 4) == 0) : true;

        // 提供的条件都匹配
        if (macMatch && ipMatch)
        {
            deviceRegistry[i].isActive = true;          // 标记为活跃
            deviceRegistry[i].lastHeartbeat = millis(); // 更新心跳时间
            return SF_HEARTLINK_ERROR_NONE;
        }
    }

    // 未找到匹配设备
    return SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND;
}

SF_HeartLink_Error HeartLink::addDevice(const char *mac, const char *ip, SF_HeartLink_DeviceType_t *deviceType)
{
    // 将字符串MAC转为6字节数组
    uint8_t macBytes[6];
    sscanf(mac, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
           &macBytes[0], &macBytes[1], &macBytes[2],
           &macBytes[3], &macBytes[4], &macBytes[5]);

    // 遍历设备注册表，检查是否已存在
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        if (memcmp(deviceRegistry[i].macAddress, macBytes, 6) == 0)
        {
            // 设备已存在，不做任何操作
            return SF_HEARTLINK_ERROR_NONE;
        }
    }

    // 未找到，寻找空闲位置（MAC全为0的位置）
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        uint8_t zeroMac[6] = {0};
        if (memcmp(deviceRegistry[i].macAddress, zeroMac, 6) == 0)
        {
            // 存储MAC地址
            memcpy(deviceRegistry[i].macAddress, macBytes, 6);

            // 存储IP地址（如果提供）
            if (ip != NULL)
            {
                sscanf(ip, "%hhu.%hhu.%hhu.%hhu",
                       &deviceRegistry[i].ipAddress[0],
                       &deviceRegistry[i].ipAddress[1],
                       &deviceRegistry[i].ipAddress[2],
                       &deviceRegistry[i].ipAddress[3]);
            }

            // 存储设备类型（如果提供）
            if (deviceType != NULL)
            {
                deviceRegistry[i].deviceType = *deviceType;
            }
            else
            {
                deviceRegistry[i].deviceType = DEVICE_TYPE_UNKNOWN;
            }

            return SF_HEARTLINK_ERROR_NEW_DEVICE_ADDED;
        }
    }

    return SF_HEARTLINK_ERROR_DEVICE_LIST_FULL; // 设备列表已满
}

SF_HeartLink_Error HeartLink::removeDevice(const char *mac)
{
    uint8_t macBytes[6];
    sscanf(mac, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
           &macBytes[0], &macBytes[1], &macBytes[2],
           &macBytes[3], &macBytes[4], &macBytes[5]);

    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        if (memcmp(deviceRegistry[i].macAddress, macBytes, 6) == 0)
        {
            memset(&deviceRegistry[i], 0, sizeof(HeartLinkDevice));
            return SF_HEARTLINK_ERROR_NONE;
        }
    }

    return SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND;
}

SF_HeartLink_Error HeartLink::stringToDeviceType(SF_HeartLink_DeviceType_t *deviceType, const char *typeStr)
{
    if (strcmp(typeStr, DEVICE_ALL_DEVICES) == 0)
    {
        *deviceType = DEVICE_TYPE_ALL_DEVICES;
        return SF_HEARTLINK_ERROR_NONE;
    }
    if (strcmp(typeStr, DEVICE_UNKNOWN) == 0)
    {
        *deviceType = DEVICE_TYPE_UNKNOWN;
        return SF_HEARTLINK_ERROR_NONE;
    }
    if (strcmp(typeStr, DEVICE_HOST_BOX) == 0)
    {
        *deviceType = DEVICE_TYPE_HOST_BOX;
        return SF_HEARTLINK_ERROR_NONE;
    }
    if (strcmp(typeStr, DEVICE_SERIAL_PORT_DEVICE) == 0)
    {
        *deviceType = DEVICE_TYPE_SERIAL_PORT;
        return SF_HEARTLINK_ERROR_NONE;
    }
    if (strcmp(typeStr, DEVICE_LIGHT_BOX) == 0)
    {
        *deviceType = DEVICE_TYPE_LIGHT_BOX;
        return SF_HEARTLINK_ERROR_NONE;
    }
    if (strcmp(typeStr, DEVICE_QUAD_POWER_BOX) == 0)
    {
        *deviceType = DEVICE_TYPE_QUAD_POWER_BOX;
        return SF_HEARTLINK_ERROR_NONE;
    }
    if (strcmp(typeStr, DEVICE_OUTDOOR_SENSOR_BOX) == 0)
    {
        *deviceType = DEVICE_TYPE_OUTDOOR_SENSOR;
        return SF_HEARTLINK_ERROR_NONE;
    }
    if (strcmp(typeStr, DEVICE_QUAD_POWER_BOX_HOST) == 0)
    {
        *deviceType = DEVICE_TYPE_QUAD_POWER_BOX_HOST;
        return SF_HEARTLINK_ERROR_NONE;
    }

    return SF_HEARTLINK_ERROR_INVALID_DEVICE_TYPE;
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

        // 使用广播模式发送心跳包
        result = sendToDeviceType(
            DEVICE_TYPE_ALL_DEVICES, // 广播模式
            NULL,                    // 心跳数据为空
            NULL,                    // MAC（广播模式忽略）
            NULL,                    // IP（广播模式忽略）
            0                        // 用户参数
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

SF_HeartLink_Error HeartLink::sendToDeviceType(SF_HeartLink_DeviceType_t deviceType, const char *data, const char *mac, const char *ip, int16_t userParam)
{
    if (onTransmitCB == nullptr)
    {
        return SF_HEARTLINK_ERROR_TRANSMIT_CB_NOT_SET;
    }

    // 模式1: 广播
    if (deviceType == DEVICE_TYPE_ALL_DEVICES)
    {
        return onTransmitCB(DEVICE_TYPE_ALL_DEVICES, NULL, BROADCAST_MAC.c_str(), BROADCAST_IP, 0);
    }

    bool foundAnyDevice = false;
    bool foundActiveDevice = false;
    SF_HeartLink_Error result = SF_HEARTLINK_ERROR_SEND_FAIL;

    // 转换传入的MAC/IP
    uint8_t macBytes[6];
    bool hasMAC = (mac != NULL);
    if (hasMAC)
    {
        sscanf(mac, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
               &macBytes[0], &macBytes[1], &macBytes[2],
               &macBytes[3], &macBytes[4], &macBytes[5]);
    }

    uint8_t ipBytes[4];
    bool hasIP = (ip != NULL);
    if (hasIP)
    {
        sscanf(ip, "%hhu.%hhu.%hhu.%hhu",
               &ipBytes[0], &ipBytes[1], &ipBytes[2], &ipBytes[3]);
    }

    // 遍历设备注册表
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        // 判断是否处理该设备
        bool processDevice = false;

        if (deviceType == DEVICE_TYPE_UNKNOWN)
        {
            // 模式3: 模糊匹配
            if (!deviceRegistry[i].isActive)
                continue;

            bool macMatch = hasMAC ? (memcmp(deviceRegistry[i].macAddress, macBytes, 6) == 0) : false;
            bool ipMatch = hasIP ? (memcmp(deviceRegistry[i].ipAddress, ipBytes, 4) == 0) : false;

            if ((hasMAC && macMatch) || (hasIP && ipMatch))
            {
                processDevice = true;
            }
        }
        else
        {
            // 模式2: 指定类型
            if (deviceRegistry[i].deviceType == deviceType && deviceRegistry[i].isActive)
            {
                processDevice = true;
            }
        }

        if (processDevice)
        {
            foundAnyDevice = true;
            foundActiveDevice = true;

            // 转换MAC为字符串
            char macStr[18];
            sprintf(macStr, "%02X:%02X:%02X:%02X:%02X:%02X",
                    deviceRegistry[i].macAddress[0], deviceRegistry[i].macAddress[1],
                    deviceRegistry[i].macAddress[2], deviceRegistry[i].macAddress[3],
                    deviceRegistry[i].macAddress[4], deviceRegistry[i].macAddress[5]);

            // 转换IP为IPAddress
            IPAddress ipAddr(deviceRegistry[i].ipAddress[0], deviceRegistry[i].ipAddress[1],
                             deviceRegistry[i].ipAddress[2], deviceRegistry[i].ipAddress[3]);

            // 调用传输回调函数
            SF_HeartLink_Error sendResult = onTransmitCB(
                deviceRegistry[i].deviceType, data, macStr, ipAddr, userParam);

            if (sendResult == SF_HEARTLINK_ERROR_SEND_SUCCESS && result != SF_HEARTLINK_ERROR_SEND_SUCCESS)
                result = SF_HEARTLINK_ERROR_SEND_SUCCESS;
        }
    }

    if (!foundAnyDevice)
        return SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND;
    if (!foundActiveDevice)
        return SF_HEARTLINK_ERROR_DEVICE_INACTIVE;
    return result;
}

SF_HeartLink_Error HeartLink::isMACActive(const char *mac)
{
    // 将字符串转为6字节MAC数组
    uint8_t macBytes[6];
    sscanf(mac, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
           &macBytes[0], &macBytes[1], &macBytes[2],
           &macBytes[3], &macBytes[4], &macBytes[5]);

    // 遍历设备注册表
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        // 逐字节比较MAC地址
        if (memcmp(deviceRegistry[i].macAddress, macBytes, 6) == 0)
        {
            if (deviceRegistry[i].isActive)
                return SF_HEARTLINK_ERROR_DEVICE_ACTIVE;
            else
                return SF_HEARTLINK_ERROR_DEVICE_INACTIVE;
        }
    }

    // 未找到匹配设备
    return SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND;
}

SF_HeartLink_Error HeartLink::getDeviceType(SF_HeartLink_DeviceType_t *deviceType, const char *mac)
{
    // 将字符串MAC转为6字节数组
    uint8_t macBytes[6];
    sscanf(mac, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
           &macBytes[0], &macBytes[1], &macBytes[2],
           &macBytes[3], &macBytes[4], &macBytes[5]);

    // 遍历设备注册表
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        // 找到匹配MAC，返回设备类型
        if (memcmp(deviceRegistry[i].macAddress, macBytes, 6) == 0)
        {
            *deviceType = deviceRegistry[i].deviceType;
            return SF_HEARTLINK_ERROR_NONE;
        }
    }

    // 未找到匹配设备
    return SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND;
}

SF_HeartLink_Error HeartLink::updateDeviceType(const char *mac, SF_HeartLink_DeviceType_t deviceType)
{
    uint8_t macBytes[6];
    sscanf(mac, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
           &macBytes[0], &macBytes[1], &macBytes[2],
           &macBytes[3], &macBytes[4], &macBytes[5]);

    // 遍历设备注册表
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        // 找到匹配MAC，更新设备类型
        if (memcmp(deviceRegistry[i].macAddress, macBytes, 6) == 0)
        {
            deviceRegistry[i].deviceType = deviceType;
            return SF_HEARTLINK_ERROR_DEVICE_TYPE_UPDATED;
        }
    }

    // 未找到匹配设备
    return SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND;
}

SF_HeartLink_Error HeartLink::updateDeviceIP(const char *ip, const char *mac)
{
    // 将字符串MAC转为6字节数组
    uint8_t macBytes[6];
    sscanf(mac, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
           &macBytes[0], &macBytes[1], &macBytes[2],
           &macBytes[3], &macBytes[4], &macBytes[5]);

    // 遍历设备注册表
    for (uint8_t i = 0; i < SF_HEARTLINK_MAX_DEVICE_COUNT; i++)
    {
        // 找到匹配MAC，更新IP地址
        if (memcmp(deviceRegistry[i].macAddress, macBytes, 6) == 0)
        {
            sscanf(ip, "%hhu.%hhu.%hhu.%hhu",
                   &deviceRegistry[i].ipAddress[0],
                   &deviceRegistry[i].ipAddress[1],
                   &deviceRegistry[i].ipAddress[2],
                   &deviceRegistry[i].ipAddress[3]);
            return SF_HEARTLINK_ERROR_DEVICE_IP_UPDATED;
        }
    }

    // 未找到匹配设备
    return SF_HEARTLINK_ERROR_DEVICE_NOT_FOUND;
}