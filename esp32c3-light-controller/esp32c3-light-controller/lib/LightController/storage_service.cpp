#include "light_controller.h"
#include "SF_FlashTable.h"
#include "SF_Parsing.h"

/* 灯控模块数据储存位置表 需要在头文件同步添加
语音模块设置数据 1-10
1    是否执行上电播报 值: 1 0
2    语音助手音量     值: 1-7

外设模块设置数据 11-25
11   是否翻转舵机开关时的控制方向 值: 0 1

点灯科技设置  26-35
26   是否启用点灯科技

网络相关设置 36-39
36   是否连接主控模块的AP热点进行通讯  值: 0 1
37   是否连接WiFi                    值: 0 1

其他数据...
*/

#if 1 // Flash Table 串口指令表 commandId(40-43) commandSign(D)
// 保存数据numbe到位置  先输入数据"D":{"40":"Hello"} 再保存"D":{"41":"1"}
// 查询数据位                    "D":{"42":"1"}
// 遍历数据                      "D":{"43":""}
// 保存数据                      "D":{"44":""}
// 从Flash刷新数据到本地          "D":{"45":""}
#endif

#if 1 // 文件系统操作表 FFAT 文件操作 commandId(60-79) commandSign(S)
// 基本文件操作 60 - 69
// 60: 用于存放临时信息
// 61: 读取任意文件        "S":{"61":"/hello.txt"}
// 62: 删除任意文件        "S":{"62":"/hello.txt"}
// 63: 查询目录            "S":{"63":""}
// 64: 重命名文件            命名为"S":{"60":"/a.txt"}要命名的文件"S":{"64":"/hello.txt"}
// 65: 创建并且写入文件信息            要写入的信息"S":{"60":"hello word"}写入的文件"S":{"65":"/hello.txt"}

// 空间信息 70 - 74
// 70: 获取存储空间信息     "S":{"70":""}  // 返回总空间/已用空间
// 71: 获取程序空间信息     "S":{"71":""}  // 返回RAM使用情况

// 其他系统操作 75 - 79
// 75:
// 76: 挂载FFat文件系统      "S":{"76":""}
// 77: 解除FFat挂载         "S":{"77":""}
// 78: 格式化FFat文件系统    "S":{"78":""}
// 79: 重启ESP32            "S":{"79":""}
#endif

