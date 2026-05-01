#ifndef _TIME_H_
#define _TIME_H_
#include "AnoPTv8.h"


#define SYS_TIMx					TIM2
#define SYS_RCC_TIMx			RCC_APB1Periph_TIM2

#define TICK_PER_SECOND 1000 
#define TICK_US	(1000000/TICK_PER_SECOND)


enum
{
	NOW = 0,
	OLD,
	GAP,
};

void TIM_INIT(void);
void sys_time(void);

u16 Get_Time(u8,u16,u16);

u32 Get_Cycle_T(u8 );

void Cycle_Time_Init(void);

void Delay_us(uint32_t);
void Delay_ms(uint32_t);
void SysTick_Configuration(void);
uint32_t GetSysTime_us(void);

extern volatile uint32_t sysTickUptime;
extern int time_1h,time_1m,time_1s,time_1ms;

#endif
