/**
 * Copyright (c) 2015 - present LibDriver All rights reserved
 *
 * The MIT License (MIT)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 * @file      driver_nrf24l01_interface_template.c
 * @brief     driver nrf24l01 interface template source file
 * @version   1.0.0
 * @author    Shifeng Li
 * @date      2021-11-28
 *
 * <h3>history</h3>
 * <table>
 * <tr><th>Date        <th>Version  <th>Author      <th>Description
 * <tr><td>2021/11/28  <td>1.0      <td>Shifeng Li  <td>first upload
 * </table>
 */

#include "driver_nrf24l01_interface.h"
#include <cstdarg>
#include "spi.h"

/**
 * @brief  interface spi bus init
 * @return status code
 *         - 0 success
 *         - 1 spi init failed
 * @note   none
 */
uint8_t nrf24l01_interface_spi_init(void)
{
    MX_SPI1_Init();
    return 0;
}

/**
 * @brief  interface spi bus deinit
 * @return status code
 *         - 0 success
 *         - 1 spi deinit failed
 * @note   none
 */
uint8_t nrf24l01_interface_spi_deinit(void)
{
    return 0;
}

/**
 * @brief      interface spi bus read
 * @param[in]  reg register address
 * @param[out] *buf pointer to a data buffer
 * @param[in]  len length of data buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t nrf24l01_interface_spi_read(uint8_t reg, uint8_t *buf, uint16_t len)
{
    HAL_StatusTypeDef status;

    /* set cs low */
    HAL_GPIO_WritePin(NRF24L01_CS_GPIO_Port, NRF24L01_CS_Pin, GPIO_PIN_RESET);
    /* transmit the reg */
    uint8_t buffer = reg;
    status = HAL_SPI_Transmit(&hspi1, (uint8_t *)&buffer, 1, 100);
    if (status != HAL_OK)
    {
        /* set cs high */
        HAL_GPIO_WritePin(NRF24L01_CS_GPIO_Port, NRF24L01_CS_Pin, GPIO_PIN_SET);
        return 1;
    }

    /* if len > 0 */
    if (len > 0)
    {
        /* receive to the buffer */
        status = HAL_SPI_Receive(&hspi1, buf, len, 100);
        if (status != HAL_OK)
        {
            /* set cs high */
            HAL_GPIO_WritePin(NRF24L01_CS_GPIO_Port, NRF24L01_CS_Pin, GPIO_PIN_SET);
            return 1;
        }
    }
    /* set cs high */
    HAL_GPIO_WritePin(NRF24L01_CS_GPIO_Port, NRF24L01_CS_Pin, GPIO_PIN_SET);

    return 0;
}

/**
 * @brief     interface spi bus write
 * @param[in] reg register address
 * @param[in] *buf pointer to a data buffer
 * @param[in] len length of data buffer
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 * @note      none
 */
uint8_t nrf24l01_interface_spi_write(uint8_t reg, uint8_t *buf, uint16_t len)
{
    HAL_StatusTypeDef status;

    /* set cs low */
    HAL_GPIO_WritePin(NRF24L01_CS_GPIO_Port, NRF24L01_CS_Pin, GPIO_PIN_RESET);
    /* transmit the addr */
    uint8_t buffer = reg;
    status = HAL_SPI_Transmit(&hspi1, (uint8_t *)&buffer, 1, 100);
    if (status != HAL_OK)
    {
        /* set cs high */
        HAL_GPIO_WritePin(NRF24L01_CS_GPIO_Port, NRF24L01_CS_Pin, GPIO_PIN_SET);
        return 1;
    }
    /* if len > 0 */
    if (len > 0)
    {
        /* transmit the buffer */
        status = HAL_SPI_Transmit(&hspi1, buf, len, 100);
        if (status != HAL_OK)
        {
            /* set cs high */
            HAL_GPIO_WritePin(NRF24L01_CS_GPIO_Port, NRF24L01_CS_Pin, GPIO_PIN_SET);

            return 1;
        }
    }
    /* set cs high */
    HAL_GPIO_WritePin(NRF24L01_CS_GPIO_Port, NRF24L01_CS_Pin, GPIO_PIN_SET);

    return 0;
}

/**
 * @brief  interface gpio init
 * @return status code
 *         - 0 success
 *         - 1 init failed
 * @note   none
 */
uint8_t nrf24l01_interface_gpio_init(void)
{
    // GPIO_InitTypeDef GPIO_InitStruct = {0};

    // /*Configure GPIO pin Output Level */
    // HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);

    // /*Configure GPIO pin : PtPin */
    // GPIO_InitStruct.Pin = GPIO_PIN_4;
    // GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    // GPIO_InitStruct.Pull = GPIO_NOPULL;
    // GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    // HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    return 0;
}

/**
 * @brief  interface gpio deinit
 * @return status code
 *         - 0 success
 *         - 1 deinit failed
 * @note   none
 */
uint8_t nrf24l01_interface_gpio_deinit(void)
{
    return 0;
}

/**
 * @brief     interface gpio write
 * @param[in] data written data
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 * @note      none
 */
uint8_t nrf24l01_interface_gpio_write(uint8_t data)
{
    HAL_GPIO_WritePin(NRF24L01_CE_GPIO_Port, NRF24L01_CE_Pin, (GPIO_PinState)data);
    return 0;
}

/**
 * @brief     interface delay ms
 * @param[in] ms time
 * @note      none
 */
void nrf24l01_interface_delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}

/**
 * @brief     interface print format data
 * @param[in] fmt format data
 * @note      none
 */
void nrf24l01_interface_debug_print(const char *const fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
}

/**
 * @brief     interface receive callback
 * @param[in] type receive callback type
 * @param[in] num pipe number
 * @param[in] *buf pointer to a data buffer
 * @param[in] len buffer length
 * @note      none
 */

extern uint16_t COUNT_NUM;


void nrf24l01_interface_receive_callback(uint8_t type, uint8_t num, uint8_t *buf, uint8_t len)
{
    switch (type)
    {
    case NRF24L01_INTERRUPT_RX_DR:
    {
        uint8_t i;

        nrf24l01_interface_debug_print("nrf24l01:irq pipe %d with %d.\n", num, len);
//        for (i = 0; i < len; i++)
//        {
//            nrf24l01_interface_debug_print("0x%02X ", buf[i]);
//        }
		nrf24l01_interface_debug_print("%s", buf);
        nrf24l01_interface_debug_print(".\n");

        break;
    }
    case NRF24L01_INTERRUPT_TX_DS:
    {
        nrf24l01_interface_debug_print("nrf24l01: irq send ok.\n");

        break;
    }
    case NRF24L01_INTERRUPT_MAX_RT:
    {
        nrf24l01_interface_debug_print("nrf24l01: irq reach max retry times.\n");

        break;
    }
    case NRF24L01_INTERRUPT_TX_FULL:
    {
        nrf24l01_interface_debug_print("nrf24l01: irq tx full.\n");

        break;
    }
    default:
    {
        nrf24l01_interface_debug_print("nrf24l01: unknown code.\n");

        break;
    }
    }
}