// 执行文件系统操作 commandId=60-80 commandSign=S
void handleFileSystemOp(FileSystemCmd commandId, String commandSign)
{
    // 执行文件系统操作
    if (commandSign == "S")
    {
#if 1 //==--==|60 - 69|==--==//
      // 读取任意文件
        if (commandId == FS_READ_FILE)
        {
            Serial.println(readFile(FFat, sf_parse.ReadString(FS_READ_FILE).c_str()));
        }
        // 删除文件
        else if (commandId == FS_DELETE_FILE)
        {
            deleteFile(FFat, sf_parse.ReadString(FS_DELETE_FILE).c_str());
        }
        // 查询目录
        else if (commandId == FS_LIST_DIR)
        {
            listDir(FFat, "/", 1); // 查询根目录 层级1
        }
        // 重命名文件
        else if (commandId == FS_RENAME_FILE)
        {
            renameFile(FFat, sf_parse.ReadString(FS_RENAME_FILE).c_str(), sf_parse.ReadString(FS_TEMP_BUFFER).c_str());
        }
        // 创建并且写入文件信息
        else if (commandId == FS_CREATE_WRITE)
        {
            writeFile(FFat, sf_parse.ReadString(FS_CREATE_WRITE).c_str(), sf_parse.ReadString(FS_TEMP_BUFFER).c_str());
        }
#endif //==--==|60 - 69|==--==//

#if 1 //==--==|70 - 75|==--==//
      // 获取存储空间信息
        else if (commandId == FS_GET_STORAGE)
        {
            // 获取存储空间信息
            // 返回总空间/已用空间
            // 获取程序的总Flash大小和已用空间
            unsigned long totalFlash = ESP.getFlashChipSize();        // 总Flash大小
            unsigned long sketchSize = ESP.getSketchSize();           // 程序使用的Flash大小
            unsigned long freeSketchSpace = ESP.getFreeSketchSpace(); // 程序剩余可用的Flash空间

            // 将字节转换为MB和bit
            float totalFlashMB = totalFlash / (1024.0 * 1024.0); // MB
            long totalFlashBits = totalFlash * 8;                // bit

            float sketchSizeMB = sketchSize / (1024.0 * 1024.0); // MB
            long sketchSizeBits = sketchSize * 8;                // bit

            float freeSketchSpaceMB = freeSketchSpace / (1024.0 * 1024.0); // MB
            long freeSketchSpaceBits = freeSketchSpace * 8;                // bit

            // 输出结果
            Serial.printf("All Flash Size: %.2f MB / %ld bit\n", totalFlashMB, totalFlashBits);
            Serial.printf("Program Flash Space Used: %.2f MB / %ld bit\n", sketchSizeMB, sketchSizeBits);
            Serial.printf("Free Program Flash Space: %.2f MB / %ld bit\n", freeSketchSpaceMB, freeSketchSpaceBits);
        }
        else if (commandId == FS_GET_MEMORY)
        {
            // 获取Flash总大小，单位为字节
            unsigned long flashSize = ESP.getFlashChipSize();

            // 固定ESP8266的总RAM大小，单位为字节
            unsigned long totalRAM = 520 * 1024; // 80KB总RAM

            // 获取RAM剩余大小，单位为字节
            unsigned long freeHeap = ESP.getFreeHeap();

            // 将字节转换为MB、KB和bit
            float flashSizeMB = flashSize / (1024.0 * 1024.0); // MB
            long flashSizeBits = flashSize * 8;                // bit

            float totalRAMKB = totalRAM / 1024.0; // KB
            long totalRAMBits = totalRAM * 8;     // bit

            float freeHeapKB = freeHeap / 1024.0; // KB
            long freeHeapBits = freeHeap * 8;     // bit

            // 输出结果
            Serial.printf("All Total Flash Memory: %.2f MB / %ld bit\n", flashSizeMB, flashSizeBits);
            Serial.printf("All Total RAM: %.2f KB / %ld bit\n", totalRAMKB, totalRAMBits);
            Serial.printf("Free RAM: %.2f KB / %ld bit\n", freeHeapKB, freeHeapBits);
        }
#endif //==--==|70 - 75|==--==//

#if 1 //==--==|76 - 79|==--==//
      // 挂载FFat文件系统
        else if (commandId == FS_MOUNT_FS)
        {
            Serial.println("正在挂载FFat文件系统...");
            if (FFat.begin())
            {
                Serial.println("FFat文件系统挂载成功");
            }
            else
            {
                Serial.println("FFat文件系统挂载失败");
            }
        }
        // 解除FFat挂载
        else if (commandId == FS_UNMOUNT_FS)
        {
            // 解除FFat挂载
            Serial.println("正在解除FFat文件系统挂载...");
            FFat.end();
            Serial.println("FFat文件系统挂载已解除");
        }
        // 格式化FFat文件系统
        if (commandId == FS_FORMAT_FS)
        {
            Serial.println("正在格式化FFat文件系统...");
            if (FFat.format())
            {
                Serial.println("FFat文件系统格式化成功");
            }
            else
            {
                Serial.println("FFat文件系统格式化失败");
            }
        }
        // 重启ESP32
        else if (commandId == FS_REBOOT_DEVICE)
        {
            // 重启ESP32
            Serial.println("正在重启ESP32...");
            ESP.restart();
        }
#endif //==--==|76 - 79|==--==//
    }
}
// 执行文件操作 40-42 commandSign=D
void handleFlashTableOp(FlashTableCmd commandId, String commandSign)
{
    if (commandSign == "D")
    { // 如果读取到系统消息
        // 保存数据到指定位置
        if (commandId == FT_SAVE_TO_POS)
        {
            uint8_t k = sf_parse.ReadInt(FT_SAVE_TO_POS);
            // 保存2的数据
            Serial.printf("正在写入数据 : %s 到位置 %d\n", sf_parse.ReadString(FT_DATA_BUFFER).c_str(), k);
            if (sf_table.write(k, sf_parse.ReadString(FT_DATA_BUFFER)))
            {
                Serial.println("正在保存程序");
                sf_table.save(); // 保存
                Serial.println("正在从CSV文件刷新本地数据");
                sf_table.getdata();
                Serial.println("数据刷新成功");
            }
        }

        // 查询对应的数据
        else if (commandId == FT_QUERY_DATA)
        {
            uint8_t j = sf_parse.ReadInt(commandId);
            Serial.println("正在读取数据");
            Serial.printf("read the:%d\n", j);
            Serial.print("String数据为 ->");
            Serial.println(sf_table.readString(j));
        }

        // 执行各种文件操作
        else if (commandId == FT_TRAVERSE_ALL)
        {
            Serial.println("修改后的数组为：");
            for (int i = 0; i < flash_table_tabuffer_long + 1; i++)
            {
                if (sf_table.readString(i).length() > 0)
                {
                    Serial.print(sf_table.readString(i));
                }
                Serial.print(" ");
            }
            Serial.print("\n");
        }

        // 保存数据到文件
        else if (commandId == FT_SAVE_TO_FLASH)
        {
            Serial.println("正在保存数据到文件");
            sf_table.save(); // 保存
        }

        // 从Flash刷新数据到本地
        else if (commandId == FT_REFRESH_LOCAL)
        {
            Serial.println("正在从CSV文件刷新本地数据");
            sf_table.getdata();
            Serial.println("数据刷新成功");
        }
    } // if commandSign
}

