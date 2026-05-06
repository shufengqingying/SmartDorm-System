#include "SF_Parsing.h"

SFParsing sf_parse; // 声明类

void SFParsing::begin(void (*Detection_cb)(), void (*Callback)(uint16_t i,String sign), uint8_t function)
{
  // 检测绑定函数是否为空
  if (Detection_cb == NULL)
  {
    Serial.println("SFParse -> Please bind the detection callback function");
  }
  else
  {
    Detection_CB = Detection_cb; // 传递检测函数指针
  }
  IsInterruptEnabled = function;
  ExternalCallbackFunction = Callback;
}
void SFParsing::begin(void (*Detection_cb)(), void (*Callback)(uint16_t i,String sign))
{
  // 检测绑定函数是否为空
  if (Detection_cb == NULL)
  {
    Serial.println("SFParse -> Please bind the detection callback function");
  }
  else
  {
    Detection_CB = Detection_cb; // 传递检测函数指针
  }
  IsInterruptEnabled = true; // 默认开启中断
  ExternalCallbackFunction = Callback;
}
void SFParsing::begin(void (*Detection_cb)(), uint8_t function)
{
  // 检测绑定函数是否为空
  if (Detection_cb == NULL)
  {
    Serial.println("SFParse -> Please bind the detection callback function");
  }
  else
  {
    Detection_CB = Detection_cb; // 传递检测函数指针
  }
  IsInterruptEnabled = function;
  ExternalCallbackFunction = NULL;
}
void SFParsing::begin(void (*Detection_cb)())
{
  // 检测绑定函数是否为空
  if (Detection_cb == NULL)
  {
    Serial.println("SFParse -> Please bind the detection callback function");
  }
  else
  {
    Detection_CB = Detection_cb; // 传递检测函数指针
  }
  IsInterruptEnabled = true;
  ExternalCallbackFunction = NULL;
}

String SFParsing::ReadString(uint16_t data)
{
  if (data > SF_PARSING_MAX_DATA_COUNT)
  {
    Serial.println("SFParse -> position too long");
    return "";
  }
  else
  {
    return Data[data];
  }
}

unsigned long int SFParsing::ReadInt(uint16_t data)
{
  if (data > SF_PARSING_MAX_DATA_COUNT)
  {
    Serial.println("SFParse -> position too long");
    return 0;
  }
  else
  {
    return Data[data].toInt();
  }
}

float SFParsing::ReadFloat(uint16_t data)
{
  if (data > SF_PARSING_MAX_DATA_COUNT)
  {
    Serial.println("SFParse -> position too long");
    return 0;
  }
  else
  {
    return Data[data].toFloat();
  }
}

signed long int SFParsing::ReadNegative(uint16_t data)
{
  if (data > SF_PARSING_MAX_DATA_COUNT)
  {
    Serial.println("SFParse -> position too long");
    return 0;
  }
  else
  {
    return Data[data].toFloat();
  }
}

