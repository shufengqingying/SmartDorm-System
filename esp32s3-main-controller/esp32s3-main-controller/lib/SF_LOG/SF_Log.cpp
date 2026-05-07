#include "SF_Log.h"

#define LOG_BUFFER_SIZE 2048

static void sf_log_output(const char *level, const char *tag, const char *format, va_list args)
{
    if (level == NULL || tag == NULL || format == NULL)
    {
        return;
    }
    char buffer[LOG_BUFFER_SIZE];
    vsnprintf(buffer, sizeof(buffer), format, args);
    Serial.print("[");
    Serial.print(level);
    Serial.print("][");
    Serial.print(tag);
    Serial.print("] ");
    Serial.println(buffer);
}

void SF_Log_Init(void)
{
}

void SF_Log_Loop(void)
{
}

void SF_Log_Info(const char *tag, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    sf_log_output("I", tag, format, args);
    va_end(args);
}

void SF_Log_Warn(const char *tag, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    sf_log_output("W", tag, format, args);
    va_end(args);
}

void SF_Log_Error(const char *tag, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    sf_log_output("E", tag, format, args);
    va_end(args);
}

void SF_Log_Debug(const char *tag, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    sf_log_output("D", tag, format, args);
    va_end(args);
}