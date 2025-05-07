/**
 * @file      driver_uc1604_interface.h
 * @brief     driver uc1604 interface header file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 */

#ifndef DRIVER_uc1604_INTERFACE_H
#define DRIVER_uc1604_INTERFACE_H

#include "driver_uc1604.h"
#include <cstdarg>
#include "spi.h"

// #define LCD_CS_Pin GPIO_PIN_9
// #define LCD_CS_GPIO_Port GPIOA

uint8_t uc1604_interface_spi_init(void);
uint8_t uc1604_interface_spi_deinit(void);
uint8_t uc1604_interface_spi_write(uint8_t *buf, uint16_t len);

uint8_t uc1604_cs_write(uint8_t v);
uint8_t uc1604_rs_write(uint8_t v);
uint8_t uc1604_rst_write(uint8_t v);

void uc1604_interface_delay_ms(uint32_t ms);
void uc1604_interface_debug_print(const char *const fmt, ...);

#endif
