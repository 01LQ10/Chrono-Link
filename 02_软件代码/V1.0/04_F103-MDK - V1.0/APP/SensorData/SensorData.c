#include "SensorData.h"
// #include "FreeRTOS.h"
// #include "task.h"

float SData_Fusion_Temp = 25;  // 融合温度 摄氏度
uint8_t SData_AHT20_Humi = 25; // 相对湿度 %
float SData_BMP280_Press = 1024;
float SData_BMP280_Press_hpa = 102.4; // 大气压 百帕
float SData_BMP280_Press_mmHg = 760;  // 大气压 毫米汞柱

void SensorData_init(void)
{
    aht20_basic_init();
    bmp280_basic_init(BMP280_INTERFACE_IIC, BMP280_ADDRESS_ADO_LOW);
}
void SensorData_task(void *p)
{
    float AHT20_Temp;
    uint8_t AHT20_Humi;
    float BMP280_Temp;
    float BMP280_Press;
    while (1)
    {
        // vTaskSuspendAll(); // 挂起任务
        aht20_basic_read(&AHT20_Temp, &AHT20_Humi);
        bmp280_basic_read(&BMP280_Temp, &BMP280_Press);
        //                                    湿度              温度                气压   
        printf("SD:%u,%.2f,%.2f\n", SData_AHT20_Humi, SData_Fusion_Temp, SData_BMP280_Press);
        // xTaskResumeAll(); // 恢复任务调度

        SData_Fusion_Temp = 0.8 * SData_Fusion_Temp + 0.2 * (AHT20_Temp * 0.5 + BMP280_Temp * 0.5);
        SData_AHT20_Humi = 0.8 * SData_AHT20_Humi + 0.2 * AHT20_Humi;
        SData_BMP280_Press = 0.8 * SData_BMP280_Press + 0.2 * BMP280_Press;
        SData_BMP280_Press_hpa = BMP280_Press / 100.0f;
        SData_BMP280_Press_mmHg = BMP280_Press / 133.3223f;

        // vTaskDelay(110);
    }
}
