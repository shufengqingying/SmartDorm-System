#include "SF_FlashTable.h"

SFFlashTable sf_table;

void SFFlashTable::begin()
{
    /////////////////初始化文件系统/////////////////
    // 启动SPIFS
    if (!FFat.begin())
    {
        Serial.println("SFFlashTable -> FFat Mount Failed");
        return;
    }
    else
    {
        Serial.println("SFFlashTable -> Start Success");
    }

    /////////////////查询目录和文件/////////////////

    // 如果不能打开或者不是有效的文件夹地址，则创建一个文件，最后得知SPIFFS没有文件夹功能，但是不影响程序，所以保留
    File root = FFat.open(csv_document_root);
    if (!root || !root.isDirectory())
    {
        // 打开失败或者不是有效目录
    }

    /////////////////校验文件信息/////////////////

    Serial.println("SFFlashTable -> read file");

    File file = root.openNextFile();
    uint8_t file_State = 0;          // 找到文件
    uint8_t file_State_buffer = 0;   // 找到缓存文件
    uint8_t file_State_old_data = 0; // 找到重命名的缓存文件

    while (file)
    {
        if (!file.isDirectory())
        { // 确保这是一个文件，而不是目录
            const char *filename_ = csv_filename_data.c_str();
            const char *filename_buffer = csv_filename_buffer.c_str();
            const char *filename_ole_buffer = csv_filename_old_buffer.c_str();

            // 合成文件路径+名称
            String fullPath = csv_document_root + file.name();

            if (fullPath == filename_)
            {
                file_State = 1; // 成功找到文件
                Serial.println("SFFlashTable -> find data file");
            }
            else if (fullPath == filename_buffer)
            {
                file_State_buffer = 1; // 找到缓存文件
                Serial.println("SFFlashTable -> fine buffer file");
            }
            else if (fullPath == filename_ole_buffer)
            {
                file_State_old_data = 1;
                Serial.println("SFFlashTable -> find old data");
            }
        }
        file = root.openNextFile(); // 寻找下一个文件直到全部读取完
    }

    /////////////////异常文件信息处理/////////////////

    // 如果数据文件缺失但是旧的数据文件存在，那么将旧的数据文件还原
    if (!file_State && file_State_old_data)
    {
        Serial.println("SFFlashTable -> rename old dada return");
        // 将待删除的临时文件重命名为源数据文件
        renameFileString(csv_filename_old_buffer, csv_filename_data);
        Serial.println("SFFlashTable -> rename sucess");
    }
    else
    {
        // 如果没有找到文件则创建文件
        if (!file_State)
        {
            Serial.println("SFFlashTable -> not found data");
            creat_file();
        }
    }

    // 如果另外两个文件存在，就删除
    if (file_State_buffer)
    {
        Serial.println("SFFlashTable -> del buffer data");
        deleteFileString(csv_filename_buffer);
    }
    if (file_State_old_data)
    {
        Serial.println("SFFlashTable -> del old data");
        deleteFileString(csv_filename_old_buffer);
    }

    /////////////////校验文件是否损坏/////////////////

    //  如果文件存在，就校验文件是否损坏如果损坏则重建文件
    if (file_State)
    {
        Serial.println("SFFlashTable -> examine file");

        // 读取文件字符串
        String data = readFileString(csv_filename_data);
        String line2 = "";
        uint8_t state_file_bade = 0; // 判断文件是否损坏

        for (uint16_t b = 0; b < data.length(); b++)
        {
            if (data[b] == '\n')
            { // 对比CSV表的头部校验信息
                line2 += "\n";
                if (line2 == fine_head_TipText)
                {
                    state_file_bade = 1;
                    Serial.println("SFFlashTable -> file damage");
                }
                break;
            }
            else
            {
                line2 += data[b];
            }
        }

        // 如果文件头部信息不一致则重新创建文件
        if (!state_file_bade)
        {
            Serial.println("SFFlashTable -> creat file");
            creat_file();
        }
        Serial.println("SFFlashTable -> file complete");
    }

    /////////////////读取文件信息/////////////////

    Serial.println("SFFlashTable -> read file");

    getdata(); // 获取文件信息
}

void SFFlashTable::creat_file()
{
    String data = fine_head_TipText; // 头部信息已经自带换行
    for (int i = 0; i < SF_FLASH_TABLE_BUFFER_LENGTH; i++)
    {
        data += (String)(i + 1) + ",";
    }
    // 向文件系统写入初始信息
    writeFileString(csv_filename_data.c_str(), data.c_str());

    Serial.println("SFFlashTable -> data file creat success");
}

void SFFlashTable::getdata()
{
    /////////////////读取文件信息/////////////////

    String data = readFileString(csv_filename_data);
    data.replace("\n", ","); // 将换行符替换为空字符串

    /////////////////解析文件信息/////////////////

    int idx = 0;
    String token = "";
    uint8_t found___ = 0;
    for (size_t i = 0; i < data.length() + 1; i++)
    {
        // 寻找转义字符
        if (data[i] == '\\')
        {
            // Serial.println("找到转义字符");
            found___ = 1;
            continue; // 跳过本次循环
        }
        // 将,号加入字符串
        else if (found___ == 1)
        {
            found___ = 0;
            token += data[i];
            // Serial.println(',');
        }
        else if (data[i] == ',')
        {
            BufferData[idx++] = token;
            token = "";
        }
        else
        {
            {
                token += data[i];
            }
        }
    }
    Serial.println("SFFlashTable -> read file data success"); // 输出读取到的文件内容
}

