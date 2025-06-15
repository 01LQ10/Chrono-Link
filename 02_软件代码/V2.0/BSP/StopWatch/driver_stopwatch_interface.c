/**
 * @file      driver_stopwatch_interface_template.c
 * @brief     driver stopwatch interface template source file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 */

#include "driver_stopwatch_interface.h"
#include <cstdarg>
#include "main.h"
#include "tim.h"

uint8_t stopwatch_interface_time_init(void)
{
    MX_TIM2_Init();
    return 0;
}
uint8_t stopwatch_interface_time_deinit(void)
{
    HAL_TIM_Base_DeInit(&htim2);
    return 0;
}
uint8_t stopwatch_interface_time_stop_start(uint8_t enable)
{
    if (enable)
    {
        HAL_TIM_Base_Start_IT(&htim2);
    }
    else
    {
        HAL_TIM_Base_Stop_IT(&htim2);
    }
    return 0;
}




/**
 * @brief     interface delay ms
 * @param[in] ms time
 * @note      none
 */
void stopwatch_interface_delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}

/**
 * @brief     interface print format data
 * @param[in] fmt format data
 * @note      none
 */
void stopwatch_interface_debug_print(const char *const fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
}
