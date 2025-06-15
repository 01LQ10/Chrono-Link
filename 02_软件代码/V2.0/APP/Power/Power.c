#include "Power.h"
#include "adc.h"
#include "BackLight.h"

Power_status_t Power_status = POWER_STA_NORMAL;
float Power_percent = 100;  // 电量的百分比
float Power_percent_last;   // 上一次的百分比
float Power_voltage = 3.7;  // 电池电压值
uint16_t Power_raw = 0;     // ADC原始值
uint16_t Power_runtime = 0; // 系统运行时间 s

void Power_init(void)
{
    MX_ADC1_Init();
}

uint8_t Power_read_volat(uint16_t *raw, float *voltage)
{
    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
        // Read ADC value
        *raw = (uint16_t)HAL_ADC_GetValue(&hadc1);
        *voltage = (float)(*raw) / 4096.0 * 3.3 * (19.3 / 9.6);
        // printf("B: %u,%.2f\r\n", raw, voltage);
        return 0; // Success
    }
    else
        return 1;
}

void Power_on(void)
{
    HAL_GPIO_WritePin(POW_CT_GPIO_Port, POW_CT_Pin, GPIO_PIN_SET);
}

void Power_off(void)
{
    HAL_GPIO_WritePin(POW_CT_GPIO_Port, POW_CT_Pin, GPIO_PIN_RESET);
    Power_status = POWER_STA_CLOSE;
    BackLight_set_bright(0);
    while (1)
        ;
}

// 运行中
void Power_using(void)
{
    Power_runtime = 0;
}

void Power_task(uint16_t t)
{

    if (t % 1000 == 0)
    {
        Power_read_volat(&Power_raw, &Power_voltage);
        Power_percent_last = Power_percent;
        Power_percent = (Power_voltage - 3.7f) / (4.08f - 3.7f) * 100.0f;

        if (Power_percent > Power_percent_last)
            Power_percent = Power_percent_last;
        if (Power_percent >= 100)
            Power_percent = 100;
        if (Power_percent <= 0)
            Power_percent = 0;

        if (Power_voltage > 4.5)
        {
            Power_status = POWER_STA_CHARGE;
            Power_percent = 100;
        }
        else if (Power_voltage < 3.65)
        {
            Power_off();
        }
        else
            Power_status = POWER_STA_NORMAL;

        // printf("P: %u, %.2fV, %.2f%%\r\n", Power_raw, Power_voltage, Power_percent);

        Power_runtime += 1;
        if (Power_runtime > POWER_MAX_NOOPTION_TIME)
        {
            Power_off();
        }
    }
}
