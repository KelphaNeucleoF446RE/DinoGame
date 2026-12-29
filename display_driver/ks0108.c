#include <libopencm3/stm32/gpio.h>
#include "system.h"
#include "display_driver/config.h"
#include "ks0108.h"
#include "ks0108_internal.h"
#include "glcd.h"

#include <stdint.h>
#include <stdbool.h>

#define TEMP_RW_FIX

// KS0108 chip layer. The two 64x64 halves share the data bus and are
// addressed via CS1/CS2. All drawing is done into the shared framebuffer by
// the glcd core; glcd_render() blits the buffer to the panel.

#define KS0108_CMD_DISPLAY_ON       0x3Fu
#define KS0108_CMD_DISPLAY_OFF      0x3Eu
#define KS0108_CMD_SET_ADDRESS      0x40u
#define KS0108_CMD_SET_PAGE         0xB8u
#define KS0108_CMD_DISPLAY_START    0xC0u

#define KS0108_PAGES    (KS0108_HEIGHT / 8u)
#define KS0108_CHIPS    2u
#define KS0108_HALF     (KS0108_WIDTH / KS0108_CHIPS)
#define KS0108_BUSY_BIT 7

#if (KS0108_WIDTH * KS0108_HEIGHT) == 0
#error "KS0108_WIDTH and KS0108_HEIGHT must both be non-zero."
#endif

enum ks0108_chip { KS0108_CHIP_1 = 0, KS0108_CHIP_2 = 1, KS0108_CHIP_BOTH = 2 };

static uint8_t g_fb[KS0108_WIDTH * KS0108_PAGES];

// Test-only bus capture.
static uint8_t  *g_cap_buf;
static uint16_t  g_cap_cap;
static uint16_t  g_cap_count;

static inline void cap_record(uint8_t is_data, enum ks0108_chip chip, uint8_t value)
{
    if (!g_cap_buf) return;
    if (g_cap_count >= g_cap_cap) return;
    uint8_t flags = (uint8_t)(((is_data ? 1u : 0u) << 7) | ((uint8_t)chip & 0x03u));
    g_cap_buf[g_cap_count * 2u]      = flags;
    g_cap_buf[g_cap_count * 2u + 1u] = value;
    g_cap_count++;
}

static inline void pulse_en(void)
{
    gpio_set(LCD_EN_PORT,LCD_EN_PIN);
    delay_us(KS0108_PULSE_US);
    gpio_clear(LCD_EN_PORT,LCD_EN_PIN);
    delay_us(KS0108_PULSE_US);
}

static inline void write_bus(uint8_t value)
{
#ifdef KS0108_DATA_PORT
    // Fast path: all 8 data pins live on one port in bit order.
    IO_PORT_(KS0108_DATA_PORT) = value;
#else
    ((value >> 0) & 1U) ? gpio_set(LCD_D0_PORT, LCD_D0_PIN) : gpio_clear(LCD_D0_PORT, LCD_D0_PIN);
    ((value >> 1) & 1U) ? gpio_set(LCD_D1_PORT, LCD_D1_PIN) : gpio_clear(LCD_D1_PORT, LCD_D1_PIN);
    ((value >> 2) & 1U) ? gpio_set(LCD_D2_PORT, LCD_D2_PIN) : gpio_clear(LCD_D2_PORT, LCD_D2_PIN);
    ((value >> 3) & 1U) ? gpio_set(LCD_D3_PORT, LCD_D3_PIN) : gpio_clear(LCD_D3_PORT, LCD_D3_PIN);
    ((value >> 4) & 1U) ? gpio_set(LCD_D4_PORT, LCD_D4_PIN) : gpio_clear(LCD_D4_PORT, LCD_D4_PIN);
    ((value >> 5) & 1U) ? gpio_set(LCD_D5_PORT, LCD_D5_PIN) : gpio_clear(LCD_D5_PORT, LCD_D5_PIN);
    ((value >> 6) & 1U) ? gpio_set(LCD_D6_PORT, LCD_D6_PIN) : gpio_clear(LCD_D6_PORT, LCD_D6_PIN);
    ((value >> 7) & 1U) ? gpio_set(LCD_D7_PORT, LCD_D7_PIN) : gpio_clear(LCD_D7_PORT, LCD_D7_PIN);
#endif
}

static inline void select_chip(enum ks0108_chip chip)
{
    switch (chip) {
    case KS0108_CHIP_1:
        gpio_set(LCD_CS1_PORT, LCD_CS1_PIN);
        gpio_clear(LCD_CS2_PORT, LCD_CS2_PIN);
        break;
    case KS0108_CHIP_2:
        gpio_clear(LCD_CS1_PORT, LCD_CS1_PIN);
        gpio_set(LCD_CS2_PORT, LCD_CS2_PIN);
        break;
    case KS0108_CHIP_BOTH:
        gpio_set(LCD_CS1_PORT, LCD_CS1_PIN);
        gpio_set(LCD_CS2_PORT, LCD_CS2_PIN);
        break;
    }
}

