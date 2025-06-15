#ifndef __POWER__
#define __POWER__

#include "main.h"
#include <stdint.h>
#include <stdio.h>

#define POWER_MAX_NOOPTION_H 1                                                              // hour
#define POWER_MAX_NOOPTION_M 20                                                             // min
#define POWER_MAX_NOOPTION_TIME (60 * POWER_MAX_NOOPTION_M) + (POWER_MAX_NOOPTION_H * 3600) // s
#if POWER_MAX_NOOPTION_TIME > 0xFFFF
#error "POWER_MAX_NOOPTION_TIME is too large"
#endif

typedef enum
{
    POWER_STA_CHARGE = 0, // 充电
    POWER_STA_NORMAL = 1, // 耗电
    POWER_STA_CLOSE = 2   // 关闭
} Power_status_t;

extern float Power_percent; // 电量的百分比
extern float Power_voltage;

void Power_init(void);
void Power_task(uint16_t t);
void Power_on(void);
void Power_off(void);
void Power_using(void);

#endif
