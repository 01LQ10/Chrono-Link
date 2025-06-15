#ifndef __UI_H__
#define __UI_H__

#include <stdint.h>
#include <math.h>
#include <stdio.h>

#define UI_POW_v_x 5
#define UI_POW_v_y 3

#define UI_Bright_v_x 88
#define UI_Bright_v_y 3

#define UI_year_x 5
#define UI_year_y 15
#define UI_week_x (UI_year_x + 3)
#define UI_week_y (UI_year_y + 8)
#define UI_month_x (UI_year_x + 5 * 6)
#define UI_month_y UI_year_y
#define UI_day_x UI_month_x
#define UI_day_y UI_week_y
#define UI_hour_x (UI_month_x + 3 * 6)
#define UI_hour_y UI_year_y
#define UI_minute_x (UI_hour_x + 3 * 8)
#define UI_minute_y UI_year_y
#define UI_second_x (UI_minute_x + 3 * 8)
#define UI_second_y UI_year_y

// CNT
#define UI_CNT_STR_x 2
#define UI_CNT_STR_y (UI_week_y + 11)
#define UI_CNT_NUM_x 10
#define UI_CNT_NUM_y (UI_CNT_STR_y + 0)

// CLOCK
#define UI_clock_cnt_x (UI_CNT_STR_x + 32)
#define UI_clock_cnt_y (UI_CNT_STR_y + 0)
#define UI_clock_num_x (UI_clock_cnt_x + 8*8 + 6)
#define UI_clock_num_y (UI_clock_cnt_y)
#define UI_clock_num_max_x (UI_clock_num_x + 13)
#define UI_clock_num_max_y (UI_clock_num_y + 0)

// LOGO
#define UI_LOGO_temp_x 5
#define UI_LOGO_temp_y 63 - 10
#define UI_LOGO_hum_x (UI_LOGO_temp_x + 34)
#define UI_LOGO_hum_y UI_LOGO_temp_y
#define UI_LOGO_press_x (UI_LOGO_hum_x + 28)
#define UI_LOGO_press_y UI_LOGO_temp_y

#define UI_LOGO_temp_v_x (UI_LOGO_temp_x + 8)
#define UI_LOGO_temp_v_y (UI_LOGO_temp_y + 0)
#define UI_LOGO_hum_v_x (UI_LOGO_hum_x + 8)
#define UI_LOGO_hum_v_y (UI_LOGO_hum_y + 0)
#define UI_LOGO_press_v_x (UI_LOGO_press_x + 8)
#define UI_LOGO_press_v_y (UI_LOGO_press_y + 0)

void UI_draw_init(void);
void UI_update(uint16_t t);

#endif
