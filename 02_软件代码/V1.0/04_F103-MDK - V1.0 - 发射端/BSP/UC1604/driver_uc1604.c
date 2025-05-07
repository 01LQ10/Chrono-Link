/**
 * @file      driver_uc1604.c
 * @brief     driver uc1604 source file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 */

#include "driver_uc1604.h"
#include "driver_ssd1306_font.h"
#include "OLED_Font.h"
#include "ascii_5x8.h"
#include <math.h>
#include <stdlib.h>

/**
 * @brief chip information definition
 */
#define CHIP_NAME "Maxim Integrated uc1604"  /**< chip name */
#define MANUFACTURER_NAME "Maxim Integrated" /**< manufacturer name */
#define SUPPLY_VOLTAGE_MIN 2.3f              /**< chip min supply voltage */
#define SUPPLY_VOLTAGE_MAX 5.5f              /**< chip max supply voltage */
#define MAX_CURRENT 0.65f                    /**< chip max current */
#define TEMPERATURE_MIN -40.0f               /**< chip min operating temperature */
#define TEMPERATURE_MAX 85.0f                /**< chip max operating temperature */
#define DRIVER_VERSION 2000                  /**< driver version */

/**
 * @brief chip address definition
 */
#define uc1604_ADDRESS 0xD0 /**< iic device address */

/**
 * @brief     write one byte
 * @param[in] *handle pointer to a uc1604 handle structure
 * @param[in] reg iic register address
 * @param[in] data written data
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 * @note      none
 */
static uint8_t a_uc1604_write_cmd(uc1604_handle_t *handle, uint8_t cmd)
{
    handle->cs_write(0);
    handle->rs_write(0);
    if (handle->spi_write(&cmd, 1) != 0) /* write data */
    {
        handle->cs_write(1);
        return 1; /* return error */
    }
    else
    {
        handle->cs_write(1);
        return 0; /* success return 0 */
    }
}

uint8_t a_uc1604_write_data(uc1604_handle_t *handle, uint8_t *data, uint16_t len)
{
    handle->cs_write(0);
    handle->rs_write(1);
    if (handle->spi_write(data, len) != 0) /* write data */
    {
        handle->cs_write(1);
        return 1; /* return error */
    }
    else
    {
        handle->cs_write(1);
        return 0; /* success return 0 */
    }
}

void uc1604_set_addr(uc1604_handle_t *handle, uint8_t page, uint8_t column)
{
    column = column;
    page = page;
    a_uc1604_write_cmd(handle, 0xb0 + page);                   // 设置页地址。每页是 8 行。一个画面的 64 行被分成 8 个页。
    a_uc1604_write_cmd(handle, ((column >> 4) & 0x0f) + 0x10); // 设置列地址的高 4 位
    a_uc1604_write_cmd(handle, column & 0x0f);                 // 设置列地址的低 4 位
}

/*温度补偿*/
void uc1604_set_temp_compensation(uc1604_handle_t *handle, uc1604_temp_compensation_t temp)
{
    a_uc1604_write_cmd(handle, 0x24 + (uint8_t)temp);
}

/*电源控制*/
void uc1604_set_power_control(uc1604_handle_t *handle, uc1604_power_current_t current, uc1604_power_mode_t mode)
{
    a_uc1604_write_cmd(handle, 0x28 + (uint8_t)mode + (uint8_t)current);
}

/*起始行*/
// line < 64
void uc1604_set_scroll_line(uc1604_handle_t *handle, uint8_t line)
{
    a_uc1604_write_cmd(handle, 0x40 + (uint8_t)line);
}

/*对比度*/
void uc1604_set_vbias_Potentiometer(uc1604_handle_t *handle, uint8_t value)
{
    a_uc1604_write_cmd(handle, 0x81);
    a_uc1604_write_cmd(handle, value);
}

/*部分显示控制*/
/*设部分显示：
当LC5=O时，不允许部分显示,DUTY正常。(0X84)
当LC5=1时，允许部分显示,DUTY=DEN-DST+1，（DEN即显示结束行，DST即显示开始行）．(OX85)*/
void uc1604_set_partial_display_control(uc1604_handle_t *handle, uc1604_partial_display_t mode)
{
    a_uc1604_write_cmd(handle, 0x84 + (uint8_t)mode);
}

/*自增设置*/
void uc1604_set_ram_addr_mode(uc1604_handle_t *handle,
                              uc1604_ram_addr_page_mode_t page_mode,
                              uc1604_ram_addr_column_mode_t column_mode,
                              uc1604_ram_addr_edge_mode_t edge_mode)
{
    a_uc1604_write_cmd(handle, 0xA0 + (uint8_t)page_mode + (uint8_t)column_mode + (uint8_t)edge_mode);
}