/**
 * @brief 挂载FFat文件系统
 * @details 尝试挂载FAT分区，如果挂载失败则尝试格式化，格式化成功后重启系统
 * @note 此函数应在系统启动早期调用，确保文件系统可用
 */
bool ffat_begin()
{
    Serial.println("[FFat] 正在挂载文件系统...");

    // 尝试挂载文件系统 (false = 不自动格式化)
    if (FFat.begin(false))
    {
        // 挂载成功，显示文件系统信息
        size_t totalBytes = FFat.totalBytes();
        size_t usedBytes = FFat.usedBytes();

        Serial.printf("[FFat] 挂载成功！\n");
        Serial.printf("[FFat] 总空间: %.2f KB (%.2f MB)\n",
                      totalBytes / 1024.0, totalBytes / (1024.0 * 1024.0));
        Serial.printf("[FFat] 已用空间: %.2f KB (%.2f MB)\n",
                      usedBytes / 1024.0, usedBytes / (1024.0 * 1024.0));
        Serial.printf("[FFat] 可用空间: %.2f KB (%.2f MB)\n",
                      (totalBytes - usedBytes) / 1024.0,
                      (totalBytes - usedBytes) / (1024.0 * 1024.0));

        return true;
    }

    // 挂载失败，尝试格式化
    Serial.println("[FFat] 挂载失败！尝试格式化文件系统...");

    if (FFat.format())
    {
        Serial.println("[FFat] 格式化成功！系统将在5秒后重启...");
        Serial.println("[FFat] 请等待重启完成...");

        // 给串口输出一点时间
        delay(300);

        // 重启系统，让格式化生效
        ESP.restart();

        // ESP.restart()不会返回，这里只是为了让编译器满意
        return false;
    }
    else
    {
        Serial.println("[FFat] ✗ 格式化失败！");
        Serial.println("[FFat] ✗ 可能的原因：");
        Serial.println("[FFat]   1. 分区表配置错误");
        Serial.println("[FFat]   2. Flash芯片故障");
        Serial.println("[FFat]   3. 分区大小不匹配");

        return false;
    }
}

// 存储服务初始化
void storage_setup(void)
{
    Serial.println("[存储服务] 开始初始化...");

    // 1. 初始化FFat文件系统
    if (!ffat_begin())
    {
        Serial.println("[存储服务] 文件系统初始化失败！");
    }
    Serial.println("[存储服务] 文件系统初始化完成");

    // 初始化SF_FlashTable数据表格
    Serial.println("[存储服务] 正在初始化数据表格...");
    sf_table.begin();

    // 初始化完成，设置事件标志
    if (system_events != NULL)
    {
        xEventGroupSetBits(system_events, EVENT_STORAGE_INIT_DONE);
        Serial.println("[存储服务] 初始化完成，已通知系统");
    }
    else
    {
        // Serial.println("[存储服务] 初始化完成，但事件组未创建");
    }
}

// 存储服务更新 100ms任务
void storage_update(void)
{
    // 更新存储功能
}
