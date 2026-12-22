#pragma once

#include <stdint.h>

// Blink patterns for a single status LED. Timing only, so it can be tested off
// the device. It is driven from the main loop on purpose: if the firmware
// freezes, the blinking stops.
class StatusLed {
public:
	enum Mode : uint8_t { SETUP, CONNECTING, ONLINE };

	// The code is the number of flashes. Codes start at 2 so that one can never
	// be mistaken for the single "all is well" blip.
	enum Code : uint8_t {
		HELD_BY_RAIN = 2,  // rain delay, rain/soil sensor or pause
		SWITCHED_OFF = 3,  // operation disabled in the app
		CLOCK_NOT_SET = 4,
		WEATHER_STALE = 5,
		STORAGE_FAILED = 6,
		POWER_DIPPED = 7,  // last restart was a brownout
		CRASHED = 8,       // last restart was a crash or watchdog
		LAST_CODE = CRASHED,
	};
	static constexpr uint16_t mask(Code code) { return (uint16_t)(1U << code); }

	static constexpr uint32_t FLASH_ON_MS = 250, FLASH_OFF_MS = 350, CODE_GAP_MS = 2000;

	bool lit(uint32_t now, Mode mode, uint16_t codes) {
		if (mode == SETUP) { code = 0; return (now / 125) % 2 == 0; }        // 4 per second
		if (mode == CONNECTING) { code = 0; return (now / 1000) % 2 == 0; }  // 1 s on, 1 s off
		if (!code) {
			if (!codes) return now % 5000 < 100;                             // blip every 5 s
			next(now, codes);
		}
		const uint32_t period = FLASH_ON_MS + FLASH_OFF_MS;
		const uint32_t elapsed = now - started;
		if (elapsed < CODE_GAP_MS) return false; // dark first, so the count has a clear start
		const uint32_t t = elapsed - CODE_GAP_MS;
		if (t < code * period) return t % period < FLASH_ON_MS;
		next(now, codes);
		return false;
	}

private:
	// Several codes take turns, lowest first.
	void next(uint32_t now, uint16_t codes) {
		started = now;
		for (uint8_t i = 1; i <= LAST_CODE + 1; i++) {
			const uint8_t candidate = (code + i) % (LAST_CODE + 1);
			if (candidate >= 2 && (codes >> candidate) & 1) { code = candidate; return; }
		}
		code = 0;
	}
	uint8_t code = 0;
	uint32_t started = 0;
};
