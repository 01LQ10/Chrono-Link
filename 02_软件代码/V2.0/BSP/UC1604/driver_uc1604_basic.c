/**
 * @file      driver_uc1604_basic.c
 * @brief     driver uc1604 basic source file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 *
 */

#include "driver_uc1604_basic.h"
#include "tim.h"
#include "logo.h"
#include <math.h>

uc1604_handle_t LCD_handle; /**< uc1604 handle */

uint8_t uc1604_basic_init(void)
{
    uint8_t res;

    /* link functions */
    DRIVER_uc1604_LINK_INIT(&LCD_handle, uc1604_handle_t);

    LCD_handle.spi_init = uc1604_interface_spi_init;
    LCD_handle.spi_deinit = uc1604_interface_spi_deinit;
    LCD_handle.spi_write = uc1604_interface_spi_write;
    LCD_handle.cs_write = uc1604_cs_write;
    LCD_handle.rs_write = uc1604_rs_write;
    LCD_handle.rst_write = uc1604_rst_write;
    DRIVER_uc1604_LINK_DELAY_MS(&LCD_handle, uc1604_interface_delay_ms);
    DRIVER_uc1604_LINK_DEBUG_PRINT(&LCD_handle, uc1604_interface_debug_print);

    /* init uc1604 */
    res = uc1604_init(&LCD_handle);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: init failed.\n");

        return 1;
    }

    uc1604_soft_reset(&LCD_handle);
    LCD_handle.delay_ms(100);
    uc1604_set_display(&LCD_handle, 0);                                                            // 关闭显示（初始化期间）
    uc1604_set_power_control(&LCD_handle, UC1604_POWER_CURRENT_0_6mA, UC1604_POWER_MODE_INTERNAL); // 电源0.6mA 内部升压
    LCD_handle.delay_ms(100);

    uc1604_set_frame_rate(&LCD_handle, UC1604_FRAME_RATE_95); // 帧率
    uc1604_set_vbias_Potentiometer(&LCD_handle, 0x40);        // 对比度  蓝屏:0x11 白屏:0x40
    // uc1604_set_reverse_display(handle, 1); // 反显
    uc1604_set_scroll_line(&LCD_handle, 64); // 设置显示起始行
    // a_uc1604_write_cmd(handle, 0xeb); // 1/9 偏压比（bias）
    // 自增，换行
    uc1604_set_ram_addr_mode(&LCD_handle, UC1604_RAM_ADDR_PAGE_ADD, UC1604_RAM_ADDR_COLN_ADD, UC1604_RAM_ADDR_EDGE_STOP);
    // 行列扫描顺序：从上到下、从左到右
    uc1604_set_mapping_control(&LCD_handle, UC1604_MAP_MY_TOP_TO_BOTTOM, UC1604_MAP_MX_RIGHT_TO_LEFT);
    uc1604_set_display(&LCD_handle, 1);
    uc1604_clear_screen(&LCD_handle);

    return 0;
}

uint8_t uc1604_basic_deinit(void)
{
    return uc1604_deinit(&LCD_handle);
}

void uc1604_basic_print(char *buf)
{
    uc1604_show_string(&LCD_handle, 1, 0, buf);
}

void uc1604_basic_test(void)
{
	uc1604_basic_init();
    // uc1604_show_char(&LCD_handle, 3, 8, '7');
    // uc1604_show_string(&LCD_handle, 0, 0, "Hello World!");

    // uc1604_set_all_point(&LCD_handle, 1);
    // HAL_Delay(1500);
    // uc1604_set_all_point(&LCD_handle, 0);

    // uc1604_gram_draw_point(&LCD_handle, 0, 0, 1);
    // uc1604_gram_draw_point(&LCD_handle, 5, 5, 1);
    uc1604_gram_draw_line(&LCD_handle, 0, 12, 127, 12);
    uc1604_gram_draw_line(&LCD_handle, 0, 12 + 18, 127, 12 + 18);
    uc1604_gram_draw_line(&LCD_handle, 0, 12 + 18 + 18, 127, 12 + 18 + 18);
    // uc1604_gram_draw_line(&LCD_handle, 0, 17, 127, 17);
    // uc1604_gram_draw_line(&LCD_handle, 65, 0, 65, 63);
    // uc1604_gram_show_char(&LCD_handle, 0, 0, 'A', UC1604_FONT_SIZE_8x5, 1);

    // uc1604_gram_fill_rect(&LCD_handle, 100, 25, 120, 50, 1);
    // uc1604_gram_draw_picture(&LCD_handle, 0, 20, 31, 51, (uint8_t *)gImage_logo);
    // uc1604_gram_draw_picture(&LCD_handle, 0, 63 - 14, 0 + 14, 63, (uint8_t *)gImage_qiya);
    uc1604_gram_show_string(&LCD_handle, 16, 63 - 16, "101.3 kPa", UC1604_FONT_SIZE_8x5, 1);

    // uc1604_gram_draw_picture(&LCD_handle, 0+15, 63-14, 0+15+14, 63, (uint8_t *)gImage_shidu);
    // uc1604_gram_draw_picture(&LCD_handle, 0+30, 63-14, 0+30+14, 63, (uint8_t *)gImage_wendu);

    // uc1604_gram_show_string(&LCD_handle, 2, 13, "2025", UC1604_FONT_SIZE_8x5, 1);
    // uc1604_gram_show_string(&LCD_handle, 2 + 3, 13 + 8, "SUN", UC1604_FONT_SIZE_8x5, 1);
    // uc1604_gram_show_string(&LCD_handle, 2 + 24 + 6, 13, "04", UC1604_FONT_SIZE_8x5, 1);
    // uc1604_gram_show_string(&LCD_handle, 2 + 24 + 6, 13 + 8, "21", UC1604_FONT_SIZE_8x5, 1);

    // uc1604_gram_show_string(&LCD_handle, 50, 13, "22:31:56", UC1604_FONT_SIZE_16x8, 1);

    // uc1604_gram_show_string(&LCD_handle, 5, 31, "CNT", UC1604_FONT_SIZE_8x5, 1);
    // uc1604_gram_show_string(&LCD_handle, 5, 31 + 8, "001", UC1604_FONT_SIZE_8x5, 1);

    // uc1604_gram_show_string(&LCD_handle, 30, 32, "22:31:56", UC1604_FONT_SIZE_16x8, 1);

    // uc1604_gram_show_string(&LCD_handle, 102, 31, "1", UC1604_FONT_SIZE_8x5, 1);
    // uc1604_gram_show_string(&LCD_handle, 114, 31+8, "3", UC1604_FONT_SIZE_8x5, 1);
    // uc1604_gram_draw_line(&LCD_handle, 100, 45, 100+20, 45-12);

    // for (uint8_t i = 0; i < 40; i++)
    // {
    //     // uc1604_show_char(&LCD_handle, 3, 8, '0' + i);

    //     uc1604_gram_show_char(&LCD_handle, 0, 0, ' '+i, UC1604_FONT_SIZE_8x5, 1);

    //     uc1604_gram_show_char(&LCD_handle, 15, 13, ' '+i, UC1604_FONT_SIZE_16x8, 1);

    //     // uc1604_gram_show_char(&LCD_handle, 15, 13, ' '+i, UC1604_FONT_SIZE_16x8, 1);

    //     // uc1604_set_display(&LCD_handle, 0);
    uc1604_gram_update(&LCD_handle);
    //     // uc1604_set_display(&LCD_handle, 1);
    //     HAL_Delay(500);
    // }
}
