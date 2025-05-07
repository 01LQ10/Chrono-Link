/**
 * @file      driver_uc1604.h
 * @brief     driver uc1604 header file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 */

#ifndef DRIVER_uc1604_H
#define DRIVER_uc1604_H

#include <stdio.h>
#include <stdint.h>
#include <string.h>

/**
 * @brief uc1604 bool enumeration definition
 */
typedef enum
{
    uc1604_BOOL_FALSE = 0x00, /**< disable function */
    uc1604_BOOL_TRUE = 0x01,  /**< enable function */
} uc1604_bool_t;

/**
 * @brief uc1604 pin enumeration definition
 */
typedef enum
{
    uc1604_PIN_SQUARE_WAVE = 0x00, /**< square wave pin */
    uc1604_PIN_INTERRUPT = 0x01,   /**< interrupt pin */
} uc1604_pin_t;

/*温度补偿*/
typedef enum
{
    UC1604_TEMP_COMPENSATION_00 = 0x00, // -0.00%/℃
    UC1604_TEMP_COMPENSATION_05 = 0x01, // -0.05%/℃
    UC1604_TEMP_COMPENSATION_10 = 0x02, // -0.10%/℃
    UC1604_TEMP_COMPENSATION_15 = 0x03, // -0.15%/℃
} uc1604_temp_compensation_t;

typedef enum
{
    UC1604_POWER_CURRENT_0_6mA = 0x00, // 0.6mA
    UC1604_POWER_CURRENT_1_0mA = 0x01, // 1.0mA
    UC1604_POWER_CURRENT_1_4mA = 0x02, // 1.4mA
    UC1604_POWER_CURRENT_2_3mA = 0x03, // 2.3mA
} uc1604_power_current_t;
typedef enum
{
    UC1604_POWER_MODE_EXTERNAL = 0x00, // 外部供电给VLCD
    UC1604_POWER_MODE_INTERNAL = 0x04, // 内部升压给VLCD(7倍升压)
} uc1604_power_mode_t;

typedef enum
{
    UC1604_PARTIAL_DISPLAY_DISABLE = 0x00,
    UC1604_PARTIAL_DISPLAY_ENABLE = 0x01,
} uc1604_partial_display_t;

/*自增设置*/
typedef enum
{
    UC1604_RAM_ADDR_PAGE_ADD = 0x00, // 页地址自动+1
    UC1604_RAM_ADDR_PAGE_SUB = 0x04, // 页地址自动-1
} uc1604_ram_addr_page_mode_t;
typedef enum
{
    UC1604_RAM_ADDR_COLN_ADD = 0x00, // 列地址自动+1直到LCD边缘为止，然后页地址将+/-1
    UC1604_RAM_ADDR_COLN_SUB = 0x02, // 页地址自动+/-1直到LCD边缘为止，然后列地址将+1
} uc1604_ram_addr_column_mode_t;
typedef enum
{
    UC1604_RAM_ADDR_EDGE_STOP = 0x00, // 到达LCD边缘后会停止
    UC1604_RAM_ADDR_EDGE_NEW = 0x01,  // 在到达LCD边缘后会重新开始,且列地址或页地址将+1
} uc1604_ram_addr_edge_mode_t;

typedef enum
{
    UC1604_MAP_MY_TOP_TO_BOTTOM = 0x00, // 显示顺序为从上到下
    UC1604_MAP_MY_BOTTOM_TO_TOP = 0x04, // 显示顺序为从下到上
} uc1604_map_MY_t;
typedef enum
{
    UC1604_MAP_MX_LEFT_TO_RIGHT = 0x00, // 显示顺序为从左到右
    UC1604_MAP_MX_RIGHT_TO_LEFT = 0x02, // 显示顺序为从右到左
} uc1604_map_MX_t;

typedef enum
{
    UC1604_FONT_SIZE_8x5 = 6,
    UC1604_FONT_SIZE_12x6 = 12,
    UC1604_FONT_SIZE_16x8 = 16,
    UC1604_FONT_SIZE_24x12 = 24,
} uc1604_font_size_t;

typedef enum
{
    UC1604_FRAME_RATE_76 = 0x00,  // 76帧/秒
    UC1604_FRAME_RATE_95 = 0x01,  // 95帧/秒
    UC1604_FRAME_RATE_132 = 0x02, // 132帧/秒
    UC1604_FRAME_RATE_168 = 0x03, // 168帧/秒
} uc1604_frame_rate_t;

/**
 * @brief uc1604 handle structure definition
 */
typedef struct uc1604_handle_s
{
    uint8_t (*spi_init)(void);                        /**< point to an iic_init function address */
    uint8_t (*spi_deinit)(void);                      /**< point to an iic_deinit function address */
    uint8_t (*spi_write)(uint8_t *buf, uint16_t len); /**< point to an iic_write function address */
    uint8_t (*spi_read)(uint8_t *buf, uint16_t len);  /**< point to an iic_read function address */
    uint8_t (*cs_init)(void);
    uint8_t (*cs_deinit)(void);
    uint8_t (*cs_write)(uint8_t v);
    uint8_t (*rst_init)(void);
    uint8_t (*rst_deinit)(void);
    uint8_t (*rst_write)(uint8_t v);
    uint8_t (*rs_init)(void);
    uint8_t (*rs_deinit)(void);
    uint8_t (*rs_write)(uint8_t v);
    void (*debug_print)(const char *const fmt, ...); /**< point to a debug_print function address */
    void (*delay_ms)(uint32_t ms);                   /**< point to a delay_ms function address */
    uint8_t inited;                                  /**< inited flag */
    uint8_t gram[8][128];
} uc1604_handle_t;

