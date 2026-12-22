#include "../services/wifi_fallback.h"
#undef NDEBUG
#include <cassert>
#include <cstdio>
#include <vector>

using W = WifiFallback;

// Steps time in 100 ms ticks and records every action with its time.
struct Sim {
	W w; uint32_t t; std::vector<std::pair<W::Action, uint32_t>> log;
	bool connected = false, pressed = false; uint8_t clients = 0;
	explicit Sim(uint32_t start = 0) : t(start) {}
	void run(uint32_t ms) {
		for (uint32_t end = t + ms; t != end; t += 100) {
			W::Action a = w.update(t, connected, clients, pressed);
			if (a != W::NONE) log.push_back({a, t});
		}
	}
	W::Action last() { return log.empty() ? W::NONE : log.back().first; }
	int count(W::Action a) { int n = 0; for (auto& e : log) n += e.first == a; return n; }
};

int main() {
	{ // Router down from boot: opens at 5 min, retries, closes when the router returns.
		Sim s; s.run(W::OFFLINE_MS); assert(s.log.empty());
		s.run(1000); assert(s.last() == W::OPEN);
		s.run(5 * 60000); assert(s.count(W::RETRY) == 5);
		s.connected = true; s.run(1000); assert(s.last() == W::CLOSE && !s.w.is_open());
		s.run(60 * 60000); assert(s.last() == W::CLOSE);
		s.connected = false; s.run(4 * 60000); assert(s.last() == W::CLOSE); // full wait again
		s.run(70000); assert(s.last() == W::OPEN);
	}
	{ // Short dropouts never open it.
		Sim s; for (int i = 0; i < 20; i++) { s.connected = false; s.run(4 * 60000); s.connected = true; s.run(200); }
		assert(s.log.empty());
	}
	{ // A phone parked on the hotspot slows retries but cannot stop them.
		Sim s; s.run(W::OFFLINE_MS + 1000); s.clients = 1; s.run(20 * 60000);
		assert(s.count(W::RETRY) >= 3 && s.count(W::RETRY) <= 4);
	}
	{ // Wrong password reverts; right one saves, then closes after a pause.
		Sim s; s.run(W::OFFLINE_MS + 1000); s.clients = 1;
		s.w.submitted(s.t); s.run(W::TRIAL_MS - 1000); assert(s.last() == W::OPEN);
		s.run(2000); assert(s.last() == W::REVERT && s.w.is_open());
		s.w.submitted(s.t); s.run(3000); s.connected = true; s.run(1000); assert(s.last() == W::SAVE);
		s.run(W::CONFIRM_MS - 2000); assert(s.w.is_open());
		s.run(3000); assert(s.last() == W::CLOSE);
		assert(s.count(W::SAVE) == 1 && s.count(W::REVERT) == 1);
	}
	{ // Button: short press ignored, 5 s opens once while online, unused closes after 10 min.
		Sim s; s.connected = true; s.run(1000);
		s.pressed = true; s.run(4800); s.pressed = false; s.run(1000); assert(s.log.empty());
		s.pressed = true; s.run(60000); s.pressed = false; assert(s.count(W::OPEN) == 1 && s.w.is_open());
		s.run(W::MANUAL_IDLE_MS); assert(s.last() == W::CLOSE && s.count(W::OPEN) == 1);
	}
	{ // Millisecond counter wraps after 49 days.
		Sim s(0xFFFFFFFFUL - 95); s.connected = true; s.run(1000); s.connected = false;
		s.run(W::OFFLINE_MS - 2000); assert(s.log.empty()); s.run(3000); assert(s.last() == W::OPEN);
	}
	puts("wifi_fallback_test: OK");
}
