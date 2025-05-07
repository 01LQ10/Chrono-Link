#include "UI.h"
#include "driver_uc1604_basic.h"
#include "SensorData.h"
#include "TimeData.h"
#include "MyButton_task.h"

#include "logo.h"




char UI_week[7][4] = {
    "MON",
    "TUE",
    "WED",
    "THU",
    "FRI",
    "SAT",
    "SUN",
};

void UI_draw_init(void)
{
    uc1604_clear_screen(&LCD_handle);
    uc1604_gram_clear(&LCD_handle);
    // UI 绘制
    uc1604_gram_show_string(&LCD_handle, UI_hour_x, UI_hour_y, "  :  :", UC1604_FONT_SIZE_16x8, 1);
    // uc1604_gram_show_string(&LCD_handle, UI_CNT_STR_x, UI_CNT_STR_y, "NU", UC1604_FONT_SIZE_8x5, 1);
    uc1604_gram_show_string(&LCD_handle, UI_CNT_STR_x, UI_CNT_STR_y, "N", UC1604_FONT_SIZE_16x8, 1);

// logo
// uc1604_gram_draw_picture(&LCD_handle,
//                          UI_LOGO_temp_x, UI_LOGO_temp_y,
//                          UI_LOGO_temp_x + 14, UI_LOGO_temp_y + 14,
//                          (uint8_t *)gImage_temperat);
// uc1604_gram_draw_picture(&LCD_handle,
//                          UI_LOGO_hum_x, UI_LOGO_hum_y,
//                          UI_LOGO_hum_x + 14, UI_LOGO_hum_y + 14,
//                          (uint8_t *)gImage_humidity);
// uc1604_gram_draw_picture(&LCD_handle,
//                          UI_LOGO_press_x, UI_LOGO_press_y,
//                          UI_LOGO_press_x + 14, UI_LOGO_press_y + 14,
//                          (uint8_t *)gImage_pressure);
#define UI_edge_full(object)                                                                                                                \
    uc1604_gram_draw_line(&LCD_handle, UI_LOGO_##object##_x - 1, UI_LOGO_##object##_y, UI_LOGO_##object##_x - 1, UI_LOGO_##object##_y + 8); \
    uc1604_gram_draw_line(&LCD_handle, UI_LOGO_##object##_x - 1, UI_LOGO_##object##_y + 8, UI_LOGO_##object##_x + 5, UI_LOGO_##object##_y + 8)

    uc1604_gram_show_string(&LCD_handle, UI_LOGO_temp_x, UI_LOGO_temp_y, "T", UC1604_FONT_SIZE_8x5, 0);
    UI_edge_full(temp);
    uc1604_gram_show_string(&LCD_handle, UI_LOGO_hum_x, UI_LOGO_hum_y, "H", UC1604_FONT_SIZE_8x5, 0);
    UI_edge_full(hum);
    uc1604_gram_show_string(&LCD_handle, UI_LOGO_press_x, UI_LOGO_press_y, "P", UC1604_FONT_SIZE_8x5, 0);
    UI_edge_full(press);

    // clock
    // uc1604_gram_draw_line(&LCD_handle, UI_clock_num_x + 2, UI_clock_num_max_y + 6, UI_clock_num_max_x + 2, UI_clock_num_y + 1);
    uc1604_gram_draw_line(&LCD_handle, UI_clock_num_x + 10, UI_clock_num_y, UI_clock_num_x + 10, UI_clock_num_y + 16);
    uc1604_gram_show_char(&LCD_handle, UI_clock_num_max_x, UI_clock_num_max_y, '0' + CLOCK_MAX, UC1604_FONT_SIZE_16x8, 1);

    uc1604_gram_update(&LCD_handle);
}

#define UI_FOCUS_VALUE(PART, part) ((time_focus == TIME_FOCUS_##PART) ? time_focus_temp : TData_time.part)

void UI_update(void *p)
{
    char str[10];
    time_t UI_time_temp;

    while (1)
    {
        vTaskSuspendAll(); // 挂起任务
        ds3231_get_time(&time_handle, &TData_time);
        ds3231_basic_get_timestamp(&UI_time_temp);
        uc1604_gram_update(&LCD_handle);
         xTaskResumeAll(); // 恢复任务调度
        // 年
        sprintf(str, "%04u", UI_FOCUS_VALUE(YEAR, year));
        uc1604_gram_show_string(&LCD_handle, UI_year_x, UI_year_y, str,
                                UC1604_FONT_SIZE_8x5, !(time_focus == TIME_FOCUS_YEAR));
        // 星期
        uc1604_gram_show_string(&LCD_handle, UI_week_x, UI_week_y, UI_week[TData_time.week - 1],
                                UC1604_FONT_SIZE_8x5, 1);
        // 月
        sprintf(str, "%02u", UI_FOCUS_VALUE(MONTH, month));
        uc1604_gram_show_string(&LCD_handle, UI_month_x, UI_month_y, str,
                                UC1604_FONT_SIZE_8x5, !(time_focus == TIME_FOCUS_MONTH));
        // 日
        sprintf(str, "%02u", UI_FOCUS_VALUE(DAY, date));
        uc1604_gram_show_string(&LCD_handle, UI_day_x, UI_day_y, str,
                                UC1604_FONT_SIZE_8x5, !(time_focus == TIME_FOCUS_DAY));
        // 时
        sprintf(str, "%02u", UI_FOCUS_VALUE(HOUR, hour));
        uc1604_gram_show_string(&LCD_handle, UI_hour_x, UI_hour_y, str,
                                UC1604_FONT_SIZE_16x8, !(time_focus == TIME_FOCUS_HOUR));
        // 分
        sprintf(str, "%02u", UI_FOCUS_VALUE(MINUTE, minute));
        uc1604_gram_show_string(&LCD_handle, UI_minute_x, UI_minute_y, str,
                                UC1604_FONT_SIZE_16x8, !(time_focus == TIME_FOCUS_MINUTE));
        // 秒
        sprintf(str, "%02u", UI_FOCUS_VALUE(SECOND, second));
        uc1604_gram_show_string(&LCD_handle, UI_second_x, UI_second_y, str,
                                UC1604_FONT_SIZE_16x8, !(time_focus == TIME_FOCUS_SECOND));
        // 计数
        sprintf(str, "%02u", COUNT_NUM);
        // uc1604_gram_show_string(&LCD_handle, UI_CNT_NUM_x, UI_CNT_NUM_y, str, UC1604_FONT_SIZE_8x5, 1);
        uc1604_gram_show_string(&LCD_handle, UI_CNT_NUM_x, UI_CNT_NUM_y, str, UC1604_FONT_SIZE_16x8, 1);

        // 秒表 计数
        UI_time_temp = (UI_time_temp - clock_timestamp[clock_focus]) * clock_en[clock_focus] + clock_timesave[clock_focus];
        sprintf(str, "%02u:%02u:%02u", (UI_time_temp / 3600) % 24, (UI_time_temp % 3600) / 60, UI_time_temp % 60);
        // sprintf(str, "%08u", UI_time_temp);
        uc1604_gram_show_string(&LCD_handle, UI_clock_cnt_x, UI_clock_cnt_y, str, UC1604_FONT_SIZE_16x8, 1);

        // 秒表 id
        uc1604_gram_show_char(&LCD_handle, UI_clock_num_x, UI_clock_num_y, '1' + clock_focus, UC1604_FONT_SIZE_16x8, !clock_en[clock_focus]);

        // 温度
        sprintf(str, "%02.1f", SData_Fusion_Temp);
        uc1604_gram_show_string(&LCD_handle, UI_LOGO_temp_v_x, UI_LOGO_temp_v_y, str, UC1604_FONT_SIZE_8x5, 1);

        // 湿度
        sprintf(str, "%02u%%", SData_AHT20_Humi);
        uc1604_gram_show_string(&LCD_handle, UI_LOGO_hum_v_x, UI_LOGO_hum_v_y, str, UC1604_FONT_SIZE_8x5, 1);

        // 大气压
        sprintf(str, "%d,%d ", (int)SData_BMP280_Press_hpa, (int)SData_BMP280_Press_mmHg);
        uc1604_gram_show_string(&LCD_handle, UI_LOGO_press_v_x, UI_LOGO_press_v_y, str, UC1604_FONT_SIZE_8x5, 1);

//		HAL_Delay(500);
        vTaskDelay(250);
    }
}

