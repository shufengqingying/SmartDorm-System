#ifndef ESP32_FS_H
#define ESP32_FS_H
#include <Arduino.h>
#include "FS.h"
#include "FFat.h"

// 这些接口修改自arduino ESP32库示例

// 查询目录
void listDir(fs::FS &fs, const char *dirname, uint8_t levels);
// 读取文件,重写为返回字符串
String readFile(fs::FS &fs, const char *path);
// 写文件
void writeFile(fs::FS &fs, const char *path, const char *message);
// 增加内容
void appendFile(fs::FS &fs, const char *path, const char *message);
// 重命名第一个文件为第二个名称
void renameFile(fs::FS &fs, const char *path1, const char *path2);
// 删除文件
void deleteFile(fs::FS &fs, const char *path);
// 测试输入输出速度
void testFileIO(fs::FS &fs, const char *path);

#endif