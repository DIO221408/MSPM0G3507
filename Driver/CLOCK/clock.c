#include "ti_msp_dl_config.h"
#include "clock.h"

volatile unsigned long tick_ms;
volatile uint32_t start_time;

int mspm0_delay_ms(unsigned long num_ms)
{
    volatile uint32_t start_time = tick_ms;
    while (tick_ms - start_time < num_ms);
    return 0;
}

int mspm0_delay_us(unsigned long num_us)
{
    volatile uint32_t i;
    for(i = 0; i < (num_us * (CPUCLK_FREQ / 4000000)); i++);
    return 0;
}

int mspm0_get_clock_ms(unsigned long *count)
{
    if (!count)
        return 1;
    count[0] = tick_ms;
    return 0;
}

void SysTick_Init(void)
{
    DL_SYSTICK_config(CPUCLK_FREQ/1000);
    NVIC_SetPriority(SysTick_IRQn, 0);
    DL_SYSTICK_enableInterrupt();
    DL_SYSTICK_enable();
}

void SysTick_Handler(void)
{
    tick_ms++;
}
