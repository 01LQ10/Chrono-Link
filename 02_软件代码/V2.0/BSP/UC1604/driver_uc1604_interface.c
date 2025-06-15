/**
 * @file      driver_uc1604_interface_template.c
 * @brief     driver uc1604 interface template source file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 */

#include "driver_uc1604_interface.h"
#include "main.h"

/**
 * @brief  interface iic bus init
 * @return status code
 *         - 0 success
 *         - 1 iic init failed
 * @note   none
 */
uint8_t uc1604_interface_spi_init(void)
{
    MX_SPI1_Init();

    return 0;
}

/**
 * @brief  interface iic bus deinit
 * @return status code
 *         - 0 success
 *         - 1 iic deinit failed
 * @note   none
 */
uint8_t uc1604_interface_spi_deinit(void)
{
    HAL_StatusTypeDef status;
    status = HAL_SPI_DeInit(&hspi1);
    return status;
}

/**
 * @brief     interface iic bus write
 * @param[in] addr iic device write address
 * @param[in] reg iic register address
 * @param[in] *buf pointer to a data buffer
 * @param[in] len length of the data buffer
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 * @note      none
 */
uint8_t uc1604_interface_spi_write(uint8_t *buf, uint16_t len)
{
    HAL_StatusTypeDef status;
    status = HAL_SPI_Transmit(&hspi1, buf, len, 100);

    return status;
}

uint8_t uc1604_cs_write(uint8_t v)
{
    HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, (GPIO_PinState)v);

    return 0;
}

uint8_t uc1604_rst_write(uint8_t v)
{
    HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, (GPIO_PinState)v);

    return 0;
}

uint8_t uc1604_rs_write(uint8_t v)
{
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, (GPIO_PinState)v);

    return 0;
}

/**
 * @brief     interface delay ms
 * @param[in] ms time
 * @note      none
 */
void uc1604_interface_delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}

/**
 * @brief     interface print format data
 * @param[in] fmt format data
 * @note      none
 */
void uc1604_interface_debug_print(const char *const fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
}
