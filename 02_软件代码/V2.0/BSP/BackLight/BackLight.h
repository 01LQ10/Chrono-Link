#ifndef __BACKLIGHT_H__
#define __BACKLIGHT_H__

#include "main.h"

#define BackLight_gamma 2.2f
#define BackLight_PWM_MAX 7000

void BackLight_init(void);
void BackLight_set_bright(float brightness);

void BackLight_test(void);



#endif
