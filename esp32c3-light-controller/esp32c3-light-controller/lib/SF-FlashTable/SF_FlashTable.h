#ifndef SFFLASHTABLE_H
#define SFFLASHTABLE_H
#include <arduino.h>
#include "ESP32_FS.h" //整理的文件系统接口

/*
  定义数据缓冲区长度，用于建立数据缓冲区，防止频繁读写Flash
  根据需要调整此值，注意：数值过大会占用较多内存
  如果统一的配置头文件 SF_Config.h 存在，则使用其中的定义，否则使用默认值 */
#ifndef SF_FLASH_TABLE_BUFFER_LENGTH
// 如果没有统一的配置头文件，将使用默认的配置建立数据位,其中0位存储的信息为csv的完整性校验字符串
#define SF_FLASH_TABLE_BUFFER_LENGTH 120
#endif

// 格式化选项，只需要在第一次运行时开启  true和false
#define FORMAT_SPIFFS_IF_FAILED false

// 文件系统接口宏定义 这些接口定义在ESP32_FS.h中
#define SFFLASH_WRITE_FILE(fs, path, data) writeFile(fs, (path).c_str(), (data).c_str())
#define SFFLASH_READ_FILE(fs, path) readFile(fs, (path).c_str())
#define SFFLASH_RENAME_FILE(fs, src, dst) renameFile(fs, (src).c_str(), (dst).c_str())
#define SFFLASH_DELETE_FILE(fs, path) deleteFile(fs, (path).c_str())

class SFFlashTable
{

private:                                                      // 私有
    String fine_head_TipText = "System Configuration File\n"; // 新建文件时插入头部的提示词，用于校验文件是否损坏
    String BufferData[SF_FLASH_TABLE_BUFFER_LENGTH + 1];      // 用于储存临时数据，作为程序和csv文件之间的缓冲区,其中0为用于储存校验信息
public:
    String csv_document_root = "/";                      // 文件系统根目录
    String csv_filename_data = "/SF_data.csv";           // 数据文件
    String csv_filename_buffer = "/SF_data_buffer.csv";  // 缓存文件的名称
    String csv_filename_old_buffer = "/SF_data_old.csv"; // 数据文件重命名为这个后，将缓存重命名为数据文件

    // 初始化内容
    void begin();

    // 用于创建初始csv文件
    void creat_file();
    // 读取数组内容
    String readString(uint16_t number);
    int readInt(uint16_t number);
    // 从已经写入的文件中读取内容
    void getdata();
    // 格式化
    void format();
    // 写入数据
    uint8_t write(uint16_t number, String data);
    uint8_t write(uint16_t number, int data);
    uint8_t write(uint16_t number, const char *data); // 字符数组类型

    // 保存数据
    void save();

    // 文件系统接口
    void writeFileString(String path, String message);
    String readFileString(String path);
    void renameFileString(String path1, String path2);
    void deleteFileString(String path);
};

extern SFFlashTable sf_table;

/*******
---------
    SFQY:
    2024-12-9
    增加了转义字符识别和读取功能
    2025-3-16
    重新命名库.单独分离并且重构了数据接口,使用FFat示例的接口,更方便管理
    2025-8-26
    修改了指令表，增加了独立指令函数,修改对象为sf_table
    2025-8-27
    增加了两条指令,可以保存数据到文件,并且从Flash刷新数据到本地
    2025-12-2
    添加事件枚举，更改了两个库的控制字符为D和S
    2025-12-3
    添加事件枚举，更改了控制语句的名称
    2026-1-12
    添加了统一的配置头文件支持


    B站主页链接：【疏风轻影的个人空间-哔哩哔哩】 https://b23.tv/c9Fy7Dj 按住Ctrl+单击打开
    QQ群：疏风的嵌入式交流群【378338535】
*/

#endif
