#ifndef __SENSOR_DATA__
#define __SENSOR_DATA__


#include "driver_aht20_basic.h"
#include "driver_bmp280_basic.h"
#include <stdint.h>
#include <math.h>
#include <stdio.h>

extern float SData_Fusion_Temp ;  // 融合温度 摄氏度
extern uint8_t SData_AHT20_Humi ; // 相对湿度 %
extern float SData_BMP280_Press_hpa; // 大气压 百帕
extern float SData_BMP280_Press_mmHg;  // 大气压 毫米汞柱

void  SensorData_init(void);
void  SensorData_task(uint16_t t);


#endif
