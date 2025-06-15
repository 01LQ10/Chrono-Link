/**
 * @file      driver_stopwatch.c
 * @brief     driver stopwatch source file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 */

#include "driver_stopwatch.h"
#include <math.h>
#include <stdlib.h>

/**
 * @brief chip information definition
 */
#define CHIP_NAME "Maxim Integrated stopwatch" /**< chip name */
#define MANUFACTURER_NAME "Maxim Integrated"   /**< manufacturer name */
#define SUPPLY_VOLTAGE_MIN 2.3f                /**< chip min supply voltage */
#define SUPPLY_VOLTAGE_MAX 5.5f                /**< chip max supply voltage */
#define MAX_CURRENT 0.65f                      /**< chip max current */
#define TEMPERATURE_MIN -40.0f                 /**< chip min operating temperature */
#define TEMPERATURE_MAX 85.0f                  /**< chip max operating temperature */
#define DRIVER_VERSION 2000                    /**< driver version */

/**
 * @brief      get chip's information
 * @param[out] *info pointer to a stopwatch info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t stopwatch_info(stopwatch_info_t *info)
{
    if (info == NULL) /* check handle */
    {
        return 2; /* return error */
    }

    memset(info, 0, sizeof(stopwatch_info_t));               /* initialize stopwatch info structure */
    strncpy(info->chip_name, CHIP_NAME, 32);                 /* copy chip name */
    strncpy(info->manufacturer_name, MANUFACTURER_NAME, 32); /* copy manufacturer name */
    strncpy(info->interface, "IIC", 8);                      /* copy interface name */
    info->supply_voltage_min_v = SUPPLY_VOLTAGE_MIN;         /* set minimal supply voltage */
    info->supply_voltage_max_v = SUPPLY_VOLTAGE_MAX;         /* set maximum supply voltage */
    info->max_current_ma = MAX_CURRENT;                      /* set maximum current */
    info->temperature_max = TEMPERATURE_MAX;                 /* set minimal temperature */
    info->temperature_min = TEMPERATURE_MIN;                 /* set maximum temperature */
    info->driver_version = DRIVER_VERSION;                   /* set driver version */

    return 0; /* success return 0 */
}

uint8_t stopwatch_enable_clock(stopwatch_handle_t *handle, uint8_t i, uint8_t enable)
{
    if (i >= handle->clock_num)
    {
        return 1;
    }
    if (enable != 0)
    {
        handle->clock[i].enable = 1;
    }
    else
    {
        handle->clock[i].enable = 0;
    }
}

void stopwatch_irq_handler(stopwatch_handle_t *handle)
{
    for (uint8_t i; i < handle->clock_num; i++)
    {
        if (handle->clock[i].enable == 1)
        {
            handle->clock[i].second++;
            if (handle->clock[i].second >= 60)
            {
                handle->clock[i].second = 0;
                handle->clock[i].minute++;
                if (handle->clock[i].minute >= 60)
                {
                    handle->clock[i].minute = 0;
                    handle->clock[i].hour++;
                    if (handle->clock[i].hour >= 24)
                    {
                        handle->clock[i].hour = 0;
                        handle->clock[i].enable = 0;
                    }
                }
            }
        }
    }
}

uint8_t stopwatch_get_time(stopwatch_handle_t *handle, uint8_t i, uint8_t *hour, uint8_t *minute, uint8_t *second)
{
    if (i >= handle->clock_num)
    {
        return 1;
    }
    *hour = handle->clock[i].hour;
    *minute = handle->clock[i].minute;
    *second = handle->clock[i].second;
    return 0;
}

uint8_t stopwatch_clear_time(stopwatch_handle_t *handle, uint8_t i)
{
    if (i >= handle->clock_num)
    {
        return 1;
    }
    handle->clock[i].hour = 0;
    handle->clock[i].minute = 0;
    handle->clock[i].second = 0;
    handle->clock[i].enable = 0;
    return 0;
}

uint8_t stopwatch_init(stopwatch_handle_t *handle, uint8_t number)
{
    handle->inited = 1;
    handle->clock_num = number;

    for (uint8_t i; i < handle->clock_num; i++)
    {
        memset(&(handle->clock[i]), 0, sizeof(stopwatch_clock_t));
    }

    return 0;
}

uint8_t stopwatch_deinit(stopwatch_handle_t *handle)
{
    return 0;
}
