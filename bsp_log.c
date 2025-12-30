//
// Created by 11401 on 25-12-28.
//

#include "bsp_log.h"
#include "stdarg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "usart.h"


void my_tx(const char *string ,uint16_t size)
{
    HAL_UART_Transmit_DMA(&huart1,(uint8_t *)string,size);
}


log_t *my_log;
//打印函数的基本实现
void vofa_printf(const char *format, ...)
{
    uint8_t UART_TX_DATA[256];
    va_list args;
    uint32_t  DATA_LENG=0;
    va_start(args, format);
    DATA_LENG = vsnprintf((char*)(UART_TX_DATA), 255, format, args);
    va_end(args);
    my_log->tx_callback((const char*)UART_TX_DATA, DATA_LENG);
    //HAL_UART_Transmit_DMA(&huart1, UART_TX_DATA, DATA_LENG);
    HAL_Delay(10);
}

/*
 *函数实现发送浮点数
 */
void vofa_print_float(float data)
{
    uint8_t UART_TX_DATA[12];
    snprintf(UART_TX_DATA, sizeof(UART_TX_DATA), "%.2f", data);
    my_log->tx_callback((const char*)UART_TX_DATA, sizeof(UART_TX_DATA));

}

/*
 *函数实现发送hex
 */
void vofa_print_hex(const void *data ,uint16_t size)
{

}
log_start_t log_init(void (*tx)(const char *string ,uint16_t size))
{

    //申请内存
    my_log=(log_t *)malloc(sizeof(log_t)/sizeof(uint8_t));
    //申请失败
    if(my_log==NULL)
    {
        return LOG_ERROR;
    }
    //判断函数传进来的参数是否为空
    if(tx)
    {
        my_log->tx_callback =          tx;
    }else
    {
        return LOG_ERROR;
    }
    //函数挂载
        my_log->print_float  =    vofa_print_float;
        my_log->print_hex    =      vofa_print_hex;
        my_log->print        =         vofa_printf;

    return LOG_OK;
}




