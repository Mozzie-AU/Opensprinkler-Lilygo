#pragma once

#include <stdint.h>

// Decides when the setup hotspot opens, closes and retries WiFi. It only does
// timing, so it can be tested off the device; main.cpp carries out the actions.
class WifiFallback {
public:
	enum Action : uint8_t {
		NONE,
		OPEN,   // start the hotspot next to normal operation
		CLOSE,  // stop the hotspot; the saved network is connected
		RETRY,  // try the saved network again
		SAVE,   // newly entered details work: store them
		REVERT, // newly entered details failed: go back to the saved ones
	};

	static constexpr uint32_t OFFLINE_MS = 5UL * 60000UL;       // offline this long opens the hotspot
	static constexpr uint32_t HOLD_MS = 5000UL;                 // setup button hold time
	static constexpr uint32_t RETRY_MS = 60000UL;               // retry interval with nobody on the hotspot
	static constexpr uint32_t RETRY_BUSY_MS = 5UL * 60000UL;    // retrying disturbs the hotspot, so go slower
	static constexpr uint32_t TRIAL_MS = 30000UL;               // time allowed for new details to connect
	static constexpr uint32_t CONFIRM_MS = 20000UL;             // keep the page up so the new IP can be read
	static constexpr uint32_t MANUAL_IDLE_MS = 10UL * 60000UL;  // close an unused button-opened hotspot

	bool is_open() const { return open; }

	// New network details were entered and a connection attempt has started.
	void submitted(uint32_t now) {
		if (!open) return;
		trial = true;
		confirmed = false;
		mark = now;
	}

	Action update(uint32_t now, bool connected, uint8_t clients, bool pressed) {
		const bool held = button_held(now, pressed);
		if (!open) {
			if (connected) offline_since = now;
			if (held) return start(now, true);
			if (now - offline_since >= OFFLINE_MS) return start(now, false);
			return NONE;
		}
		if (clients) idle_since = now;
		if (trial) {
			if (connected) {
				trial = false;
				confirmed = true;
				mark = now;
				return SAVE;
			}
			if (now - mark < TRIAL_MS) return NONE;
			trial = false;
			retry_at = now;
			return REVERT;
		}
		if (connected) {
			if (confirmed) return now - mark >= CONFIRM_MS ? stop(now) : NONE;
			if (manual) return now - idle_since >= MANUAL_IDLE_MS ? stop(now) : NONE;
			return clients ? NONE : stop(now);
		}
		// Offline: from here this behaves like an automatically opened hotspot.
		confirmed = false;
		manual = false;
		if (now - retry_at >= (clients ? RETRY_BUSY_MS : RETRY_MS)) {
			retry_at = now;
			return RETRY;
		}
		return NONE;
	}

private:
	bool button_held(uint32_t now, bool pressed) {
		if (!pressed) {
			was_pressed = false;
			return false;
		}
		if (!was_pressed) {
			was_pressed = true;
			fired = false;
			pressed_since = now;
		}
		if (fired || now - pressed_since < HOLD_MS) return false;
		fired = true; // one action per press
		return true;
	}
	Action start(uint32_t now, bool by_button) {
		open = true;
		manual = by_button;
		trial = confirmed = false;
		idle_since = retry_at = now;
		return OPEN;
	}
	Action stop(uint32_t now) {
		open = trial = confirmed = manual = false;
		offline_since = now;
		return CLOSE;
	}

	bool open = false, manual = false, trial = false, confirmed = false;
	bool was_pressed = false, fired = false;
	uint32_t offline_since = 0, idle_since = 0, retry_at = 0, mark = 0, pressed_since = 0;
};
