#ifndef _TB6612_H
#define _TB6612_H
#include "AnoPTv8.h"
//#include "control.h"


#define PWM_DEAD_DUTY  0
#define PWM_CTRL_RADIO 1


void SetPwm(s16 pwm[4],s16 min,s16 max);
void TB6612_Init(u32 psc, u32 arr);

#endif