// 读取并且返回字符串数据
String SFFlashTable::readString(uint16_t number)
{
    if (number > SF_FLASH_TABLE_BUFFER_LENGTH)
    {
        Serial.print(number);
        Serial.println("SFFlashTable -> Index out of bounds!");
        return "-1"; // 返回错误信息
    }
    else
    {
        String A = BufferData[number];
        A.replace("\\,", ","); // 将 , 号转义复原
        return A;              // 返回对应的字符串
    }
}

// 读取并返回 int 类型的重载函数
int SFFlashTable::readInt(uint16_t number)
{
    if (number > SF_FLASH_TABLE_BUFFER_LENGTH)
    {
        Serial.print(number);
        Serial.println("SFFlashTable -> Index out of bounds!");
        return -1;
    }

    String value = BufferData[number];

    // 检查字符串是否为数字
    for (char c : value) // 遍历字符串
    {
        if (c < '0' || c > '9')
        {
            Serial.print(number);
            Serial.println("SFFlashTable -> read Int data failed");
            return -1;
        }
    }
    return value.toInt(); // 将有效数字字符串转换为 int
}

// 处理 String 类型
uint8_t SFFlashTable::write(uint16_t number, String data)
{
    if (number <= SF_FLASH_TABLE_BUFFER_LENGTH)
    {
        data.replace(",", "\\,"); // 将 , 号转义
        data.replace("\n", "");   // 将换行符替换为空字符串
        data.trim();              // 去除开头和结尾的空字符和换行
        BufferData[number] = data;
        Serial.print("替换后的字符为:");
        Serial.println(BufferData[number]);
    }
    else
    {
        Serial.print(number);
        Serial.println("SFFlashTable -> Index out of bounds!");
        return 0;
    }
    return 1;
}

// 处理 char[] 类型
uint8_t SFFlashTable::write(uint16_t number, const char *data)
{
    if (number < SF_FLASH_TABLE_BUFFER_LENGTH + 1)
    {
        BufferData[number] = String(data);      // 将 char* 转换为 String
        BufferData[number].replace("\n", "");   // 将换行符替换为空字符串
        BufferData[number].replace(",", "\\,"); // 将 , 号转义
        BufferData[number].trim();              // 去除开头和结尾的空字符和换行
    }
    else
    {
        Serial.print(number);
        Serial.println("SFFlashTable -> Index out of bounds!");
        return 0;
    }
    return 1;
}

// 处理 int 类型
uint8_t SFFlashTable::write(uint16_t number, int data)
{
    if (number < SF_FLASH_TABLE_BUFFER_LENGTH + 1)
    {
        BufferData[number] = String(data); // 将 int 转换为 String
    }
    else
    {
        Serial.print(number);
        Serial.println("SFFlashTable -> Index out of bounds!");
        return 0;
    }
    return 1;
}

void SFFlashTable::format()
{
    // Serial.println("正在格式化 SPIFFS...");
    // if (FFat.format())
    // {
    //     Serial.println("SPIFFS格式化成功！");
    // }
    // else
    // {
    //     Serial.println("SPIFFS格式化失败！");
    // }
}

void SFFlashTable::save()
{
    /////////////////将数据写入缓存文件/////////////////

    String data = ""; // 用于存储最终结果的字符串
    int count = 0;    // 计数器，用于跟踪已经添加的元素数量

    // 遍历数组 BufferData 中的元素
    for (int i = 0; i <= SF_FLASH_TABLE_BUFFER_LENGTH; i++)
    {
        // 将当前元素添加到 data
        data += BufferData[i];

        if (i == 0)
        {
            // 第一行插入换行
            data += '\n';
        }
        else if (count == 10)
        {
            // 每隔10个元素加入换行
            count = 0;
            data += '\n';
        }
        else
        {
            data += ',';
        }

        // 每添加了 10 个元素，插入换行符
        count++;
    }

    // Serial.println("将要写入的数据为");
    // Serial.println(data);
    writeFileString(csv_filename_buffer, data);

    /////////////////重命名缓存并且替换源数据/////////////////

    // 将源数据文件重命名为待删除的临时文件
    renameFileString(csv_filename_data, csv_filename_old_buffer);
    Serial.println("SFFlashTable -> file data rename success");

    // 将缓存件重命名为数据文件
    renameFileString(csv_filename_buffer, csv_filename_data);
    Serial.println("SFFlashTable -> file buffer rename success");

    // 删除重命名后的数据源文件
    deleteFileString(csv_filename_old_buffer);
    Serial.println("SFFlashTable -> old data del success");
}

void SFFlashTable::writeFileString(String path, String message)
{
    SFFLASH_WRITE_FILE(FFat, path, message);
}

String SFFlashTable::readFileString(String path)
{
    return SFFLASH_READ_FILE(FFat, path);
}

void SFFlashTable::renameFileString(String path1, String path2)
{
    SFFLASH_RENAME_FILE(FFat, path1, path2);
}

void SFFlashTable::deleteFileString(String path)
{
    SFFLASH_DELETE_FILE(FFat, path);
}
