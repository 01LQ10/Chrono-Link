#include "TimeData.h"

uint8_t TData_state = 0; // 时间设置状态 0:未选中 1:选中
ds3231_time_t TData_time;

// 判断是否为闰年
bool isLeapYear(uint16_t year)
{
    if (year % 4 != 0)
    {
        return false;
    }
    else if (year % 100 != 0)
    {
        return true;
    }
    else
    {
        return (year % 400 == 0);
    }
}

bool isRightDate(uint8_t day, uint8_t month, uint16_t year)
{
    uint8_t maxDay;
    // 验证日期有效性
    if (year < 1583)
    {
        return 1;
    }

    if (month < 1 || month > 12)
    {
        return 1;
    }

    if (month == 2)
    {
        maxDay = isLeapYear(year) ? 29 : 28;
    }
    else if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        maxDay = 30;
    }
    else
    {
        maxDay = 31;
    }

    if (day < 1 || day > maxDay)
    {
        printf("erro:invalid date, %dyear%dmonth most have %d day\n", year, month, maxDay);
        return 1;
    }
    return 0;
}

uint8_t get_maxDay(uint8_t month, uint16_t year)
{
    uint8_t maxDay;
    if (month == 2)
    {
        maxDay = isLeapYear(year) ? 29 : 28;
    }
    else if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        maxDay = 30;
    }
    else
    {
        maxDay = 31;
    }
    return maxDay;
}

// 使用蔡勒公式计算星期
uint8_t calculateWeekday(uint8_t day, uint8_t month, uint16_t year)
{
    // 蔡勒公式中1月和2月要当作上一年的13月和14月
    if (month < 3)
    {
        month += 12;
        year--;
    }

    uint16_t century = year / 100;
    uint16_t yearInCentury = year % 100;

    // 蔡勒公式
    uint8_t weekday = (day + 13 * (month + 1) / 5 + yearInCentury + yearInCentury / 4 + century / 4 + 5 * century) % 7;

    // 调整结果为0=星期六,1=星期日,2=星期一,...,6=星期五
    return (weekday + 6) % 7;
}

void TimeData_init(void)
{
}
void TimeData_task(void *p)
{
    while (1)
    {
        
        // vTaskDelay(1000);
    }
    
}
