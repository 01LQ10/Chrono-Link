/**
 * @file      driver_uc1604_register_test.h
 * @brief     driver uc1604 register test header file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 */

#ifndef DRIVER_uc1604_REGISTER_TEST_H
#define DRIVER_uc1604_REGISTER_TEST_H

#include "driver_uc1604_interface.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup uc1604_test_driver uc1604 test driver function
 * @brief    uc1604 test driver modules
 * @ingroup  uc1604_driver
 * @{
 */

/**
 * @brief  register test
 * @return status code
 *         - 0 success
 *         - 1 test failed
 * @note   none
 */
uint8_t uc1604_register_test(void);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
