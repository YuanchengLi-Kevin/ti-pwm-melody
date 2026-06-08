#ifndef PWM_UTIL_H_
#define PWM_UTIL_H_

#include "stdint.h"

void pwm_init();
void pwm_mute();
void pwm_loadNote(uint32_t frequency);

#endif