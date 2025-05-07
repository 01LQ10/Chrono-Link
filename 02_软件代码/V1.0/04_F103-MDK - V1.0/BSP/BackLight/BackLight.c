#include "BackLight.h"
#include "main.h"
#include <math.h>
#include "tim.h"

void BackLight_init(void)
{
    MX_TIM3_Init();
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
}

/**
 * @brief 将目标亮度值转换为PWM占空比
 * @param brightness 输入亮度值 (0-100)
 * @param gamma 伽马校正值 (通常2.2-2.8之间)
 * @param max_pwm PWM最大值 (如255对应8位PWM)
 * @return 计算后的PWM占空比值
 */
uint16_t brightness_to_pwm(uint8_t brightness, float gamma, uint16_t max_pwm)
{
    // 确保输入在有效范围内
    if (brightness == 0)
        return 0;
    if (brightness == 100)
        return max_pwm;

    // 归一化亮度值到0-1范围
    float normalized = (float)brightness / 100.0f;

    // 应用伽马校正
    float corrected = powf(normalized, gamma);

    // 转换回PWM范围并四舍五入
    uint16_t pwm = (uint16_t)(corrected * max_pwm + 0.5f);

    // 确保结果在有效范围内
    if (pwm > max_pwm)
        pwm = max_pwm;

    return (uint16_t)pwm;
}

void BackLight_set_bright(uint8_t brightness)
{
    uint16_t pwm;
    pwm = brightness_to_pwm(brightness, BackLight_gamma, BackLight_PWM_MAX);
    __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, pwm);
}
