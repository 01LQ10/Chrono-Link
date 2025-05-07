/**
 * @file      driver_stopwatch_interface.h
 * @brief     driver stopwatch interface header file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 */

#ifndef DRIVER_stopwatch_INTERFACE_H
#define DRIVER_stopwatch_INTERFACE_H

#include "driver_stopwatch.h"
#include "time.h"

uint8_t stopwatch_interface_time_init(void);
uint8_t stopwatch_interface_time_deinit(void);
uint8_t stopwatch_interface_time_stop_start(uint8_t enable);

void stopwatch_interface_delay_ms(uint32_t ms);
void stopwatch_interface_debug_print(const char *const fmt, ...);

#endif
