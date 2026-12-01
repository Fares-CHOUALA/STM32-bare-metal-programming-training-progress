#include "Systick.h"

#define SYSTICK_LOAD_VAL    16000		//Iterations for every 1ms (16000000/1000)
#define CTRL_ENABLE         (1U<<0)		//Counter enable in the control register from the M4-cortex user manual
#define CTRL_CLKSRC         (1U<<2)		//Clock source in the control register to configure it as the processor clock
#define CTRL_COUNTFLAG      (1U<<16)	// Returns 1 if timer counted to 0 since last time this was read.

void systickDelayMs(int delay)
{
    /* Reload with number of clocks per millisecond */
    SysTick->LOAD = SYSTICK_LOAD_VAL;

    /* Clear systick current value register */
    SysTick->VAL = 0;

    /* Enable systick and select internal clk src */
    SysTick->CTRL = CTRL_ENABLE | CTRL_CLKSRC;

    for(int i = 0; i < delay; i++)
    {
        /* Wait until the COUNTFLAG is set */
        while((SysTick->CTRL & CTRL_COUNTFLAG) == 0)
        {
        }
    }

    SysTick->CTRL = 0;
}



