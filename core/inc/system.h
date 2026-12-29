#ifndef CORE__INC__SYSTEM_H
#define CORE__INC__SYSTEM_H

#include <libopencm3/stm32/gpio.h>

#define CPU_FREQ     84000000
#define SYSTICK_FREQ 1000

#define LED_PORT GPIOB
#define LED_PIN  GPIO9

#define BUZZER_PORT GPIOA
#define BUZZER_PIN  GPIO15

#ifdef __cplusplus
extern "C" {
#endif

void system_setup(void);

uint64_t get_ticks(void);

void delay_ms(uint32_t ms);
void delay_us(uint32_t us);

#ifdef __cplusplus
}
#endif


#endif // CORE__INC__SYSTEM_H