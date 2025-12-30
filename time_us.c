//
// Created by 11401 on 25-7-20.
//

#include "time_us.h"
#include "main.h"
#include "bsp_log.h"
/**
 * @brief  Initializes DWT_Clock_Cycle_Count for DWT_Delay_us function
 * @return Error DWT counter
 *         1: clock cycle counter not started
 *         0: clock cycle counter works
 */

uint32_t DWT_Delay_Init(void) {
    /* Disable TRC */
    CoreDebug->DEMCR &= ~CoreDebug_DEMCR_TRCENA_Msk; // ~0x01000000;
    /* Enable TRC */
    CoreDebug->DEMCR |=  CoreDebug_DEMCR_TRCENA_Msk; // 0x01000000;

    /* Disable clock cycle counter */
    DWT->CTRL &= ~DWT_CTRL_CYCCNTENA_Msk; //~0x00000001;
    /* Enable  clock cycle counter */
    DWT->CTRL |=  DWT_CTRL_CYCCNTENA_Msk; //0x00000001;

    /* Reset the clock cycle counter value */
    DWT->CYCCNT = 0;

    /* 3 NO OPERATION instructions */
    __ASM volatile ("NOP");
    __ASM volatile ("NOP");
    __ASM volatile ("NOP");

    /* Check if clock cycle counter has started */
    if(DWT->CYCCNT)
    {
        return 0; /*clock cycle counter started*/
    }
    else
    {
        return 1; /*clock cycle counter not started*/
    }
}


// /**
//  * @brief  This function provides a delay (in microseconds)
//  * @param  microseconds: delay in microseconds
//  */
 void DWT_Delay_us(volatile uint32_t microseconds)
{
    uint32_t clk_cycle_start = DWT->CYCCNT;

    /* Go to number of cycles for system */
    microseconds *= (HAL_RCC_GetHCLKFreq() / 1000000);

    /* Delay till end */
    while ((DWT->CYCCNT - clk_cycle_start) < microseconds);
}

void BTI_Delay_us(uint32_t valel)
{
    uint32_t MY_systick=0;
    MY_systick=HAL_RCC_GetSysClockFreq();

#if  LOG_INGO_FLAG
    LOG_INFO("%d",MY_systick);
    #endif

    uint32_t MY_APB1=0;
    MY_APB1=HAL_RCC_GetPCLK1Freq();
#if  LOG_INGO_FLAG
    LOG_INFO("%d",MY_APB1);
    #endif

    uint32_t MY_APB2=0;
    MY_APB2=HAL_RCC_GetPCLK2Freq();

#if  LOG_INGO_FLAG
    LOG_INFO("%d",MY_APB2);
    #endif
}
void UART_BTI_Delay_us(uint32_t bit,uint32_t valel)
{
    uint32_t MY_APB1=0;
    MY_APB1=HAL_RCC_GetPCLK1Freq();

#if  LOG_INGO_FLAG
        LOG_INFO("%d",MY_APB1);
#endif

    uint32_t f=(uint32_t)(((double)MY_APB1/bit*valel*10));

#if  LOG_INGO_FLAG
        LOG_INFO("%d",f);
#endif

    f=(uint32_t)(float)f/1000;

#if  LOG_INGO_FLAG
        LOG_INFO("%d",f);
#endif

    HAL_Delay(f);
}

