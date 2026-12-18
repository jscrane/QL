#pragma once

#define BG_COLOUR       BLACK
#define FG_COLOUR       WHITE

#if defined(USE_ESPI)
#define ORIENT          reverse_landscape
#else
#define ORIENT          portrait
#endif

#define PROGRAMS	"/QL"

// ESP32: start the display on core 0, so its line interrupt doesn't compete with
// the 68000, which runs in loop() on core 1
#if defined(ARDUINO_ARCH_ESP32) && !defined(VGA_ISR_CORE)
#define VGA_ISR_CORE	0
#endif

#if !defined(TOTAL_RAM_KB)
#if defined(BOARD_HAS_PSRAM)
#define TOTAL_RAM_KB	640
#else
#define TOTAL_RAM_KB	128
#endif
#endif

#if !defined(QLROM)
//#define QLROM		JS
//#define QLROM		MF_en
#define QLROM		min198_qem
#endif

#define QLROM_HEADER	STR(roms/QLROM.h)

// the screen device covers $20000–$2FFFF: both 32 kB screens
#define USER_RAM	((TOTAL_RAM_KB - 64) * 1024)
