//
// Created by 11401 on 25-12-28.
//

#ifndef BSP_LOG_H
#define BSP_LOG_H

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif


/*用户可操作宏定义*/
#define LOG_ENABLE 1
#define LOG_LEVEL  1   /*1:开启等级打印；0：开启路径及地址等级打印*/



void my_tx(const char *string ,uint16_t size);

typedef struct log_config log_t;

/*日志系统状态*/
typedef enum log_start
{
    LOG_OK,
    LOG_ERROR,
    LOG_WARNING,
    LOG_INFO,
    LOG_DEBUG,
    LOG_FATAL,
}log_start_t;


typedef union
{
    uint8_t flaot_uint8[8];
    double flaot_data;

}u_float;

typedef struct log_config
{
    log_start_t  log_start;
    /*共用体，解决发送flaot*/
    union
    {
        uint8_t flaot_uint8[4];
        float flaot_data;

    };
    /*发送回调函数，需要用户自己实现*/
    void (*tx_callback)(const char *string ,uint16_t size);
    /*上层调用实现*/
    void (*print)(const char *string, ... );
    /*上层为实现发送float实现*/
    void (*print_float)(float data);
    /*上层为实现发送hex实现*/
    void (*print_hex)(const void *data,uint16_t size);
} log_t;

//对象实体化指针
extern log_t *my_log;
//日志初始化函数
extern log_start_t log_init(void (*tx)(const char *string ,uint16_t size));

//日志打印基础函数实现
void vofa_printf(const char *format, ...);
static void vofa_print_float(float data);
static void vofa_print_hex(const void *data ,uint16_t size);


/*-----------------------------日志实现--------------------------------*/
#if LOG_ENABLE
    #if LOG_LEVEL
        #define LOG_ENABLE_COLOR 1
    #else
        #define LOG_ENABLE_COLOR_FILE 1
    #endif
#endif

/*结束标识*/
#define COLOR_RESET   "\033[0m"
/* 颜色定义 */
#define COLOR_RED     "\033[31m"   //红色
#define COLOR_GREEN   "\033[32m"   //绿色
#define COLOR_YELLOW  "\033[33m"   //黄色
#define COLOR_BLUE    "\033[34m"   //蓝色
#define COLOR_MAGENTA "\033[35m"   //洋红
#define COLOR_CYAN    "\033[36m"   //青色
#define COLOR_WHITE   "\033[37m"   //白色

/*普通打印*/
#define LOG(fmt, ...)         vofa_printf( fmt"\n", ##__VA_ARGS__)


/* ========================= 条件编译宏 ========================= */

/*总开关*/
#if LOG_ENABLE

/*不同级别的日志*/
#if LOG_ENABLE_COLOR

/* 自定义颜色打印宏 - 基础实现 */
#define PRINT_COLOR(color ,level, fmt, ...)\
        do{\
               vofa_printf("%s[%s]  " fmt COLOR_RESET "\n",color,level,##__VA_ARGS__);\
            }while (0)

/*信息输出*/
#define LOG_INFO(fmt, ...)           PRINT_COLOR(COLOR_WHITE,"INFO",fmt, ##__VA_ARGS__)
/*错误，程序无法正常运行*/
#define LOG_FATAL(fmt, ...)           PRINT_COLOR(COLOR_RED,"FATAL",fmt, ##__VA_ARGS__)
/*错误，功能无法正常运行*/
#define LOG_ERROR(fmt, ...)       PRINT_COLOR(COLOR_MAGENTA,"ERROR",fmt, ##__VA_ARGS__)
/*警告，可能存在问题*/
#define LOG_WARNING(fmt, ...)    PRINT_COLOR(COLOR_YELLOW,"WARNING",fmt, ##__VA_ARGS__)
/*调试日志*/
#define LOG_DEBUG(fmt, ...)         PRINT_COLOR(COLOR_GREEN,"DEBUG",fmt, ##__VA_ARGS__)
/*跟踪，详细跟踪信息*/
#define LOG_TEACE(fmt, ...)          PRINT_COLOR(COLOR_BLUE,"TEACE",fmt, ##__VA_ARGS__)

#endif

/*带文件名*/
#if LOG_ENABLE_COLOR_FILE

#define __SHORT_FILE__    (strrchr(__FILE__, '/') ? (strrchr(__FILE__, '/') + 1 ) : __FILE__ )
/* 自定义颜色打印宏 - 基础实现 */
#define FILE_COLOR(color ,level, fmt, ...)\
        do{\
            vofa_printf("%s[%s]  %s:%d [%s]" fmt COLOR_RESET "\n",\
                        color,level,__SHORT_FILE__,__LINE__,__func__,##__VA_ARGS__);\
            }while (0)

    /*信息输出*/
#define LOG_INFO(fmt, ...)           FILE_COLOR(COLOR_WHITE,"INFO",fmt, ##__VA_ARGS__)
    /*错误，程序无法正常运行*/
#define LOG_FATAL(fmt, ...)           FILE_COLOR(COLOR_RED,"FATAL",fmt, ##__VA_ARGS__)
    /*错误，功能无法正常运行*/
#define LOG_ERROR(fmt, ...)       FILE_COLOR(COLOR_MAGENTA,"ERROR",fmt, ##__VA_ARGS__)
    /*警告，可能存在问题*/
#define LOG_WARNING(fmt, ...)      FILE_COLOR(COLOR_YELLOW,"WARNI",fmt, ##__VA_ARGS__)
    /*调试日志*/
#define LOG_DEBUG(fmt, ...)         FILE_COLOR(COLOR_GREEN,"DEBUG",fmt, ##__VA_ARGS__)
    /*跟踪，详细跟踪信息*/
#define LOG_TEACE(fmt, ...)          FILE_COLOR(COLOR_BLUE,"TEACE",fmt, ##__VA_ARGS__)

#endif

//后面还会有加时间戳的，现在用不到

/* ========================= 特殊功能宏 ========================= */

//打印float宏函数


//打印hex格式的宏函数

#endif

#ifdef __cplusplus
}
#endif

#endif //BSP_LOG_H
