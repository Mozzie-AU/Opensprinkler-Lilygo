// Host test for drivers/relay_output.cpp using a fake GPIO layer and 74HC595.
#include "relay_stubs/Arduino.h"
#include <cassert>
#include <cstdio>
#include <vector>

struct Event { int pin; int level; bool enable_output; };
static std::vector<Event> events;
static int level[64];
static bool output_enabled[64];
static uint8_t shift, latched;
static int SR_DATA = 7, SR_CLOCK = 5, SR_LATCH = 6;

void digitalWrite(uint8_t pin, uint8_t v) {
	assert(pin < 64);
	if (pin == SR_CLOCK && v && !level[pin]) shift = (shift << 1) | level[SR_DATA];
	if (pin == SR_LATCH && v && !level[pin]) latched = shift;
	level[pin] = v;
	events.push_back({pin, v, false});
}
void pinMode(uint8_t pin, uint8_t) {
	assert(pin < 64);
	output_enabled[pin] = true;
	events.push_back({pin, level[pin], true});
}

#include "../drivers/relay_output.cpp"

using namespace osboard;
constexpr uint8_t N = UNUSED_PIN;

static RelayBoard gpio_board(bool active_high) {
	RelayBoard b = {};
	b.output_kind = RELAY_OUTPUT_GPIO; b.zone_count = 4; b.active_high = active_high;
	const uint8_t pins[8] = {21, 19, 18, 5, N, N, N, N};
	memcpy(b.zone_pins, pins, 8);
	return b;
}

int main() {
	for (int ah = 0; ah < 2; ah++) {
		events.clear(); for (int& l : level) l = ah; // worst case: pins idle at "on"
		RelayBoard b = gpio_board(ah);
		RelayOutput out(b);
		// No pin may become an output while its level would close a relay.
		for (const Event& e : events) if (e.enable_output) assert(e.level == !ah);
		for (int v = 0; v < 256; v++) {
			out.i2c_write(NXP_OUTPUT_REG, 0xFF00 | v);
			for (int i = 0; i < 4; i++) assert((level[b.zone_pins[i]] == ah) == ((v >> i) & 1));
			assert(out.i2c_read(NXP_OUTPUT_REG) == (v & 0x0F));
		}
		out.i2c_write(NXP_CONFIG_REG, 0xFFFF); // non-output registers are ignored
		assert(out.i2c_read(NXP_OUTPUT_REG) == 0x0F);
	}
	RelayBoard s = {};
	s.output_kind = RELAY_OUTPUT_SHIFT_REGISTER; s.zone_count = 6; s.active_high = true;
	s.sr_data = 7; s.sr_clock = 5; s.sr_latch = 6; s.sr_enable = 4;
	for (int& l : level) l = 0;
	latched = 0xFF; events.clear();
	RelayOutput sr(s);
	assert(latched == 0 && level[4] == LOW);
	// Enable must fall only as the very last step, after all-off is latched.
	assert(events.back().pin == 4 && events.back().level == LOW);
	for (int v = 0; v < 256; v++) { sr.i2c_write(NXP_OUTPUT_REG, v); assert(latched == (v & 0x3F)); }
	puts("relay_output_test: OK");
}
