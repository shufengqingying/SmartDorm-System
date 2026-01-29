#ifndef SF_CONFIG_H
#define SF_CONFIG_H

/**
 * 配置SF_Parsing库数据缓冲区的数量
 */
#define SF_PARSING_MAX_DATA_COUNT 90

/**
 * 配置SF_HeartLink库的最大设备数量
 */
#define SF_HEARTLINK_MAX_DEVICE_COUNT 12

/**
 * 配置SF_FlashTable库的默认数据位长度，其中0位存储的信息为csv的完整性校验字符串
 */
#define SF_FLASH_TABLE_BUFFER_LENGTH 60

/*******
---------
    SFQY:
    2026-1-12
    这是一个配置头文件，用于配置其他工具库的默认参数
    必须放在其他工具库的前面包含，否则配置无效
    当此头文件存在时，其他工具库将会使用此文件定义的默认值

    B站主页链接：【疏风轻影的个人空间-哔哩哔哩】 https://b23.tv/c9Fy7Dj 按住Ctrl+单击打开
    QQ群：疏风的嵌入式交流群【378338535】
*/

#endif // SF_CONFIG_H