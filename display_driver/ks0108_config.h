#ifndef KS0108_CONFIG_H
#define KS0108_CONFIG_H

// User-overridable settings for the KS0108 chip layer. Every macro has a
// safe default; projects override by -D on the compiler command line or by
// -include'ing an application config header before this file.

#ifndef KS0108_WIDTH
#define KS0108_WIDTH 128
#endif

#ifndef KS0108_HEIGHT
#define KS0108_HEIGHT 64
#endif


// Control pins. RS (DI) is instruction/data, RW is read/write, EN is the
// enable strobe, RST resets the chip, CS1/CS2 select left/right half.
#ifndef KS0108_PIN_RS
#define KS0108_PIN_RS B, 0
#endif
#ifndef KS0108_PIN_RW
#define KS0108_PIN_RW B, 1
#endif
#ifndef KS0108_PIN_EN
#define KS0108_PIN_EN B, 2
#endif
#ifndef KS0108_PIN_CS1
#define KS0108_PIN_CS1 C, 0
#endif
#ifndef KS0108_PIN_CS2
#define KS0108_PIN_CS2 C, 1
#endif
#ifndef KS0108_PIN_RST
#define KS0108_PIN_RST C, 2
#endif

// Data pins. Default places D0..D7 on PD0..PD7 so the fast-path
// KS0108_DATA_PORT optimization can be enabled with one define.
#ifndef KS0108_PIN_D0
#define KS0108_PIN_D0 D, 0
#endif
#ifndef KS0108_PIN_D1
#define KS0108_PIN_D1 D, 1
#endif
#ifndef KS0108_PIN_D2
#define KS0108_PIN_D2 D, 2
#endif
#ifndef KS0108_PIN_D3
#define KS0108_PIN_D3 D, 3
#endif
#ifndef KS0108_PIN_D4
#define KS0108_PIN_D4 D, 4
#endif
#ifndef KS0108_PIN_D5
#define KS0108_PIN_D5 D, 5
#endif
#ifndef KS0108_PIN_D6
#define KS0108_PIN_D6 D, 6
#endif
#ifndef KS0108_PIN_D7
#define KS0108_PIN_D7 D, 7
#endif

// Fast-path: define KS0108_DATA_PORT to the port letter (B, C, D) when
// all 8 data pins live on a single port, in bit order 0..7. The write path
// then uses a single PORTx = value instead of eight DigitalWrites.
// #define KS0108_DATA_PORT D

// Enable-pulse width in microseconds. Lowered from 1 to the KS0108B spec
// minimum; override if the particular module needs more.
#ifndef KS0108_PULSE_US
#define KS0108_PULSE_US 1
#endif

#endif
