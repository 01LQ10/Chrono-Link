#ifndef __AUTO_BRIGHT__
#define __AUTO_BRIGHT__

#include "BackLight.h"
#include "TEMT6000.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>

typedef enum
{
    AUTOBRIGHT_STATE_CLOSE,
    AUTOBRIGHT_STATE_AUTO,
    AUTOBRIGHT_STATE_ABSOLUTE,
    AUTOBRIGHT_STATE_MAX
} AutoBright_state_t;

extern char AutoBright_state_char[AUTOBRIGHT_STATE_MAX];

extern AutoBright_state_t AutoBright_state;

extern float Bright_value;      // 0-1
extern float auto_bright_param; // 0-1

extern float ambient_light; // 环境光 0-1

void AutoBright_init(void);
void AutoBright_task(uint16_t t);

void AutoBright_OK_Single(void);
void AutoBright_UP_Single(void);
void AutoBright_DN_Single(void);
void AutoBright_UP_Long(void);
void AutoBright_DN_Long(void);

#endif
