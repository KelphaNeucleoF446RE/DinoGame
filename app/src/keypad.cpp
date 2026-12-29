#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/exti.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wregister"
#include <libopencm3/cm3/cortex.h>
#pragma GCC diagnostic pop

#include "system.h"
#include "keypad.h"

void keypad_init(void)
{
    rcc_periph_clock_enable(RCC_SYSCFG);
    // As I have Matrix keypad I have configure PE5 as ouptut low and PE3 as intruppt.
    // When PE3 pressed the PE5 provide ground and falling edge trigger.
    gpio_mode_setup(KEY_JUMP_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, KEY_JUMP_PIN);
    
    
    exti_select_source(EXTI_JUMP, GPIOE);
    exti_set_trigger(EXTI_JUMP, EXTI_TRIGGER_FALLING);
    exti_reset_request(EXTI_JUMP);
    nvic_enable_irq(NVIC_JUMP_IRQ);
    exti_enable_request(EXTI_JUMP);
    cm_enable_interrupts();

    gpio_mode_setup(KEY_JUMPGND_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, KEY_JUMPGND_PIN);
    gpio_clear(KEY_JUMPGND_PORT, KEY_JUMPGND_PIN);
}

bool isJumped = false;

extern "C" void exti3_isr(void)
{
    bool static hasLastButtonPress = false;
    static uint32_t lastButtonPressMs = 0;

    if (!exti_get_flag_status(EXTI3)) {
        return;
    }
    exti_reset_request(EXTI3);

    uint32_t now = static_cast<uint32_t>(get_ticks());
    if (hasLastButtonPress && (now - lastButtonPressMs) < 100U) {
        return;
    }
    hasLastButtonPress = true;
    lastButtonPressMs = now;

    isJumped = true;
}

bool keypad_take_jump(void)
{
    uint32_t interruptMask = cm_mask_interrupts(1U);
    bool jump = isJumped;
    isJumped = false;
    cm_mask_interrupts(interruptMask);

    return jump;
}