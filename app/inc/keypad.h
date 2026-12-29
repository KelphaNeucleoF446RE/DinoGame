#ifndef INC__KEYPAD_H
#define INC__KEYPAD_H

#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/f4/nvic.h>

#define KEY_JUMP_PORT GPIOE
#define KEY_JUMP_PIN  GPIO3
#define EXTI_JUMP     EXTI3
#define NVIC_JUMP_IRQ     NVIC_EXTI3_IRQ

// As I am using matix keypad for inttrupt i require the other end to be grounded
#define KEY_JUMPGND_PORT GPIOE
#define KEY_JUMPGND_PIN  GPIO5

void keypad_init(void);
bool keypad_take_jump(void);

#endif // INC__KEYPAD_H