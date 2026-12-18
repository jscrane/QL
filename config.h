#pragma once

#define BG_COLOUR       BLACK
#define FG_COLOUR       WHITE

#if defined(USE_ESPI)
#define ORIENT          reverse_landscape
#else
#define ORIENT          portrait
#endif

#define PROGRAMS	"/QL"

// LilyGO TTGO VGA32: no PSRAM, so a standard 128kB QL with a single screen buffer.
// Build with -DVGA_BIT_DEPTH=3 -DVGA_3BIT_PACKED -DSD_MAX_FILES=3 as well (see Makefile).
#if defined(ARDUINO_TTGO_T7_V14_Mini32)
#define TOTAL_RAM_KB	128
#define QL_SINGLE_SCREEN
#endif

#if !defined(TOTAL_RAM_KB)
#define TOTAL_RAM_KB	640
#endif

// ESP32: start the display on core 0, so its line interrupt doesn't compete with
// the 68000, which runs in loop() on core 1
#if defined(ARDUINO_ARCH_ESP32) && !defined(VGA_ISR_CORE)
#define VGA_ISR_CORE	0
#endif

//#define QLROM		JS
//#define QLROM		MF_en
#define QLROM		min198_qem

// screen has its own 32kB
#define USER_RAM	(TOTAL_RAM_KB - 32) * 1024
#define QLROM_HEADER	STR(roms/QLROM.h)
