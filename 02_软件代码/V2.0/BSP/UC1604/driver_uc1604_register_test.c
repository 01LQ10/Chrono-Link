/**
 * @file      driver_uc1604_register_test.c
 * @brief     driver uc1604 register test source file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-03-15
 */

#include "driver_uc1604_register_test.h"
#include <stdlib.h>

static uc1604_handle_t gs_handle;        /**< uc1604 handle */

/**
 * @brief  register test
 * @return status code
 *         - 0 success
 *         - 1 test failed
 * @note   none
 */
uint8_t uc1604_register_test(void)
{
    uint8_t res;
    int8_t offset, offset_check;
    uint8_t status;
    float o, o_check;
    uc1604_info_t info;
    uc1604_time_t time_in, time_out;
    uc1604_alarm1_mode_t mode1;
    uc1604_alarm2_mode_t mode2;
    uc1604_bool_t enable;
    uc1604_pin_t pin;
    
    /* link functions */
    DRIVER_uc1604_LINK_INIT(&gs_handle, uc1604_handle_t);
    DRIVER_uc1604_LINK_IIC_INIT(&gs_handle, uc1604_interface_iic_init);
    DRIVER_uc1604_LINK_IIC_DEINIT(&gs_handle, uc1604_interface_iic_deinit);
    DRIVER_uc1604_LINK_IIC_READ(&gs_handle, uc1604_interface_iic_read);
    DRIVER_uc1604_LINK_IIC_WRITE(&gs_handle, uc1604_interface_iic_write);
    DRIVER_uc1604_LINK_DELAY_MS(&gs_handle, uc1604_interface_delay_ms);
    DRIVER_uc1604_LINK_DEBUG_PRINT(&gs_handle, uc1604_interface_debug_print);
    DRIVER_uc1604_LINK_RECEIVE_CALLBACK(&gs_handle, uc1604_interface_receive_callback);
    
    /* get uc1604 info */
    res = uc1604_info(&info);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get info failed.\n");
       
        return 1;
    }
    else
    {
        /* print uc1604 info */
        uc1604_interface_debug_print("uc1604: chip is %s.\n", info.chip_name);
        uc1604_interface_debug_print("uc1604: manufacturer is %s.\n", info.manufacturer_name);
        uc1604_interface_debug_print("uc1604: interface is %s.\n", info.interface);
        uc1604_interface_debug_print("uc1604: driver version is %d.%d.\n", info.driver_version / 1000, (info.driver_version % 1000) / 100);
        uc1604_interface_debug_print("uc1604: min supply voltage is %0.1fV.\n", info.supply_voltage_min_v);
        uc1604_interface_debug_print("uc1604: max supply voltage is %0.1fV.\n", info.supply_voltage_max_v);
        uc1604_interface_debug_print("uc1604: max current is %0.2fmA.\n", info.max_current_ma);
        uc1604_interface_debug_print("uc1604: max temperature is %0.1fC.\n", info.temperature_max);
        uc1604_interface_debug_print("uc1604: min temperature is %0.1fC.\n", info.temperature_min);
    }
    
    /* start register test */
    uc1604_interface_debug_print("uc1604: start register test.\n");
    
    /* init uc1604 */
    res = uc1604_init(&gs_handle);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: init failed.\n");
        
        return 1;
    }
    
    /* uc1604_set_time/uc1604_get_time test */
    uc1604_interface_debug_print("uc1604: uc1604_set_time/uc1604_get_time test.\n");
    
    /* 12H format */
    time_in.format = uc1604_FORMAT_12H;
    time_in.am_pm = uc1604_PM;
    time_in.year = rand() % 100 + 2000;
    time_in.month = rand() % 12 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.week = rand() % 7 + 1;
    time_in.hour = rand() % 11 + 1;
    time_in.minute = rand() % 60;
    time_in.second = rand() % 60;
    uc1604_interface_debug_print("uc1604: set time %04d-%02d-%02d PM %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res  = uc1604_set_time(&gs_handle, &time_in);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set time failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    res = uc1604_get_time(&gs_handle, &time_out);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get time failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check time %s.\n", (memcmp(&time_in, &time_out, sizeof(uc1604_time_t))==0)?"ok":"error");
    
    /* 24H format */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = rand() % 100 + 2090;
    time_in.month = rand() % 12 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.week = rand() % 7 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = rand() % 60;
    uc1604_interface_debug_print("uc1604: set time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res  = uc1604_set_time(&gs_handle, &time_in);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set time failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    res = uc1604_get_time(&gs_handle, &time_out);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get time failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check time %s.\n", (memcmp(&time_in, &time_out, sizeof(uc1604_time_t))==0)?"ok":"error");
    
    /* uc1604_set_alarm1/uc1604_get_alarm1 test */
    uc1604_interface_debug_print("uc1604: uc1604_set_alarm1/uc1604_get_alarm1 test.\n");
    
    /* 12H format */
    time_in.format = uc1604_FORMAT_12H;
    time_in.am_pm = uc1604_PM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = 1;
    time_in.hour = rand() % 11 + 1;
    time_in.minute = rand() % 60;
    time_in.second = rand() % 60;
    uc1604_interface_debug_print("uc1604: set alarm1 time %04d-%02d-%02d PM %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm1(&gs_handle, &time_in, uc1604_ALARM1_MODE_WEEK_HOUR_MINUTE_SECOND_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    res = uc1604_get_alarm1(&gs_handle, &time_out, &mode1);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    time_in.date = 0;
    uc1604_interface_debug_print("uc1604: check alarm1 time %s.\n", (memcmp(&time_in, &time_out, sizeof(uc1604_time_t))==0)?"ok":"error");
    
    /* 24H format */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = rand() % 60;
    uc1604_interface_debug_print("uc1604: set alarm1 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm1(&gs_handle, &time_in, uc1604_ALARM1_MODE_WEEK_HOUR_MINUTE_SECOND_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    res = uc1604_get_alarm1(&gs_handle, &time_out, &mode1);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    time_in.date = 0;
    uc1604_interface_debug_print("uc1604: check alarm1 time %s.\n", (memcmp(&time_in, &time_out, sizeof(uc1604_time_t))==0)?"ok":"error");
    
    /* ALARM1_MODE_ONCE_A_SECOND */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = rand() % 60;
    uc1604_interface_debug_print("uc1604: set alarm1 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm1(&gs_handle, &time_in, uc1604_ALARM1_MODE_ONCE_A_SECOND);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set alarm1 mode ALARM1_MODE_ONCE_A_SECOND.\n");
    res = uc1604_get_alarm1(&gs_handle, &time_out, &mode1);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm1 mode %s.\n", (mode1 == uc1604_ALARM1_MODE_ONCE_A_SECOND)?"ok":"error");
    
    /* ALARM1_MODE_SECOND_MATCH */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = rand() % 60;
    uc1604_interface_debug_print("uc1604: set alarm1 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm1(&gs_handle, &time_in, uc1604_ALARM1_MODE_SECOND_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set alarm1 mode ALARM1_MODE_SECOND_MATCH.\n");
    res = uc1604_get_alarm1(&gs_handle, &time_out, &mode1);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm1 mode %s.\n", (mode1 == uc1604_ALARM1_MODE_SECOND_MATCH)?"ok":"error");
    
    /* ALARM1_MODE_MINUTE_SECOND_MATCH */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = rand() % 60;
    uc1604_interface_debug_print("uc1604: set alarm1 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm1(&gs_handle, &time_in, uc1604_ALARM1_MODE_MINUTE_SECOND_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set alarm1 mode ALARM1_MODE_MINUTE_SECOND_MATCH.\n");
    res = uc1604_get_alarm1(&gs_handle, &time_out, &mode1);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm1 mode %s.\n", (mode1 == uc1604_ALARM1_MODE_MINUTE_SECOND_MATCH)?"ok":"error"); 
    
    /* ALARM1_MODE_HOUR_MINUTE_SECOND_MATCH */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = rand() % 60;
    uc1604_interface_debug_print("uc1604: set alarm1 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm1(&gs_handle, &time_in, uc1604_ALARM1_MODE_HOUR_MINUTE_SECOND_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set alarm1 mode ALARM1_MODE_HOUR_MINUTE_SECOND_MATCH.\n");
    res = uc1604_get_alarm1(&gs_handle, &time_out, &mode1);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm1 mode %s.\n", (mode1 == uc1604_ALARM1_MODE_HOUR_MINUTE_SECOND_MATCH)?"ok":"error"); 
    
    /* uc1604_ALARM1_MODE_DATE_HOUR_MINUTE_SECOND_MATCH */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = rand() % 60;
    uc1604_interface_debug_print("uc1604: set alarm1 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm1(&gs_handle, &time_in, uc1604_ALARM1_MODE_DATE_HOUR_MINUTE_SECOND_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set alarm1 mode ALARM1_MODE_DATE_HOUR_MINUTE_SECOND_MATCH.\n");
    res = uc1604_get_alarm1(&gs_handle, &time_out, &mode1);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm1 mode %s.\n", (mode1 == uc1604_ALARM1_MODE_DATE_HOUR_MINUTE_SECOND_MATCH)?"ok":"error"); 
    
    /* uc1604_ALARM1_MODE_WEEK_HOUR_MINUTE_SECOND_MATCH */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = rand() % 60;
    uc1604_interface_debug_print("uc1604: set alarm1 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm1(&gs_handle, &time_in, uc1604_ALARM1_MODE_WEEK_HOUR_MINUTE_SECOND_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set alarm1 mode ALARM1_MODE_WEEK_HOUR_MINUTE_SECOND_MATCH.\n");
    res = uc1604_get_alarm1(&gs_handle, &time_out, &mode1);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm1 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm1 mode %s.\n", (mode1 == uc1604_ALARM1_MODE_WEEK_HOUR_MINUTE_SECOND_MATCH)?"ok":"error"); 
    
    /* uc1604_set_alarm2/uc1604_get_alarm2 test */
    uc1604_interface_debug_print("uc1604: uc1604_set_alarm2/uc1604_get_alarm2 test.\n");
    
    /* 12H format */
    time_in.format = uc1604_FORMAT_12H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 11 + 1;
    time_in.minute = rand() % 60;
    time_in.second = 0;
    uc1604_interface_debug_print("uc1604: set alarm2 time %04d-%02d-%02d PM %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm2(&gs_handle, &time_in, uc1604_ALARM2_MODE_WEEK_HOUR_MINUTE_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    res = uc1604_get_alarm2(&gs_handle, &time_out, &mode2);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    time_in.date = 0;
    uc1604_interface_debug_print("uc1604: check alarm2 time %s.\n", (memcmp(&time_in, &time_out, sizeof(uc1604_time_t))==0)?"ok":"error");
    
    /* 24H format */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = 0;
    uc1604_interface_debug_print("uc1604: set alarm2 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm2(&gs_handle, &time_in, uc1604_ALARM2_MODE_WEEK_HOUR_MINUTE_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    res = uc1604_get_alarm2(&gs_handle, &time_out, &mode2);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    time_in.date = 0;
    uc1604_interface_debug_print("uc1604: check alarm2 time %s.\n", (memcmp(&time_in, &time_out, sizeof(uc1604_time_t))==0)?"ok":"error");
    
    /* uc1604_ALARM2_MODE_ONCE_A_MINUTE */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = 0;
    uc1604_interface_debug_print("uc1604: set alarm2 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm2(&gs_handle, &time_in, uc1604_ALARM2_MODE_ONCE_A_MINUTE);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set mode ALARM2_MODE_ONCE_A_MINUTE.\n");
    res = uc1604_get_alarm2(&gs_handle, &time_out, &mode2);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm2 time %s.\n", (mode2 == uc1604_ALARM2_MODE_ONCE_A_MINUTE)?"ok":"error");
    
    /* ALARM2_MODE_MINUTE_MATCH */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = 0;
    uc1604_interface_debug_print("uc1604: set alarm2 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm2(&gs_handle, &time_in, uc1604_ALARM2_MODE_MINUTE_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set mode ALARM2_MODE_MINUTE_MATCH.\n");
    res = uc1604_get_alarm2(&gs_handle, &time_out, &mode2);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm2 time %s.\n", (mode2 == uc1604_ALARM2_MODE_MINUTE_MATCH)?"ok":"error");
    
    /* ALARM2_MODE_HOUR_MINUTE_MATCH */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = 0;
    uc1604_interface_debug_print("uc1604: set alarm2 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm2(&gs_handle, &time_in, uc1604_ALARM2_MODE_HOUR_MINUTE_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set mode ALARM2_MODE_HOUR_MINUTE_MATCH.\n");
    res = uc1604_get_alarm2(&gs_handle, &time_out, &mode2);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm2 time %s.\n", (mode2 == uc1604_ALARM2_MODE_HOUR_MINUTE_MATCH)?"ok":"error");
    
    /* uc1604_ALARM2_MODE_DATE_HOUR_MINUTE_MATCH */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = 0;
    uc1604_interface_debug_print("uc1604: set alarm2 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm2(&gs_handle, &time_in, uc1604_ALARM2_MODE_DATE_HOUR_MINUTE_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set mode ALARM2_MODE_DATE_HOUR_MINUTE_MATCH.\n");
    res = uc1604_get_alarm2(&gs_handle, &time_out, &mode2);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm2 time %s.\n", (mode2 == uc1604_ALARM2_MODE_DATE_HOUR_MINUTE_MATCH)?"ok":"error");
    
    /* uc1604_ALARM2_MODE_WEEK_HOUR_MINUTE_MATCH */
    time_in.format = uc1604_FORMAT_24H;
    time_in.am_pm = uc1604_AM;
    time_in.year = 0;
    time_in.month = 0;
    time_in.week = rand() % 7 + 1;
    time_in.date = rand() % 20 + 1;
    time_in.hour = rand() % 24;
    time_in.minute = rand() % 60;
    time_in.second = 0;
    uc1604_interface_debug_print("uc1604: set alarm2 time %04d-%02d-%02d %02d:%02d:%02d %d.\n",
                                 time_in.year, time_in.month, time_in.date,
                                 time_in.hour, time_in.minute, time_in.second, time_in.week
                                );
    res = uc1604_set_alarm2(&gs_handle, &time_in, uc1604_ALARM2_MODE_WEEK_HOUR_MINUTE_MATCH);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set mode ALARM2_MODE_WEEK_HOUR_MINUTE_MATCH.\n");
    res = uc1604_get_alarm2(&gs_handle, &time_out, &mode2);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm2 failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm2 time %s.\n", (mode2 == uc1604_ALARM2_MODE_WEEK_HOUR_MINUTE_MATCH)?"ok":"error");
    
    /* uc1604_set_oscillator/uc1604_get_oscillator test */
    uc1604_interface_debug_print("uc1604: uc1604_set_oscillator/uc1604_get_oscillator test.\n");
    
    /* enable */
    res = uc1604_set_oscillator(&gs_handle, uc1604_BOOL_TRUE);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set oscillator failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: enable.\n");
    res = uc1604_get_oscillator(&gs_handle, &enable);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get oscillator failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check bool %s.\n", (enable == uc1604_BOOL_TRUE)?"ok":"error");
    
    /* disable */
    res = uc1604_set_oscillator(&gs_handle, uc1604_BOOL_FALSE);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set oscillator failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: disable.\n");
    res = uc1604_get_oscillator(&gs_handle, &enable);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get oscillator failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check bool %s.\n", (enable == uc1604_BOOL_FALSE)?"ok":"error");
    
    /* uc1604_set_alarm_interrupt/uc1604_get_alarm_interrupt */
    uc1604_interface_debug_print("uc1604: uc1604_set_alarm_interrupt/uc1604_get_alarm_interrupt test.\n");
    
    /* alarm1 enable*/
    res = uc1604_set_alarm_interrupt(&gs_handle, uc1604_ALARM_1, uc1604_BOOL_TRUE);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm interrupt failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: alarm1 enable.\n");
    res = uc1604_get_alarm_interrupt(&gs_handle, uc1604_ALARM_1, &enable);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm interrupt failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm1 bool %s.\n", (enable == uc1604_BOOL_TRUE)?"ok":"error");
    
    /* alarm1 disable*/
    res = uc1604_set_alarm_interrupt(&gs_handle, uc1604_ALARM_1, uc1604_BOOL_FALSE);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm interrupt failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: alarm1 disable.\n");
    res = uc1604_get_alarm_interrupt(&gs_handle, uc1604_ALARM_1, &enable);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm interrupt failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm1 bool %s.\n", (enable == uc1604_BOOL_FALSE)?"ok":"error");
    
    /* alarm2 enable*/
    res = uc1604_set_alarm_interrupt(&gs_handle, uc1604_ALARM_2, uc1604_BOOL_TRUE);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm interrupt failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: alarm2 enable.\n");
    res = uc1604_get_alarm_interrupt(&gs_handle, uc1604_ALARM_2, &enable);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm interrupt failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm2 bool %s.\n", (enable == uc1604_BOOL_TRUE)?"ok":"error");
    
    /* alarm2 disable*/
    res = uc1604_set_alarm_interrupt(&gs_handle, uc1604_ALARM_2, uc1604_BOOL_FALSE);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set alarm interrupt failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: alarm2 disable.\n");
    res = uc1604_get_alarm_interrupt(&gs_handle, uc1604_ALARM_2, &enable);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get alarm interrupt failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check alarm2 bool %s.\n", (enable == uc1604_BOOL_FALSE)?"ok":"error");
    
    /* uc1604_set_pin/uc1604_get_pin */
    uc1604_interface_debug_print("uc1604: uc1604_set_pin/uc1604_get_pin test.\n");
    
    /* set square wave pin */
    res = uc1604_set_pin(&gs_handle, uc1604_PIN_SQUARE_WAVE);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set pin failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set square wave pin.\n");
    res = uc1604_get_pin(&gs_handle, &pin);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get pin failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check pin %s.\n", (pin == uc1604_PIN_SQUARE_WAVE)?"ok":"error");
    
    /* set interrupt pin */
    res = uc1604_set_pin(&gs_handle, uc1604_PIN_INTERRUPT);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set pin failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set interrupt pin.\n");
    res = uc1604_get_pin(&gs_handle, &pin);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get pin failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check pin %s.\n", (pin == uc1604_PIN_INTERRUPT)?"ok":"error");
    
    /* uc1604_set_square_wave/uc1604_get_square_wave */
    uc1604_interface_debug_print("uc1604: uc1604_set_square_wave/uc1604_get_square_wave test.\n");
    
    /* enable */
    res = uc1604_set_square_wave(&gs_handle, uc1604_BOOL_TRUE);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set square wave failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set enable.\n");
    res = uc1604_get_square_wave(&gs_handle, &enable);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get square wave failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check bool %s.\n", (enable == uc1604_BOOL_TRUE)?"ok":"error");
    
    /* disable */
    res = uc1604_set_square_wave(&gs_handle, uc1604_BOOL_FALSE);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set square wave failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set disable.\n");
    res = uc1604_get_square_wave(&gs_handle, &enable);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get square wave failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check bool %s.\n", (enable == uc1604_BOOL_FALSE)?"ok":"error");
    
    /* uc1604_set_32khz_output/uc1604_get_32khz_output */
    uc1604_interface_debug_print("uc1604: uc1604_set_32khz_output/uc1604_get_32khz_output test.\n");
    
    /* enable */
    res = uc1604_set_32khz_output(&gs_handle, uc1604_BOOL_TRUE);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set 32khz output failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: enable.\n");
    res = uc1604_get_32khz_output(&gs_handle, &enable);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get 32khz output failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check bool %s.\n", (enable == uc1604_BOOL_TRUE)?"ok":"error");
    
    /* disable */
    res = uc1604_set_32khz_output(&gs_handle, uc1604_BOOL_FALSE);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set 32khz output failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: disable.\n");
    res = uc1604_get_32khz_output(&gs_handle, &enable);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get 32khz output failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check bool %s.\n", (enable == uc1604_BOOL_FALSE)?"ok":"error");
    
    /* uc1604_set_aging_offset/uc1604_get_aging_offset */
    uc1604_interface_debug_print("uc1604: uc1604_set_aging_offset/uc1604_get_aging_offset test.\n");
    offset = -(rand() % 128);
    res = uc1604_set_aging_offset(&gs_handle, offset);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: set aging offset failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: set offset %d.\n", offset);
    res = uc1604_get_aging_offset(&gs_handle, (int8_t *)&offset_check);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get aging offset failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check offset %s.\n", (offset_check == offset)?"ok":"error");
    
    /* uc1604_get_status_offset */
    uc1604_interface_debug_print("uc1604: uc1604_get_status test.\n");
    res = uc1604_get_status(&gs_handle, (uint8_t *)&status);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: get status failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: check status 0x%02X.\n", status);
    
    /* uc1604_aging_offset_convert_to_register/uc1604_aging_offset_convert_to_data test */
    uc1604_interface_debug_print("uc1604: uc1604_aging_offset_convert_to_register/uc1604_aging_offset_convert_to_data test.\n");
    o = (float)(rand() % 100) /100.0f;
    res = uc1604_aging_offset_convert_to_register(&gs_handle, o, (int8_t *)&offset);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: aging offset convert to register failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: offset is %d.\n", offset);
    res = uc1604_aging_offset_convert_to_data(&gs_handle, offset, (float *)&o_check);
    if (res != 0)
    {
        uc1604_interface_debug_print("uc1604: aging offset convert to data failed.\n");
        (void)uc1604_deinit(&gs_handle);
        
        return 1;
    }
    uc1604_interface_debug_print("uc1604: offset is %0.3f.\n", o);
    uc1604_interface_debug_print("uc1604: convert offset is %0.3f.\n", o_check);
    
    /* finish register test */
    uc1604_interface_debug_print("uc1604: finish register test.\n");
    (void)uc1604_deinit(&gs_handle);
    
    return 0;
}
