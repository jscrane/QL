#include <r65emu.h>
#include <m68k.h>
#include <dram.h>
#include <fnkey_kbd.h>
#include <flash_filer.h>
#include <checkpoint_device.h>
#include <debugging.h>

#include "kbd_adapter.h"
#include "snd_adapter.h"
#include "ipc.h"
#include "microdrive.h"
#include "io.h"
#include "screen.h"
#include "qdisc.h"

#include "config.h"
#include QLROM_HEADER
#include "roms/tkii220.h"
#include "roms/cst_qdisc_116.h"

dram<USER_RAM> user_ram;
prom qdos(QLROM, sizeof(QLROM));
prom tkii(tkii220, sizeof(tkii220));
prom qdisc(cst_qdisc_116, sizeof(cst_qdisc_116));

Memory memory;
m68k cpu(memory);
Arduino machine(cpu);

KeyboardAdapter keyboard(machine.console_keyboard());
SoundAdapter sound(machine.sound(), machine.clock());
IPC ipc(keyboard, sound);
Microdrive mdv;
IO io(ipc, mdv);
Screen screen;

flash_device drive1("flp1", "img", readwrite), drive2("flp2", "img", readwrite);
checkpoint_device chk("chkpt");
flash_filer files(PROGRAMS, drive1, drive2, chk);
QDisc floppy(drive1, drive2);

static bool debug_cpu = false;

static void file_status() {

	const char *image = files.filename();
	char buf[80];
	snprintf(buf, sizeof(buf), "%s:%s", files.current().name(), image? image: "No image selected");
	screen.status(buf);
}

static void function_keys(uint16_t key) {

	switch (key) {
	case F6:
		machine.reset();
		break;
	case F7:
		files.next_device();
		break;
	case F8:
		files.advance();
		break;
	case F8 | keys::MOD_CTRL:
		files.rewind();
		break;
	case F9:
	case F9 | keys::MOD_SHIFT:
		if (!chk.save(key & keys::MOD_SHIFT)) {
			screen.status("Checkpoint failed");
			return;
		}
		break;
	case F10:
		if (chk.filename() && !chk.restore()) {
			screen.status("Restore failed");
			return;
		}
		break;
	}
	file_status();
}

static void reset(bool sd) {

	if (!sd)
		screen.status("No SD Card");
	else if (!files.start())
		screen.status("Failed to open " PROGRAMS);

	io.reset();
	screen.reset();
	files.reset();
	floppy.reset();
	debug_cpu = false;
}

void setup() {

	machine.begin();
	user_ram.begin();
#if defined(VGA_ISR_CORE)
	// ESP32Lib allocates its line interrupt on the core that calls init()
	static TaskHandle_t setup_task;
	setup_task = xTaskGetCurrentTaskHandle();
	xTaskCreatePinnedToCore([](void *) {
		screen.begin();
		xTaskNotifyGive(setup_task);
		vTaskDelete(nullptr);
	}, "screen_begin", 4096, nullptr, 5, nullptr, VGA_ISR_CORE);
	ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
#else
	screen.begin();
#endif
	keyboard.register_fnkey_handler(F6 | F7 | F8 | F9 | F10, function_keys);

	io.set_display_ctrl([](uint8_t b) { screen.set_mode(b); });
	io.set_interrupt_cpu([](bool b) { cpu.set_interrupt_level(b? 2: 0); });
	io.begin();

	memory.put(qdos, 0x00000);
	memory.put(tkii, 0x0c000);
	memory.put(io, 0x10000);
	memory.put(screen, 0x20000);
	memory.put(user_ram, 0x30000);
	memory.put(qdisc, 0xc0000);
	memory.put(floppy, 0xc3f00);

	machine.set_cpu_debugging([]() { return debug_cpu; });
	machine.register_pollable(io);
	machine.register_pollable(sound);
	machine.register_reset_handler(reset);
	machine.reset();
}

void loop() {

	machine.run(CLK_8MHZ);
}