/*帧频*/
void uc1604_set_frame_rate(uc1604_handle_t *handle, uc1604_frame_rate_t rate)
{
    a_uc1604_write_cmd(handle, 0xA0 + (uint8_t)rate);
}

/*打开全部点阵*/
void uc1604_set_all_point(uc1604_handle_t *handle, uint8_t enable)
{
    a_uc1604_write_cmd(handle, 0xA4 + enable);
}

/*反显*/
void uc1604_set_reverse_display(uc1604_handle_t *handle, uint8_t enable)
{
    a_uc1604_write_cmd(handle, 0xA6 + enable);
}

/*显示开关*/
void uc1604_set_display(uc1604_handle_t *handle, uint8_t enable)
{
    a_uc1604_write_cmd(handle, 0xAE + enable);
}

/*LCD Mapping control*/
void uc1604_set_mapping_control(uc1604_handle_t *handle, uc1604_map_MY_t my, uc1604_map_MX_t mx)
{
    a_uc1604_write_cmd(handle, 0xC0 + (uint8_t)my + (uint8_t)mx);
}

/*复位*/
void uc1604_soft_reset(uc1604_handle_t *handle)
{
    a_uc1604_write_cmd(handle, 0xE2);
}

/*清屏*/
void uc1604_clear_screen(uc1604_handle_t *handle)
{
    unsigned char i, j;
    uint8_t buf = 0;
    for (i = 0; i < 8; i++)
    {
        uc1604_set_addr(handle, i, 0);
        for (j = 0; j < 192; j++)
        {
            a_uc1604_write_data(handle, &buf, 1);
        }
    }
}

void uc1604_show_char(uc1604_handle_t *handle, uint8_t y, uint8_t x, char ch)
{
    uc1604_set_addr(handle, y, x);
    // gsc_ssd1306_ascii_1608
    a_uc1604_write_data(handle, OLED_F8x16[ch - 32], 8);
    uc1604_set_addr(handle, y + 1, x);
    a_uc1604_write_data(handle, &OLED_F8x16[ch - 32][0] + 8, 8);
}

void uc1604_show_string(uc1604_handle_t *handle, uint8_t y, uint8_t x, char *str)
{
    while (*str != '\0')
    {
        uc1604_show_char(handle, y, x, *str);
        x += 8;
        str++;
    }
}

uint8_t uc1604_gram_draw_point(uc1604_handle_t *handle, uint8_t x, uint8_t y, uint8_t data)
{
    uint8_t page;
    uint8_t by;
    uint8_t temp = 0;

    page = y / 8;      /* get y page */
    by = y % 8;        /* get y point */
    temp = 0x01 << by; /* set data */
    if (data != 0)     /* if 1  */
    {
        handle->gram[page][x] |= temp; /* set 1 */
    }
    else
    {
        handle->gram[page][x] &= ~temp; /* set 0 */
    }

    return 0; /* success return 0 */
}

void uc1604_gram_draw_line(uc1604_handle_t *handle, uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1)
{
    int8_t dx = abs(x1 - x0);
    int8_t dy = abs(y1 - y0);
    int8_t sx = (x0 < x1) ? 1 : -1;
    int8_t sy = (y0 < y1) ? 1 : -1;
    int8_t err = dx - dy;

    while (1)
    {
        uc1604_gram_draw_point(handle, x0, y0, 1);

        if (x0 == x1 && y0 == y1)
        {
            break;
        }

        int e2 = 2 * err; //
        if (e2 > -dy)     //
        {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}

uint8_t uc1604_gram_fill_rect(uc1604_handle_t *handle, uint8_t left, uint8_t top, uint8_t right, uint8_t bottom, uint8_t color)
{
    uint8_t x, y;

    if (handle == NULL) /* check handle */
    {
        return 2; /* return error */
    }
    if (handle->inited != 1) /* check handle initialization */
    {
        return 3; /* return error */
    }
    if ((left > 127) || (top > 63)) /* check left top */
    {
        handle->debug_print("ssd1306: left or top is invalid.\n"); /* left or top is invalid */

        return 4; /* return error */
    }
    if ((right > 127) || (bottom > 63)) /* check right bottom */
    {
        handle->debug_print("ssd1306: right or bottom is invalid.\n"); /* right or bottom is invalid */

        return 5; /* return error */
    }
    if ((left > right) || (top > bottom)) /* check left right top bottom */
    {
        handle->debug_print("ssd1306: left > right or top > bottom.\n"); /* left > right or top > bottom */

        return 6; /* return error */
    }

    for (x = left; x <= right; x++) /* write x */
    {
        for (y = top; y <= bottom; y++) /* write y */
        {
            if (uc1604_gram_draw_point(handle, x, y, color) != 0) /* draw point */
            {
                return 1; /* return error */
            }
        }
    }

    return 0; /* return error */
}

uint8_t uc1604_gram_draw_picture(uc1604_handle_t *handle, uint8_t left, uint8_t top, uint8_t right, uint8_t bottom, uint8_t *img)
{
    uint8_t x, y;
    uint8_t byte_cnt = 0, temp;

    if (handle == NULL) /* check handle */
    {
        return 2; /* return error */
    }
    if (handle->inited != 1) /* check handle initialization */
    {
        return 3; /* return error */
    }
    if ((left > 127) || (top > 63)) /* check left top */
    {
        handle->debug_print("ssd1306: left or top is invalid.\n"); /* left or top is invalid */

        return 4; /* return error */
    }
    if ((right > 127) || (bottom > 63)) /* check right bottom */
    {
        handle->debug_print("ssd1306: right or bottom is invalid.\n"); /* right or bottom is invalid */

        return 5; /* return error */
    }
    if ((left > right) || (top > bottom)) /* check left right top bottom */
    {
        handle->debug_print("ssd1306: left > right or top > bottom.\n"); /* left > right or top > bottom */

        return 6; /* return error */
    }

    for (y = top; y <= bottom; y++) /* write y */
    {
        if (byte_cnt != 0)
        {
            byte_cnt = 0;
            img++;
        }
        for (x = left; x <= right; x++) /* write x */
        {
            temp = *img & (0x80 >> byte_cnt);
            uc1604_gram_draw_point(handle, x, y, temp); /* draw point */
            byte_cnt++;
            if (byte_cnt == 8) /* check byte count */
            {
                byte_cnt = 0; /* reset byte count */
                img++;        /* img++ */
            }
        }
    }

    return 0; /* succeed return 0 */
}

void uc1604_gram_update(uc1604_handle_t *handle)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        uc1604_set_addr(handle, i, 0);
        a_uc1604_write_data(handle, (uint8_t *)(handle->gram[i]), 128);
    }
}