uint8_t SFParsing::get(uint8_t data)
{
  Search_State = 0;
  switch (CommandType)
  {
  case 1:
    // 寻找标识符"
    if (data == KeyArray[0])
    {
      CommandType = 2;  // 进入下一级选择
      Search_State = 2; // 继续
      Sign = "";        // 清空索引
    }
    else
    {
      Search_State = 0; // 错误
    }
    break;

  case 2:
    // 寻找数据类型符,索引
    // if (data == KeyArray[1] || data == KeyArray[2] || data == KeyArray[7]) // 寻找提示字符
    if (data >= 'A' && data <= 'Z') // 寻找提示字符,全英文
    {
      Sign += (char)data;      // 储存索引
      CommandType = 3;  // 进入下一级选择
      Search_State = 2; // 继续
    }
    // 如果错误信息为 " 则直接开始下一条信息的判断
    else if (data == KeyArray[0])
    {
      Search_State = 0; // 错误
      // Serial.println("进入二级判断");
      CommandType = 2; // 进行下一条信息的判断
    }
    else
    {
      Search_State = 0; // 错误
      CommandType = 1;  // 返回首级选择
    }
    break;

  case 3:
    // 寻找标识符"
    if (data == KeyArray[0])
    {
      Search_State = 2; // 继续
      CommandType = 4;  // 进入下一级选择
    }
    else
    {
      Search_State = 0; // 错误
      CommandType = 1;  // 进入首级选择
    }

    break;

  case 4:
    // 寻找标识符 :
    if (data == KeyArray[4])
    {
      Search_State = 2; // 继续
      CommandType = 5;  // 进入下一级选择
    }
    // 如果错误信息为 " 则直接开始下一条信息的判断
    else if (data == KeyArray[0])
    {
      Search_State = 0; // 错误
      // Serial.println("进入二级判断");
      CommandType = 2; // 进行下一条信息的判断
    }
    else
    {
      Search_State = 0; // 错误
      CommandType = 1;  // 进入首级选择
    }
    break;

  case 5:
    // 寻找标识符{
    if (data == KeyArray[3])
    {
      Search_State = 2; // 继续
      CommandType = 6;  // 进入下一级选择
    }
    // 如果错误信息为 " 则直接开始下一条信息的判断
    else if (data == KeyArray[0])
    {
      Search_State = 0; // 错误
      // Serial.println("进入二级判断");
      CommandType = 2; // 进行下一条信息的判断
    }
    else
    {
      Search_State = 0; // 错误
      CommandType = 1;  // 进入首级选择
    }

    break;

  case 6:
    // 寻找标识符"
    if (data == KeyArray[0])
    {
      ArrayIndex = "";  // 清空数组索引缓存准备开始读取
      Search_State = 2; // 继续
      CommandType = 7;  // 进入下一级选择
    }
    else
    {
      Search_State = 0; // 错误
      CommandType = 1;  // 进入首级选择
    }

    break;

  case 7:
    // 开始读取数组索引
    //  寻找结束标识符"
    if (data == KeyArray[0])
    {
      if (ArrayIndex.toInt() > SF_PARSING_MAX_DATA_COUNT)
      {
        Search_State = 0; // 错误
        CommandType = 1;  // 进入首级选择
        Serial.println("SFParse -> case 7: The position array index is too long");
      }
      else
      {
        Search_State = 2; // 继续
        CommandType = 8;  // 进入下一级选择
      }
    }
    else if (data >= 48 && data <= 57) // 判断字符是否属于0-9
    {
      Search_State = 2; // 继续
      ArrayIndex += char(data);
    }
    else
    {
      Search_State = 0; // 错误
      CommandType = 1;  // 进入首级选择
    }

    break;

  case 8:
    // 寻找标识符 :
    if (data == KeyArray[4])
    {
      Search_State = 2;       // 继续
      CommandType = 9;        // 进入下一级选择
      Data[0] = "";           // 清空缓存准备读取数据
      Nmubwe_Text_Number = 0; // 清空数据长度
    }
    // 如果错误信息为 " 则直接开始下一条信息的判断
    else if (data == KeyArray[0])
    {
      Search_State = 0; // 错误
      // Serial.println("进入二级判断");
      CommandType = 2; // 进行下一条信息的判断
    }
    else
    {
      Search_State = 0; // 错误
      CommandType = 1;  // 进入首级选择
    }

    break;

  case 9:
    // 寻找标识符"
    if (data == KeyArray[0])
    {
      Search_State = 2; // 继续
      CommandType = 10; // 进入下一级选择
      escapeFlag = 0;
    }
    else
    {
      Search_State = 0; // 错误
      CommandType = 1;  // 进入首级选择
    }
    break;

  case 10:
    // 开始读取文本数据
    // 寻找数据结束标识符 "
    if (data == KeyArray[0] && escapeFlag == 0)
    {
      // 如果没遇到转义字符，直接结束
      Search_State = 2; // 继续
      CommandType = 11; // 进入下一级选择
    }
    else if (data != KeyArray[0] && escapeFlag == KeyArray[6])
    {
      escapeFlag = 0;
      // Serial.println("found only \\ ");
      // 如果转义字符后一位不是 " 则写入转义字符
      Data[0] += char(KeyArray[6]);
      Nmubwe_Text_Number++;

      // 把当前字符也写上
      Data[0] += char(data);
      Nmubwe_Text_Number++;
      Search_State = 2; // 继续
    }
    // 寻找转义字符"\"
    else if (data == KeyArray[0] && escapeFlag == KeyArray[6])
    {
      escapeFlag = 0;
      // Serial.println("found \\ and \" ");
      // 如果转义字符后是 " 则只写入 "
      Data[0] += char(data);
      Nmubwe_Text_Number++;

      Search_State = 2; // 继续
    }
    else
    {
      // 如果超出最大接收长度
      if (Nmubwe_Text_Number < Text_Maximum_Length) // 如果需要判断是否属于ACS字符字母大小写和数字 ((data >= 65 && data <= 90) || (data >= 97 && data <= 122) || (data >= 48 && data <= 57)) &&
      {
        // 寻找转义字符 "\"
        if (data == KeyArray[6] && escapeFlag == 0)
        {
          // Serial.println("found \\ ");
          Search_State = 2; // 继续
          escapeFlag = data;
        }
        else
        {
          Search_State = 2; // 继续
          Data[0] += char(data);
          Nmubwe_Text_Number++;
        }
      }
      else
      {
        Serial.println("SFParse -> Data too long");
        Search_State = 0; // 错误
        CommandType = 1;
      }
    }
    break;

  case 11:
    // 寻找数据结束标识符 }
    if (data == KeyArray[5])
    {
      Processing_data();
      Search_State = 1; // 结束
      CommandType = 1;  // 进入下一级选择
    }
    // 如果错误信息为 " 则直接开始下一条信息的判断
    else if (data == KeyArray[0])
    {
      Search_State = 0; // 错误
      // Serial.println("进入二级判断");
      CommandType = 2; // 进行下一条信息的判断
    }
    else
    {
      Search_State = 0; // 错误
      CommandType = 1;
    }

    break;
  }
  return Search_State;
}

