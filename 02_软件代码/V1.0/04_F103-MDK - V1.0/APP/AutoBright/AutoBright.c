#include "AutoBright.h"


AutoBright_state_t AutoBright_state = AUTOBRIGHT_STATE_AUTO;

float Bright_value = 0;        // 0-100
float auto_bright_param = 0.1; // 0-1

float ambient_light;             // 环境光 0-1
float ambient_limit_close = 0.8; // 背光关闭阈值
float ambient_limit_open = 0.6;  // 背光开启阈值

void AutoBright_init(void)
{
    BackLight_init();
    BackLight_set_bright(0);
}
void AutoBright_task(void *p)
{
    while (1)
    {
        // vTaskSuspendAll(); // 挂起任务
        switch (AutoBright_state)
        {
        case AUTOBRIGHT_STATE_CLOSE:
            BackLight_set_bright(0);
            break;
        case AUTOBRIGHT_STATE_ABSOLUTE:
            BackLight_set_bright(Bright_value);

            break;
        case AUTOBRIGHT_STATE_AUTO:
            TEMT6000_read_fliter(&ambient_light); // 读取环境光 0 - 1
            if (ambient_light > ambient_limit_close)
            {
                BackLight_set_bright(0);
            }
            else if (ambient_light < ambient_limit_open)
            {
                Bright_value = (auto_bright_param + ambient_light) * 100.0f;
                BackLight_set_bright(Bright_value);
            }
            break;

        default:
            break;
        }
        // //                             调光模式             环境光             参数            亮度
        // printf("AB:%u,%.2f,%.2f,%.2f\n", AutoBright_state, ambient_light, auto_bright_param, Bright_value);
        // xTaskResumeAll(); // 恢复任务调度
        // vTaskDelay(90);
    }
}
