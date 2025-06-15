#include "TEMT6000.h"
#include <stdio.h>

void TEMT6000_init(void)
{
    MX_ADC2_Init();
}
void TEMT6000_deinit(void)
{
}
uint8_t TEMT6000_read_raw(uint16_t *raw)
{
    HAL_ADC_Start(&hadc2);
    if (HAL_ADC_PollForConversion(&hadc2, 10) == HAL_OK)
    {
        // Read ADC value
        *raw = (uint16_t)HAL_ADC_GetValue(&hadc2);
        return 0; // Success
    }
    else
        return 1;
}
uint8_t TEMT6000_read_fliter(float *fliter)
{
    uint16_t raw;
    float fliter_temp;
    if (TEMT6000_read_raw(&raw) == 0)
    {
        fliter_temp = (float)raw / (float)(0xFFFF >> (16 - TEMT6000_ADC_BIT));
        *fliter = 0.02f * fliter_temp + 0.98f * (*fliter);
        return 0;
    }
    else
        return 1;
}

uint8_t TEMT6000_read_test(uint8_t time)
{
    uint8_t i;
    uint16_t raw;
    float volat;
    TEMT6000_init();

    for (i = 0; i < time; i++)
    {
        if (TEMT6000_read_raw(&raw) == 0)
        {
            volat = (float)raw / 4096.0 * 3.3;
            printf("%u/%u [TEMT6000] %u %f\r\n", i+1, time, raw, volat);
        }
        else
        {
            printf("TEMT6000: read error at %u\r\n", i);
            return 1;
        }
        HAL_Delay(1000);
    }
    return 0;
}
