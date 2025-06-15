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
    weekday = (weekday + 6) % 7;
    // 调整结果为0=星期六,1=星期日,2=星期一,...,6=星期五
    if (weekday == 0)
        return 7;
    else
        return weekday;
}

void TimeData_init(void)
{
    ds3231_basic_init();
}
void TimeData_task(void *p)
{
    while (1)
    {
    }
}

BTN2_mode_t btn2_mode = BTN2_MODE_CLOCK;
// 时钟控制
TIME_focus_t time_focus = TIME_FOCUS_NONE;
uint16_t time_focus_temp;
uint8_t temp_max_day;

// 秒表控制
time_t clock_timestamp[3] = {0, 0, 0};
uint32_t clock_timesave[3] = {0, 0, 0};
uint8_t clock_en[3] = {0, 0, 0};
uint8_t clock_focus = 0; // 1 - CLOCK_MAX

void TimeData_MODE_OK_SINGLE(void)
{
    // printf("btn_2\n");
    // 时钟模式下 单击 切换设置对象
    if (btn2_mode == BTN2_MODE_TIME)
    {
        switch (time_focus)
        {
        case TIME_FOCUS_YEAR:
            TData_time.year = time_focus_temp; // 设置年
            time_focus_temp = TData_time.month;
            break;

        case TIME_FOCUS_MONTH:
            TData_time.month = time_focus_temp; // 设置月
            time_focus_temp = TData_time.date;
            break;

        case TIME_FOCUS_DAY:
            TData_time.date = time_focus_temp; // 设置日
            time_focus_temp = TData_time.hour;
            break;

        case TIME_FOCUS_HOUR:
            TData_time.hour = time_focus_temp; // 设置时
            time_focus_temp = TData_time.minute;
            break;

        case TIME_FOCUS_MINUTE:
            TData_time.minute = time_focus_temp; // 设置分
            time_focus_temp = TData_time.second;
            break;

        case TIME_FOCUS_SECOND:
            TData_time.second = time_focus_temp; // 设置秒
            time_focus_temp = TData_time.year;
            break;

        default:
            break;
        }
        time_focus++;
        if (time_focus >= TIME_FOCUS_MAX)
        {
            time_focus = TIME_FOCUS_YEAR;
        }
        TData_time.week = calculateWeekday(TData_time.date, TData_time.month, TData_time.year);
        if (0 == isRightDate(TData_time.date, TData_time.month, TData_time.year))
            ds3231_basic_set_time(&TData_time);
        else
            printf("Wrong Date![%u.%u.%04u]\n", TData_time.date, TData_time.month, TData_time.year);
    }

    // 秒表模式下 单击 切换秒表对象
    if (btn2_mode == BTN2_MODE_CLOCK)
    {
        clock_focus++;
        if (clock_focus >= CLOCK_MAX)
        {
            clock_focus = 0;
        }
    }
}

void TimeData_MODE_OK_LONG(void)
{
    if (btn2_mode == BTN2_MODE_CLOCK)
    {
        time_focus = TIME_FOCUS_YEAR;
        time_focus_temp = TData_time.year;
        temp_max_day = get_maxDay(TData_time.month, TData_time.year);
        btn2_mode = BTN2_MODE_TIME;
    }
    else
    {
        TimeData_MODE_OK_SINGLE();
        time_focus = TIME_FOCUS_NONE;
        btn2_mode = BTN2_MODE_CLOCK;
    }
}

void TimeData_MODE_TIME_UP(void)
{

    switch (time_focus)
    {
    case TIME_FOCUS_YEAR:
        if (time_focus_temp < 2100)
            time_focus_temp++;
        if (TData_time.date > (temp_max_day = get_maxDay(TData_time.month, time_focus_temp)))
        {
            TData_time.date = temp_max_day;
        }
        // TData_time.week = calculateWeekday(TData_time.date, TData_time.month, TData_time.year);
        break;
    case TIME_FOCUS_MONTH:
        time_focus_temp++;
        if (time_focus_temp > 12)
            time_focus_temp = 1;
        if (TData_time.date > (temp_max_day = get_maxDay(time_focus_temp, TData_time.year)))
        {
            TData_time.date = temp_max_day;
        }
        // TData_time.week = calculateWeekday(TData_time.date, TData_time.month, TData_time.year);
        break;
    case TIME_FOCUS_DAY:
        time_focus_temp++;
        if (time_focus_temp > temp_max_day)
            time_focus_temp = 1;
        // TData_time.week = calculateWeekday(TData_time.date, TData_time.month, TData_time.year);
        break;
    case TIME_FOCUS_HOUR:
        time_focus_temp++;
        if (time_focus_temp > 23)
            time_focus_temp = 0;
        break;
    case TIME_FOCUS_MINUTE:
        time_focus_temp++;
        if (time_focus_temp > 59)
            time_focus_temp = 0;
        break;
    case TIME_FOCUS_SECOND:
        time_focus_temp++;
        if (time_focus_temp > 59)
            time_focus_temp = 0;
        break;

    default:
        break;
    }
}
void TimeData_MODE_TIME_DN(void)
{
    switch (time_focus)
    {
    case TIME_FOCUS_YEAR:
        if (time_focus_temp > 2000)
            time_focus_temp--;
        break;
    case TIME_FOCUS_MONTH:
        time_focus_temp--;
        if (time_focus_temp == 0)
            time_focus_temp = 12;
        break;
    case TIME_FOCUS_DAY:
        time_focus_temp--;
        if (time_focus_temp == 0)
            time_focus_temp = temp_max_day;
        break;
    case TIME_FOCUS_HOUR:
        time_focus_temp--;
        if (time_focus_temp == 0)
            time_focus_temp = 23;
        break;
    case TIME_FOCUS_MINUTE:
        time_focus_temp--;
        if (time_focus_temp == 0)
            time_focus_temp = 59;
        break;
    case TIME_FOCUS_SECOND:
        if (time_focus_temp == 0)
            time_focus_temp = 59;
        else
            time_focus_temp--;
        break;

    default:
        break;
    }
}

void TimeData_MODE_CLOCK_Single(void)
{
    // 启动
    if (clock_en[clock_focus] == 0)
    {
        clock_en[clock_focus] = 1;
        ds3231_basic_get_timestamp(&(clock_timestamp[clock_focus]));
    }
    else // 停止
    {
        clock_en[clock_focus] = 0;
        time_t timestamp_temp;
        ds3231_basic_get_timestamp(&timestamp_temp);
        clock_timesave[clock_focus] = timestamp_temp - clock_timestamp[clock_focus];
    }
}
void TimeData_MODE_CLOCK_Long(void)
{
    clock_timestamp[clock_focus] = 0;
    clock_timesave[clock_focus] = 0;
    clock_en[clock_focus] = 0;
}
