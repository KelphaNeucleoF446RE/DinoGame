#ifndef KS0108_H
#define KS0108_H

#ifdef __cplusplus
extern "C" {
#endif

#include "glcd.h"
#include "ks0108_config.h"

// Initialize the KS0108 panel: configure pins, release reset, power the
// display on, and attach the shared framebuffer to the glcd core. Call once
// at startup before any glcd_* drawing calls.
void ks0108_init(void);

// Push the shared framebuffer to the panel. Respects glcd_set_inverted().
void glcd_render(void);
#ifdef __cplusplus
}
#endif

#endif
