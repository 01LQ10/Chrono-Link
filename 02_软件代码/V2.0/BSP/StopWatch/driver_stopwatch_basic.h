/**
 * @file      driver_stopwatch_basic.h
 * @brief     driver stopwatch basic header file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 */
  
#ifndef DRIVER_stopwatch_BASIC_H
#define DRIVER_stopwatch_BASIC_H

#include "driver_stopwatch_interface.h"
#include <time.h>

#ifdef __cplusplus
extern "C"{
#endif


/**
 * @brief  basic example init
 * @return status code
 *         - 0 success
 *         - 1 init failed
 * @note   none
 */
void stopwatch_basic_init(void);

/**
 * @brief  basic example deinit
 * @return status code
 *         - 0 success
 *         - 1 deinit failed
 * @note   none
 */
uint8_t stopwatch_basic_deinit(void);

void stopwatch_basic_test(void);


#ifdef __cplusplus
}
#endif

#endif