uint8_t uc1604_gram_show_char(uc1604_handle_t *handle,
                              uint8_t x, uint8_t y, char chr,
                              uc1604_font_size_t size, uint8_t mode)
{
    uint8_t h, w;
    uint8_t *font_p;

    chr = chr - ' '; /* get index */

    switch (size)
    {
    case UC1604_FONT_SIZE_8x5:
        h = 8;
        w = 6;
        font_p = (uint8_t *)gImage_ascii_5x8; // OLED_FONT_8x5;
        break;
    case UC1604_FONT_SIZE_16x8:
        h = 16;
        w = 8;
        font_p = (uint8_t *)OLED_F8x16;
        break;

    default:
        break;
    }

    for (uint8_t yy = 0; yy < h; yy++)
    {
        for (uint8_t xx = 0; xx < w; xx++)
        {
            if ((*(font_p + chr * size + xx + yy / 8 * w) >> (yy % 8) & 0x01) == 0x01) /* check bit */
            // if (((OLED_F8x16[chr][xx + yy / 8 * w] >> (yy % 8)) & 0x01) == 0x01) /* check bit */
            {
                uc1604_gram_draw_point(handle, x + xx, y + yy, mode); /* drawpoint */
            }
            else
            {
                uc1604_gram_draw_point(handle, x + xx, y + yy, !mode); /* drawpoint */
            }
        }
    }

    return 0; /* success return 0 */
}

void uc1604_gram_show_string(uc1604_handle_t *handle,
                             uint8_t x, uint8_t y, char *str,
                             uc1604_font_size_t size, uint8_t mode)
{
    uint8_t h, w;

    switch (size)
    {
    case UC1604_FONT_SIZE_8x5:
        h = 8;
        w = 6;
        break;
    case UC1604_FONT_SIZE_16x8:
        h = 16;
        w = 8;
        break;

    default:
        break;
    }
    while (*str != '\0')
    {
        uc1604_gram_show_char(handle, x, y, *str, size, mode); /* show char */
        x += w;                                                /* add x */
        str++;                                                 /* str++ */
    }
}

void uc1604_gram_clear(uc1604_handle_t *handle)
{
    memset(handle->gram, 0, 128 * 8);
}

/**
 * @brief      get chip's information
 * @param[out] *info pointer to a uc1604 info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t uc1604_info(uc1604_info_t *info)
{
    if (info == NULL) /* check handle */
    {
        return 2; /* return error */
    }

    memset(info, 0, sizeof(uc1604_info_t));                  /* initialize uc1604 info structure */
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

uint8_t uc1604_init(uc1604_handle_t *handle)
{
    handle->spi_init();
    handle->inited = 1;

    memset((uint8_t *)handle->gram, 0, 128 * 8);
    handle->rst_write(0);
    handle->delay_ms(100);
    handle->rst_write(1);
    handle->delay_ms(100);
    
    return 0;
}

uint8_t uc1604_deinit(uc1604_handle_t *handle)
{
    return 0;
}
