#ifndef __AUTO_BRIGHT__
#define __AUTO_BRIGHT__

#include "BackLight.h"
#include "TEMT6000.h"
#include <stdint.h>
#include <math.h>
#include <stdio.h>

typedef enum
{
    AUTOBRIGHT_STATE_CLOSE,
    AUTOBRIGHT_STATE_AUTO,
    AUTOBRIGHT_STATE_ABSOLUTE,
    AUTOBRIGHT_STATE_MAX
} AutoBright_state_t;

extern AutoBright_state_t AutoBright_state;

extern float Bright_value;      // 0-100
extern float auto_bright_param; // 0-1

extern float ambient_light; // 环境光 0-1

void AutoBright_init(void);
void AutoBright_task(void *p);

#endif
