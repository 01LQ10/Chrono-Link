#include "AutoBright.h"
#include <stdio.h>

AutoBright_state_t AutoBright_state = AUTOBRIGHT_STATE_AUTO;
char AutoBright_state_char[AUTOBRIGHT_STATE_MAX] =
    {'N', 'A', 'H'};

float Bright_value = 0;        // 0-1.0 亮度值
float auto_bright_param = 0.1; // 0-1.0 自动调光参数

float ambient_light; // 环境光 0-1.0
// float ambient_limit_close = 0.8; // 背光关闭阈值
// float ambient_limit_open = 0.6;  // 背光开启阈值

float H_value_N = 0.6;  // 缓冲区低值
float H_value_P = 0.75; // 缓冲区高值
uint8_t H_buff = 1;     // 缓冲

void AutoBright_init(void)
{
    BackLight_init();
    BackLight_set_bright(0);
}

void AutoBright_task(uint16_t t)
{
    if (t % 50 == 0)
    {

        switch (AutoBright_state)
        {
        case AUTOBRIGHT_STATE_CLOSE:
            BackLight_set_bright(0);
            Bright_value = 0;
            break;
        case AUTOBRIGHT_STATE_ABSOLUTE:
            BackLight_set_bright(Bright_value);

            break;
        case AUTOBRIGHT_STATE_AUTO:
            TEMT6000_read_fliter(&ambient_light); // 读取环境光 0 - 1

            if (ambient_light > H_value_P)
            {
                Bright_value = 0;
                H_buff = 0;
            }
            else if (ambient_light < H_value_N)
            {
                // 光照值 映射到 亮度值
                Bright_value = ambient_light * ((1 - 0.1) / 0.6) + auto_bright_param;
                if (Bright_value > 1)
                    Bright_value = 1;
                H_buff = 1;
            }
            else
            {
                Bright_value = H_buff;
            }
            BackLight_set_bright(Bright_value);
            // printf("L: %.4f,%.4f\n", ambient_light, Bright_value);
            break;

        default:
            break;
        }

        // 调光模式 环境光 参数 亮度
        // printf("AB:%u,%.2f,%.2f,%.2f\n", AutoBright_state, ambient_light, auto_bright_param, Bright_value);
    }
}

void AutoBright_OK_Single(void)
{
    AutoBright_state++;
    if (AutoBright_state >= AUTOBRIGHT_STATE_MAX)
        AutoBright_state = (AutoBright_state_t)0;
    // printf("btn_OK\nAutoBright_state:%d\n", AutoBright_state);
}
void AutoBright_UP_Single(void)
{
    if (AutoBright_state == AUTOBRIGHT_STATE_AUTO)
    {
        if (auto_bright_param < 0.3)
            auto_bright_param += 0.05;
    }
    if (AutoBright_state == AUTOBRIGHT_STATE_ABSOLUTE)
    {
        if (Bright_value < 1.0)
            Bright_value += 0.05;
        if (Bright_value > 1.0)
            Bright_value = 1.0;
        BackLight_set_bright(Bright_value);
    }
    // printf("btn_UP\n");
}

void AutoBright_DN_Single(void)
{
    if (AutoBright_state == AUTOBRIGHT_STATE_AUTO)
    {
        if (auto_bright_param > 0.08)
            auto_bright_param -= 0.05;
    }
    if (AutoBright_state == AUTOBRIGHT_STATE_ABSOLUTE)
    {
        if (Bright_value > 0.0)
            Bright_value -= 0.05;
        if (Bright_value < 0.0)
            Bright_value = 0.0;
        BackLight_set_bright(Bright_value);
    }
    // printf("btn_DN\n");
}
void AutoBright_UP_Long(void)
{
    if (AutoBright_state == AUTOBRIGHT_STATE_AUTO)
    {
        if (auto_bright_param < 0.3)
            auto_bright_param += 0.005;
    }
    if (AutoBright_state == AUTOBRIGHT_STATE_ABSOLUTE)
    {
        if (Bright_value < 1.0)
            Bright_value += 0.01;
        BackLight_set_bright(Bright_value);
    }
}

void AutoBright_DN_Long(void)
{
    if (AutoBright_state == AUTOBRIGHT_STATE_AUTO)
    {
        if (auto_bright_param > 0.06)
            auto_bright_param -= 0.005;
    }
    if (AutoBright_state == AUTOBRIGHT_STATE_ABSOLUTE)
    {
        if (Bright_value - 0.1 >= 0.0)
            Bright_value -= 0.01;
        BackLight_set_bright(Bright_value);
    }
}
