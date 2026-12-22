#include "../services/status_led.h"
#undef NDEBUG
#include <cassert>
#include <cstdio>
#include <vector>

// Watches the LED like a person: count flashes, a dark gap of 1 s ends the count.
static std::vector<int> watch(StatusLed& led, uint32_t& t, uint32_t ms, StatusLed::Mode m, uint16_t codes) {
	std::vector<int> seen; int n = 0; uint32_t dark = 0; bool was = false;
	for (uint32_t i = 0; i < ms; i += 10, t += 10) {
		bool on = led.lit(t, m, codes);
		if (on && !was) n++;
		dark = on ? 0 : dark + 10;
		if (dark >= 1000 && n) { seen.push_back(n); n = 0; }
		was = on;
	}
	return seen;
}

int main() {
	using L = StatusLed;
	for (uint32_t start : {0u, 0xFFFFF000u}) { // second pass crosses the 49-day wrap
		for (int c = 2; c <= L::LAST_CODE; c++) {
			L led; uint32_t t = start;
			auto s = watch(led, t, 40000, L::ONLINE, 1U << c);
			assert(s.size() >= 4); for (int n : s) assert(n == c);
		}
	}
	{ L led; uint32_t t = 0; // two codes alternate
		auto s = watch(led, t, 60000, L::ONLINE, L::mask(L::CLOCK_NOT_SET) | L::mask(L::POWER_DIPPED));
		assert(s.size() >= 4); for (size_t i = 0; i < s.size(); i++) assert(s[i] == (i % 2 ? 7 : 4));
		s = watch(led, t, 40000, L::ONLINE, 0); // clears back to single blips
		assert(s.back() == 1 && s.size() >= 5); }
	{ L led; uint32_t t = 0; int edges = 0; bool was = false;
		for (; t < 10000; t += 5) { bool on = led.lit(t, L::SETUP, 0xFFFF); edges += on && !was; was = on; }
		assert(edges == 40); }
	puts("status_led_test: OK");
}
