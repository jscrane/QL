#pragma once

#include <display.h>

#include "config.h"

// User RAM is mapped from 0x28000, over the second screen, so the top half of a
// 64kB screen buffer is never written. QL_SINGLE_SCREEN keeps only the first
// screen (32kB) for boards without PSRAM; screen 2 mode then shows screen 1.
#if defined(QL_SINGLE_SCREEN)
#define SCREEN_RAM_SIZE	0x8000
#else
#define SCREEN_RAM_SIZE	0x10000
#endif

class Screen: public Memory::Device {
public:
	Screen(): Memory::Device(SCREEN_RAM_SIZE) {}
	void begin();
	void reset();
	void set_mode(uint8_t);
	void status(const char *message) { _dsp.status(message); }

	void operator=(uint8_t) override;
	operator uint8_t() override { return _ram.get(_acc); }

	void checkpoint(Checkpoint &) override;
	void restore(Checkpoint &) override;

private:
	void draw(Memory::address);
	void draw_mode4(Memory::address, uint8_t, uint8_t);
	void draw_mode8(Memory::address, uint8_t, uint8_t);
	void redraw();
	void set_screen();

#if defined(QL_SINGLE_SCREEN)
	inline Memory::address screen_base() const { return 0x0000; }
	inline bool is_visible(Memory::address a) const { return true; }
#else
	inline Memory::address screen_base() const { return _screen2? 0x8000: 0x0000; }
	inline bool is_visible(Memory::address a) const { return _screen2? a >= 0x8000: a < 0x8000; }
#endif

	dram<SCREEN_RAM_SIZE> _ram;
	bool _mode4, _screen2;
	Display _dsp;
};
