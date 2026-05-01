#include "systime.h"

volatile uint32_t sysTickUptime = 0;

/* 系统滴答定时器初始化，中断函数周期1ms */
void SysTick_Configuration(void)
{
	// 读取当前STM32F103的多时钟的具体数值
	RCC_ClocksTypeDef  rcc_clocks;
	uint32_t         cnts;
	RCC_GetClocksFreq(&rcc_clocks);

	cnts = (uint32_t)rcc_clocks.HCLK_Frequency / TICK_PER_SECOND;
	cnts = cnts / 8;
	
	SysTick_Config(cnts);
	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
}

/* 读取当前的系统运行时间刻度,单位是us,用来后续的延时和系统轮询 */
uint32_t GetSysTime_us(void) 
{
	register uint32_t ms;
	u32 value;
	ms = sysTickUptime;
	value = ms * TICK_US + (SysTick->LOAD - SysTick->VAL) * TICK_US / SysTick->LOAD;
	return value;
}

//延时nus
void Delay_us(uint32_t us)
{
    uint32_t now = GetSysTime_us();
    while (GetSysTime_us() - now < us);
}

//延时nms
void Delay_ms(uint32_t ms)
{
    while (ms--)
        Delay_us(1000);
}

int time_1h,time_1m,time_1s,time_1ms;

// 1ms operations interrupt period
void sys_time()
{ 
	//当初始化未完成时，不计数
	if( !Init_Finish )                    
	{
		return;     
	}
	
	Loop_check();
	
	//初始化完成，开始执行循环计时任务
	
	if(time_1ms < 999)
	{
		time_1ms++;
	}
	else
	{
		time_1ms =0;
		if(time_1s<59)
		{
			time_1s++;
		}
		else
		{
			time_1s = 0;
			if(time_1m<59)
			{
				time_1m++;
			}
			else
			{
				time_1m = 0;
				if(time_1h<59)
				{
					time_1h++;
				}
				else
				{
					time_1h = 0;
				}
			}
		}
	}
}


volatile float Cycle_T[GET_TIME_NUM][3];

u32 Get_Cycle_T(u8 item)	
{
	Cycle_T[item][OLD] = Cycle_T[item][NOW];														 //上一次的时间
	Cycle_T[item][NOW] = GetSysTime_us(); 															 //本次的时间
	Cycle_T[item][GAP] = Cycle_T[item][NOW] - Cycle_T[item][OLD];        //间隔的时间（周期）
	return Cycle_T[item][GAP];
}

void Cycle_Time_Init()
{
	u8 i;
	for(i=0;i<GET_TIME_NUM;i++)
	{
		Get_Cycle_T(i);
	}
}

/******************* (C) COPYRIGHT 2014 ANO TECH *****END OF FILE************/
