/**
 * @file      driver_stopwatch.h
 * @brief     driver stopwatch header file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 */

#ifndef DRIVER_stopwatch_H
#define DRIVER_stopwatch_H

#include <stdio.h>
#include <stdint.h>
#include <string.h>

/**
 * @brief stopwatch bool enumeration definition
 */
typedef enum
{
    stopwatch_BOOL_FALSE = 0x00, /**< disable function */
    stopwatch_BOOL_TRUE = 0x01,  /**< enable function */
} stopwatch_bool_t;

typedef struct
{
    uint8_t hour;   /**< hour */
    uint8_t minute; /**< minute */
    uint8_t second; /**< second */
    uint8_t enable; /**< enable flag */
} stopwatch_clock_t;

/**
 * @brief stopwatch handle structure definition
 */
typedef struct stopwatch_handle_s
{
    uint8_t (*tim_init)(void);                       /**< point to an iic_init function address */
    uint8_t (*tim_deinit)(void);                     /**< point to an iic_deinit function address */
    uint8_t (*tim_stop_start)(uint8_t enable);       /**< point to an iic_write function address */
    void (*debug_print)(const char *const fmt, ...); /**< point to a debug_print function address */
    void (*delay_ms)(uint32_t ms);                   /**< point to a delay_ms function address */
    uint8_t inited;                                  /**< inited flag */
    uint8_t clock_num;
    stopwatch_clock_t clock[5];
} stopwatch_handle_t;

/**
 * @brief stopwatch information structure definition
 */
typedef struct stopwatch_info_s
{
    char chip_name[32];         /**< chip name */
    char manufacturer_name[32]; /**< manufacturer name */
    char interface[8];          /**< chip interface name */
    float supply_voltage_min_v; /**< chip min supply voltage */
    float supply_voltage_max_v; /**< chip max supply voltage */
    float max_current_ma;       /**< chip max current */
    float temperature_min;      /**< chip min operating temperature */
    float temperature_max;      /**< chip max operating temperature */
    uint32_t driver_version;    /**< driver version */
} stopwatch_info_t;

#define DRIVER_stopwatch_LINK_INIT(HANDLE, STRUCTURE) memset(HANDLE, 0, sizeof(STRUCTURE))

uint8_t stopwatch_info(stopwatch_info_t *info);

uint8_t stopwatch_init(stopwatch_handle_t *handle, uint8_t number);

uint8_t stopwatch_deinit(stopwatch_handle_t *handle);

uint8_t stopwatch_enable_clock(stopwatch_handle_t *handle, uint8_t i, uint8_t enable);
void stopwatch_irq_handler(stopwatch_handle_t *handle);
uint8_t stopwatch_get_time(stopwatch_handle_t *handle, uint8_t i, uint8_t *hour, uint8_t *minute, uint8_t *second);
uint8_t stopwatch_clear_time(stopwatch_handle_t *handle, uint8_t i);

#endif
