/**
 * @file      driver_stopwatch_basic.c
 * @brief     driver stopwatch basic source file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 *
 */

#include "driver_stopwatch_basic.h"
#include "LED.h"

static stopwatch_handle_t gs_handle; /**< stopwatch handle */

void stopwatch_basic_init(void)
{
    DRIVER_stopwatch_LINK_INIT(&gs_handle, stopwatch_handle_t);

    gs_handle.debug_print = stopwatch_interface_debug_print;
    gs_handle.delay_ms = stopwatch_interface_delay_ms;
    gs_handle.tim_init = stopwatch_interface_time_init;
    gs_handle.tim_deinit = stopwatch_interface_time_deinit;
    gs_handle.tim_stop_start = stopwatch_interface_time_stop_start;

    stopwatch_init(&gs_handle, 3);

    gs_handle.tim_init();

    gs_handle.inited = 1;
}

void timer_callback(void)
{
    // stopwatch_irq_handler(&gs_handle); // 定时器计时，不准确
    
}
