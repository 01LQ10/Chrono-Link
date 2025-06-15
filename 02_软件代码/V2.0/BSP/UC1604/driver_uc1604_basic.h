/**
 * @file      driver_uc1604_basic.h
 * @brief     driver uc1604 basic header file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 */
  
#ifndef DRIVER_uc1604_BASIC_H
#define DRIVER_uc1604_BASIC_H

#include "driver_uc1604_interface.h"
#include <time.h>

#ifdef __cplusplus
extern "C"{
#endif

extern uc1604_handle_t LCD_handle;

/**
 * @brief  basic example init
 * @return status code
 *         - 0 success
 *         - 1 init failed
 * @note   none
 */
uint8_t uc1604_basic_init(void);

/**
 * @brief  basic example deinit
 * @return status code
 *         - 0 success
 *         - 1 deinit failed
 * @note   none
 */
uint8_t uc1604_basic_deinit(void);

void uc1604_basic_test(void);
void uc1604_basic_print(char *buf);


#ifdef __cplusplus
}
#endif

#endif
