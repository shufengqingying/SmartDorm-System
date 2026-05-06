#include "network.h"           // 网络模块聚合头文件
#include "network_api.h"       // 网络模块内部 API 头文件









// 创建并明确初始化所有成员为0
NTPTime ntptime = {
    .month = 0,
    .day = 0,
    .hour = 0,
    .minute = 0,
    .weekday = 0 //
};