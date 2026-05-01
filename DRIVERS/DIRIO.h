#ifndef _DIRIO_H
#define _DIRIO_H
#include "AnoPTv8.h"


#define WHEEL_AL_AIN1 PCout(0)
#define WHEEL_AL_AIN2 PCout(1)	  

#define WHEEL_BR_BIN1 PCout(2)
#define WHEEL_BR_BIN2 PCout(3)


void Direction_IO_Init(void);

#endif
