#ifndef KS0108_INTERNAL_H
#define KS0108_INTERNAL_H

// Internal API for ks0108. Not for application code — subject to change
// without notice. Included only by src/ks0108.c and tests/test_ks0108.c.

#include <stdint.h>

// Begin capturing every bus op (command/data byte + chip select state) into
// the caller-provided buffer. Each op is encoded as two bytes:
//   byte 0: flags  (bit 7 = data/command, bits 1..0 = chip select 0..3)
//   byte 1: value  (the byte written on the bus)
// Pass log=NULL to stop capture. cap is the max number of op entries (so
// buffer size is cap*2). The library writes at most cap entries and
// silently drops the rest.
void ks0108_test_capture_begin(uint8_t *log, uint16_t cap);

// Number of ops captured so far.
uint16_t ks0108_test_capture_count(void);

#endif
