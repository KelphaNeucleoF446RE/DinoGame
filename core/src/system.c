#include <libopencm3/stm32/rcc.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/vector.h>
#include <libopencm3/cm3/scs.h>
#include <libopencm3/cm3/dwt.h>

#include "system.h"

static void rcc_setup(void)
{
    rcc_clock_setup_pll(&rcc_hsi_configs[RCC_CLOCK_3V3_84MHZ]);
}

static void gpio_setup(void)
{
    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_GPIOB);
    rcc_periph_clock_enable(RCC_GPIOD);
    rcc_periph_clock_enable(RCC_GPIOC);
    rcc_periph_clock_enable(RCC_GPIOE);

    gpio_mode_setup(LED_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_PIN);
    gpio_mode_setup(BUZZER_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, BUZZER_PIN);
}

static void systick_setup(void)
{
    systick_set_frequency(SYSTICK_FREQ, CPU_FREQ);
    systick_counter_enable();
    systick_interrupt_enable();
}

static void dwt_delay_init(void)
{
    SCS_DEMCR |= SCS_DEMCR_TRCENA;

    DWT_CYCCNT = 0;
    DWT_CTRL |= DWT_CTRL_CYCCNTENA;
}

void system_setup(void)
{
    rcc_setup();
    gpio_setup();
    systick_setup();
    dwt_delay_init();
}

volatile uint64_t ticks = 0;
void sys_tick_handler(void)
{
    ticks++;
}

uint64_t get_ticks(void)
{
    return ticks;
}


void delay_ms(uint32_t ms)
{
    uint64_t startTime = get_ticks();

    while ((get_ticks() - startTime) < ms);
}

void delay_us(uint32_t us)
{
    uint32_t startTick = DWT_CYCCNT;

    uint32_t targetTicks = us * (rcc_ahb_frequency / 1000000);

    while ((DWT_CYCCNT - startTick) < targetTicks);
}