/**
 * @brief uc1604 information structure definition
 */
typedef struct uc1604_info_s
{
    char chip_name[32];         /**< chip name */
    char manufacturer_name[32]; /**< manufacturer name */
    char interface[8];          /**< chip interface name */
    float supply_voltage_min_v; /**< chip min supply voltage */
    float supply_voltage_max_v; /**< chip max supply voltage */
    float max_current_ma;       /**< chip max current */
    float temperature_min;      /**< chip min operating temperature */
    float temperature_max;      /**< chip max operating temperature */
    uint32_t driver_version;    /**< driver version */
} uc1604_info_t;

#define DRIVER_uc1604_LINK_INIT(HANDLE, STRUCTURE) memset(HANDLE, 0, sizeof(STRUCTURE))
#define DRIVER_uc1604_LINK_SPI_INIT(HANDLE, FUC) (HANDLE)->iic_init = FUC
#define DRIVER_uc1604_LINK_SPI_DEINIT(HANDLE, FUC) (HANDLE)->iic_deinit = FUC
#define DRIVER_uc1604_LINK_SPI_WRITE(HANDLE, FUC) (HANDLE)->iic_write = FUC
#define DRIVER_uc1604_LINK_DELAY_MS(HANDLE, FUC) (HANDLE)->delay_ms = FUC
#define DRIVER_uc1604_LINK_DEBUG_PRINT(HANDLE, FUC) (HANDLE)->debug_print = FUC

/**
 * @brief      get chip's information
 * @param[out] *info pointer to a uc1604 info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t uc1604_info(uc1604_info_t *info);

/**
 * @brief     initialize the chip
 * @param[in] *handle pointer to a uc1604 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic initialization failed
 *            - 2 handle is NULL
 *            - 3 linked functions is NULL
 * @note      none
 */
uint8_t uc1604_init(uc1604_handle_t *handle);

/**
 * @brief     close the chip
 * @param[in] *handle pointer to a uc1604 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic deinit failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */

uint8_t uc1604_deinit(uc1604_handle_t *handle);

void uc1604_set_display(uc1604_handle_t *handle, uint8_t enable);
void uc1604_set_addr(uc1604_handle_t *handle, uint8_t page, uint8_t column);
void uc1604_set_temp_compensation(uc1604_handle_t *handle, uc1604_temp_compensation_t temp);
void uc1604_set_power_control(uc1604_handle_t *handle, uc1604_power_current_t current, uc1604_power_mode_t mode);
void uc1604_set_scroll_line(uc1604_handle_t *handle, uint8_t line);
void uc1604_set_vbias_Potentiometer(uc1604_handle_t *handle, uint8_t value);
void uc1604_set_partial_display_control(uc1604_handle_t *handle, uc1604_partial_display_t mode);
void uc1604_set_ram_addr_mode(uc1604_handle_t *handle,
                              uc1604_ram_addr_page_mode_t page_mode,
                              uc1604_ram_addr_column_mode_t column_mode,
                              uc1604_ram_addr_edge_mode_t edge_mode);
void uc1604_set_frame_rate(uc1604_handle_t *handle, uc1604_frame_rate_t rate);
void uc1604_set_all_point(uc1604_handle_t *handle, uint8_t enable);
void uc1604_set_reverse_display(uc1604_handle_t *handle, uint8_t enable);
void uc1604_set_display(uc1604_handle_t *handle, uint8_t enable);
void uc1604_set_mapping_control(uc1604_handle_t *handle, uc1604_map_MY_t my, uc1604_map_MX_t mx);

void uc1604_soft_reset(uc1604_handle_t *handle);

void uc1604_clear_screen(uc1604_handle_t *handle);
void uc1604_show_char(uc1604_handle_t *handle, uint8_t y, uint8_t x, char ch);
void uc1604_show_string(uc1604_handle_t *handle, uint8_t y, uint8_t x, char *str);

uint8_t uc1604_gram_draw_point(uc1604_handle_t *handle, uint8_t x, uint8_t y, uint8_t data);
void uc1604_gram_draw_line(uc1604_handle_t *handle, uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1);
uint8_t uc1604_gram_fill_rect(uc1604_handle_t *handle, uint8_t left, uint8_t top, uint8_t right, uint8_t bottom, uint8_t color);
uint8_t uc1604_gram_draw_picture(uc1604_handle_t *handle, uint8_t left, uint8_t top, uint8_t right, uint8_t bottom, uint8_t *img);

uint8_t uc1604_gram_show_char(uc1604_handle_t *handle, uint8_t x, uint8_t y, char chr,
                              uc1604_font_size_t size, uint8_t mode);
void uc1604_gram_show_string(uc1604_handle_t *handle, uint8_t x, uint8_t y, char *str,
                             uc1604_font_size_t size, uint8_t mode);
void uc1604_gram_clear(uc1604_handle_t *handle);
void uc1604_gram_update(uc1604_handle_t *handle);

#endif
