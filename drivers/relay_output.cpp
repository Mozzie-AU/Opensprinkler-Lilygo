#include "relay_output.h"

#if defined(OS_RELAY_BOARD) || defined(OS_RELAY_OUTPUT_TEST)

#if defined(ESP32)
#include <driver/gpio.h>
#endif

using namespace osboard;

// Arduino-ESP32 core 3 ignores digitalWrite() until pinMode() has run, so preload
// the output latch through the IDF call to avoid a pulse when the pin is enabled.
static void enable_output(uint8_t pin, uint8_t level) {
#if defined(ESP32)
	gpio_set_level(static_cast<gpio_num_t>(pin), level);
#else
	::digitalWrite(pin, level);
#endif
	::pinMode(pin, OUTPUT);
	::digitalWrite(pin, level);
}

RelayOutput::RelayOutput(const RelayBoard& board) : board(board) {
	type = IOEXP_TYPE_9555;
	if (board.output_kind == RELAY_OUTPUT_GPIO) {
		// Set the level before enabling the output so no relay sees a pulse.
		const uint8_t off = board.active_high ? LOW : HIGH;
		for (uint8_t i = 0; i < board.zone_count; i++) enable_output(board.zone_pins[i], off);
	} else {
		// Hold the outputs disabled until the register contains all-off.
		if (board.sr_enable != UNUSED_PIN) enable_output(board.sr_enable, HIGH);
		::pinMode(board.sr_data, OUTPUT);
		::pinMode(board.sr_clock, OUTPUT);
		::pinMode(board.sr_latch, OUTPUT);
		apply();
		if (board.sr_enable != UNUSED_PIN) ::digitalWrite(board.sr_enable, LOW);
	}
}

uint16_t RelayOutput::i2c_read(uint8_t reg) {
	return reg == NXP_OUTPUT_REG ? state : 0;
}

void RelayOutput::i2c_write(uint8_t reg, uint16_t v) {
	if (reg != NXP_OUTPUT_REG) return;
	state = (uint8_t)(v & ((1U << board.zone_count) - 1));
	apply();
}

void RelayOutput::apply() {
	if (board.output_kind == RELAY_OUTPUT_GPIO) {
		for (uint8_t i = 0; i < board.zone_count; i++) {
			const bool on = (state >> i) & 1;
			::digitalWrite(board.zone_pins[i], on == board.active_high ? HIGH : LOW);
		}
		return;
	}
	const uint8_t used = (uint8_t)((1U << board.zone_count) - 1);
	const uint8_t out = board.active_high ? state : (uint8_t)(~state & used);
	::digitalWrite(board.sr_latch, LOW);
	for (int8_t bit = 7; bit >= 0; bit--) {
		::digitalWrite(board.sr_clock, LOW);
		::digitalWrite(board.sr_data, (out >> bit) & 1 ? HIGH : LOW);
		::digitalWrite(board.sr_clock, HIGH);
	}
	::digitalWrite(board.sr_latch, HIGH);
}

#endif
