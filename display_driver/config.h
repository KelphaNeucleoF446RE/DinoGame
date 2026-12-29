#ifndef DISPLAY__CONFIG_H
#define DISPLAY__CONFIG_H

#include <libopencm3/stm32/gpio.h>

// #define LCD_USE_FREERTOS  1

#define LCD_RS_PORT	GPIOB
#define LCD_RS_PIN	GPIO8

#define LCD_EN_PORT	GPIOB
#define LCD_EN_PIN  GPIO5

#define LCD_D0_PORT	GPIOB
#define LCD_D0_PIN  GPIO3

#define LCD_D1_PORT	GPIOD
#define LCD_D1_PIN  GPIO7

#define LCD_D2_PORT	GPIOD
#define LCD_D2_PIN  GPIO6

#define LCD_D3_PORT	GPIOD
#define LCD_D3_PIN  GPIO5

#define LCD_D4_PORT	GPIOD
#define LCD_D4_PIN  GPIO4

#define LCD_D5_PORT	GPIOD
#define LCD_D5_PIN  GPIO3

#define LCD_D6_PORT	GPIOD
#define LCD_D6_PIN	GPIO2

#define LCD_D7_PORT	GPIOD
#define LCD_D7_PIN	GPIO1

#define LCD_CS1_PORT GPIOD
#define LCD_CS1_PIN	 GPIO0

#define LCD_CS2_PORT GPIOC
#define LCD_CS2_PIN	 GPIO11

#define LCD_RST_PORT GPIOC
#define LCD_RST_PIN	 GPIO10

#endif // DISPLAY__CONFIG_H