static void wait_busy(enum ks0108_chip chip)
{
#ifndef TEMP_RW_FIX
    select_chip(chip);
    IO_MODE(KS0108_PIN_D7, IO_INPUT);
    IO_WRITE(KS0108_PIN_RS, IO_LOW);
    IO_WRITE(KS0108_PIN_RW, IO_HIGH);
    IO_WRITE(KS0108_PIN_EN, IO_LOW);
    _delay_us(KS0108_PULSE_US);

    uint8_t busy;
    do {
        IO_WRITE(KS0108_PIN_EN, IO_HIGH);
        _delay_us(KS0108_PULSE_US);
        busy = IO_READ(KS0108_PIN_D7);
        IO_WRITE(KS0108_PIN_EN, IO_LOW);
        _delay_us(KS0108_PULSE_US);
    } while (busy);

    IO_WRITE(KS0108_PIN_RW, IO_LOW);
    IO_MODE(KS0108_PIN_D7, IO_OUTPUT);
#else
    delay_us(50);
#endif
}

static void send_command(uint8_t cmd, enum ks0108_chip chip)
{
    if (chip == KS0108_CHIP_BOTH) {
        wait_busy(KS0108_CHIP_1);
        wait_busy(KS0108_CHIP_2);
    } else {
        wait_busy(chip);
    }
    select_chip(chip);
    gpio_clear(LCD_RS_PORT, LCD_RS_PIN);
    #ifndef TEMP_RW_FIX
    gpio_clear(LCD_RW_PORT, LCD_RW_PIN);
    #endif
    write_bus(cmd);
    pulse_en();
    cap_record(0, chip, cmd);
}

static void send_data(uint8_t value, enum ks0108_chip chip)
{
    wait_busy(chip);
    select_chip(chip);
    gpio_set(LCD_RS_PORT, LCD_RS_PIN);
    #ifndef TEMP_RW_FIX
    gpio_clear(LCD_RW_PORT, LCD_RW_PIN);
    #endif
    write_bus(value);
    pulse_en();
    cap_record(1, chip, value);
}

void ks0108_init(void)
{
    gpio_mode_setup(LCD_RS_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_RS_PIN);
    #ifndef TEMP_RW_FIX
    gpio_mode_setup(LCD_RW_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_RW_PIN);
    #endif
    gpio_mode_setup(LCD_EN_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_EN_PIN);
    gpio_mode_setup(LCD_CS1_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_CS1_PIN);
    gpio_mode_setup(LCD_CS2_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_CS2_PIN);
    gpio_mode_setup(LCD_RST_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_RST_PIN);
    gpio_mode_setup(LCD_D0_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_D0_PIN);
    gpio_mode_setup(LCD_D1_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_D1_PIN);
    gpio_mode_setup(LCD_D2_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_D2_PIN);
    gpio_mode_setup(LCD_D3_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_D3_PIN);
    gpio_mode_setup(LCD_D4_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_D4_PIN);
    gpio_mode_setup(LCD_D5_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_D5_PIN);
    gpio_mode_setup(LCD_D6_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_D6_PIN);
    gpio_mode_setup(LCD_D7_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_D7_PIN);

    gpio_clear(LCD_RS_PORT, LCD_RS_PIN);
    #ifndef TEMP_RW_FIX
    gpio_clear(LCD_RW_PORT, LCD_RW_PIN);
    #endif
    gpio_clear(LCD_EN_PORT, LCD_EN_PIN);

    gpio_clear(LCD_RST_PORT, LCD_RST_PIN);
    delay_ms(5);
    gpio_set(LCD_RST_PORT, LCD_RST_PIN);
    delay_ms(5);



    send_command(KS0108_CMD_DISPLAY_ON,    KS0108_CHIP_BOTH);
    send_command(KS0108_CMD_DISPLAY_START, KS0108_CHIP_BOTH);

    glcd_attach_buffer(g_fb, KS0108_WIDTH, KS0108_HEIGHT);
}

void glcd_render(void)
{
    // Save the glcd cursor so we don't trample it mid-render (bug #2).
    uint8_t saved_x = glcd_get_x();
    uint8_t saved_y = glcd_get_y();
    bool invert = glcd_is_inverted();

    // Stream page by page; the controller auto-increments its column
    // address so we set it once per (chip, page) and then push 64 bytes.
    for (uint8_t page = 0; page < KS0108_PAGES; page++) {
        for (uint8_t chip_idx = 0; chip_idx < KS0108_CHIPS; chip_idx++) {
            enum ks0108_chip chip = chip_idx == 0 ? KS0108_CHIP_1 : KS0108_CHIP_2;
            send_command((uint8_t)(KS0108_CMD_SET_PAGE | page), chip);
            send_command((uint8_t)KS0108_CMD_SET_ADDRESS, chip);
            uint16_t base = (uint16_t)page * KS0108_WIDTH + chip_idx * KS0108_HALF;
            for (uint8_t col = 0; col < KS0108_HALF; col++) {
                uint8_t byte = g_fb[base + col];
                send_data(invert ? (uint8_t)~byte : byte, chip);
            }
        }
    }

    glcd_goto(saved_x, saved_y);
}

void ks0108_test_capture_begin(uint8_t *log, uint16_t cap)
{
    g_cap_buf = log;
    g_cap_cap = cap;
    g_cap_count = 0;
}

uint16_t ks0108_test_capture_count(void)
{
    return g_cap_count;
}


