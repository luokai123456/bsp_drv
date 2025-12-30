//
// Created by 11401 on 25-7-20.
//

#ifndef TIME_US_H
#define TIME_US_H
#include "main.h"

uint32_t DWT_Delay_Init(void);
void DWT_Delay_us(volatile uint32_t microseconds);
void BTI_Delay_us(uint32_t valel);
void UART_BTI_Delay_us(uint32_t bit,uint32_t valel);
#endif //TIME_US_H
