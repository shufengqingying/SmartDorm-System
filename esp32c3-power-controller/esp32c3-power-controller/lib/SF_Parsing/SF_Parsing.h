#ifndef SF_Parsing_H_
#define SF_Parsing_H_
#include <arduino.h>

// 如果统一的配置头文件 SF_Config.h 存在，则使用其中的定义，否则使用默认值
#ifndef SF_PARSING_MAX_DATA_COUNT
// 如果没有统一的配置头文件，将使用默认的配置定义数据缓冲区的数量
#define SF_PARSING_MAX_DATA_COUNT 100
#endif

#define interrupt_time_set 10    // 定义中断的无响应跳出时间，单位ms
#define Text_Maximum_Length 100  // 定义接收的字符串最大长度
#define Number_Maximum_Length 10 // 定义接收的数值数据最大长度
#define BufferLong 100           // 定义环形缓冲区大小

class SFParsing
{
private:
  /* ---储存用于识别的字符串
    "T":{"0":"Hello"}     文本
  */
  // [0]" [1]T [2]N [3]{ [4]: [5]} [6]\ [7]S [8] [9]
  uint8_t KeyArray[10] = {34, 84, 78, 123, 58, 125, 92, 83};
  String ArrayIndex;                                         // 用于临时储存数组索引位置
  String Sign;                                               // 用于储存开头的索引
  uint8_t escapeFlag;                                        // 用于判断是否是转义字符"\"
  uint8_t Search_State;                                      // 用于返回读取状态
  uint16_t CommandType = 1;                                  // 用于switch语句转跳
  uint16_t Nmubwe_Text_Number;                               // 用于记录已经添加的数据的长度
  uint8_t IsInterruptEnabled = 0;                            // 用于开启中断数据接收模式,1为开启软件中断
  uint32_t old_millis_time = 0;                              // 用于记录中断的开启时间
  uint32_t set_millis_time = interrupt_time_set;             // 用于判断响应时间
  void (*ExternalCallbackFunction)(uint16_t i, String sign); // 回调函数的指针
  void (*Detection_CB)();                                    // 用于主动刷新获取数据
  void Processing_data();                                    // 将数据从缓存转移到数据
  uint16_t ReadPointer;                                      // 环形缓冲区读取指针
  uint16_t WritePointer;                                     // 环形缓冲区写入指针的位置
  uint8_t Circular_Buffer__[BufferLong];                     // 环形缓冲区

  String Data[SF_PARSING_MAX_DATA_COUNT]; // 建立数据对象，0位置用于缓冲

public:
  uint8_t isReadRingBuffer; // 1时可以读取环形缓冲区
  // 回调函数，是否开启软件中断模式
  void begin(void (*Detection_cb)(), void (*P_change)(uint16_t i, String sign), uint8_t function);
  void begin(void (*Detection_cb)(), void (*P_change)(uint16_t i, String sign));
  void begin(void (*Detection_cb)(), uint8_t function);
  void begin(void (*Detection_cb)());
  // 获取字符串
  String ReadString(uint16_t data);
  // 获取整数
  unsigned long int ReadInt(uint16_t data);
  // 获取小数
  float ReadFloat(uint16_t data);
  // 获取负数
  signed long int ReadNegative(uint16_t data);

  // 循环检测
  void run();
  // 解析数据
  uint8_t get(uint8_t data);
  // 往环形缓冲区添加数据
  void pushCircularBuffer(String data);
  void pushCircularBuffer(const char *data);
  // 读取环形缓冲区数据
  uint8_t readCircularBuffer();
  SFParsing() // 构造函数
      : ExternalCallbackFunction(NULL)
  {
  } // 初始化 P_callback 为 NULL
};

extern SFParsing sf_parse; // 声明类

/*******
---------
  SFQY:
  2024-12-1
  减少了异步接收下，错误信息不能连续读取的问题，如"T":"T":{"1":"Hello"}
  2024-12-7
  增加了环形缓冲区、" 字符转义识别和主动软件中断功能
  2024-12-23
  删除了Keep函数
  2025-2-22
  删除了"N":{...的识别
  2025-3-15
  增加了"N","S"索引功能,并且修改了回调函数的类型
  2025-4-17
  增加了串口空闲接收全部字符的功能
  2025-4-19
  将索引字符数量从3个提升至26个大写字母
  2025-5-10
  统一命名类名称,即sf_parse
  2026-1-12
  添加了统一的配置头文件支持

  B站主页链接：【疏风轻影的个人空间-哔哩哔哩】 https://b23.tv/c9Fy7Dj 按住Ctrl+单击打开
  QQ群：疏风的嵌入式交流群【378338535】 答案：疏风
*/

#endif