void SFParsing::Processing_data()
{
  // 将缓存区的字符串转移到数据
  Data[ArrayIndex.toInt()] = Data[0];
}

void SFParsing::run()
{
  Search_State = 254;
  // 调用检测函数
  Detection_CB();

  // 如果值改变说明已经读取到数据
  if (Search_State != 254)
  {
    // 准备进入软中断,开启功能和接收到继续读取的信息后才会进入
    if (IsInterruptEnabled && Search_State == 2)
    {
      old_millis_time = millis(); // 记录中断的开启时间
      while (1)
      {
        Search_State = 0;
        Detection_CB(); // 继续搜索数据
        switch (Search_State)
        {
        case 0:
          // Serial.println("不是有效字符");
          break;
        case 1:
          // Serial.println("接收完成数据");
          ExternalCallbackFunction(ArrayIndex.toInt(),Sign); // 调用回调函数
          Sign = "";
          return;
        case 2:
          old_millis_time = millis(); // 重置记录中断的开启时间
          // Serial.println("已经重置时间");
          break;
        }

        if ((millis() - old_millis_time) >= set_millis_time)
        {
          Serial.println("SFParse -> time out");
          CommandType = 1; // 重置读取
          break;
        }
      }
    }
    else
    {
      switch (Search_State)
      {
      case 0:
        // Serial.println("不是有效字符");
        break;
      case 1:
        // Serial.println("接收完成数据");
        ExternalCallbackFunction(ArrayIndex.toInt(),Sign); // 调用回调函数,传入数据和索引字符
          Sign = "";
          return;
      }
    }
  } // endif
} // endfunction

void SFParsing::pushCircularBuffer(const char *data)
{
  for (unsigned int i = 0; data[i] != '\0'; i++)
  {
    Circular_Buffer__[WritePointer] = (uint8_t)data[i];
    if (WritePointer >= BufferLong - 1)
    {
      WritePointer = 0;
    }
    else
    {
      WritePointer++;
    }
  }
  isReadRingBuffer = 1;
}

void SFParsing::pushCircularBuffer(String data)
{
  for (unsigned int i = 0; i < data.length(); i++)
  {
    Circular_Buffer__[WritePointer] = (uint8_t)data[i];
    if (WritePointer >= BufferLong - 1)
    {
      WritePointer = 0;
    }
    else
    {
      WritePointer++;
    }
  }
  isReadRingBuffer = 1;
}

uint8_t SFParsing::readCircularBuffer()
{
  uint8_t data = 0;
  if (Circular_Buffer__[ReadPointer] != '\0')
  {
    // 输出读取到的环形缓冲区字符
    data = Circular_Buffer__[ReadPointer];

    // 这句要放在读取语句的后面
    Circular_Buffer__[ReadPointer] = '\0'; // 重置读取过的区域
    ReadPointer++;
  }
  else
  {
    // 当前字符为0，关闭读取
    isReadRingBuffer = 0;
  }
  // 如果下一个字符等于0，关闭读取
  if (Circular_Buffer__[ReadPointer] == '\0')
  {
    isReadRingBuffer = 0;
  }

  // 环形缓冲区重置
  if (ReadPointer >= BufferLong)
  {
    ReadPointer = 0;
  }

  return data;
}
