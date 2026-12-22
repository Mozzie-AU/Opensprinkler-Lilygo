#pragma once

#include "board_profile.h"

// ESP32-family relay boards. Pick exactly one with a build flag, for example
// -DOS_BOARD_LILYGO_T_RELAY_4. With none set, the build is stock OpenSprinkler v4.
//
// To add a board: add an #elif entry below and an env in platformio.ini.
// No other source file should need to know the board's name.
#if defined(OS_BOARD_LILYGO_T_RELAY_4) || defined(OS_BOARD_LILYGO_T_RELAY_S3)
#define OS_RELAY_BOARD 1
#define OS_WIFI_FALLBACK 1 // setup hotspot when WiFi is lost, see services/wifi_fallback.h
#endif

namespace osboard {

enum RelayOutputKind : uint8_t {
	RELAY_OUTPUT_GPIO,           // one GPIO per relay
	RELAY_OUTPUT_SHIFT_REGISTER, // relays behind a single 74HC595
};

struct RelayBoard {
	const char* update_target;   // must never match an official release target
	RelayOutputKind output_kind;
	uint8_t zone_count;          // relays fitted, 1-8; other zones can be remote/HTTP/GPIO
	bool active_high;
	uint8_t zone_pins[8];        // RELAY_OUTPUT_GPIO only
	uint8_t sr_data, sr_clock, sr_latch, sr_enable; // shift register only; enable is active low
	uint8_t i2c_sda, i2c_scl;    // optional OLED (0x3C), RTC and zone expanders (0x24+)
	uint8_t setup_button;        // to GND; hold 5 s to open the WiFi setup hotspot
	uint8_t status_led;          // lit when low; patterns are in services/status_led.h
	BoardProfile profile;        // menu buttons and sensors
};

constexpr uint8_t NOPIN = UNUSED_PIN;

#if defined(OS_BOARD_LILYGO_T_RELAY_4)

// LilyGO T-Relay, 4 channels, ESP32-WROVER, 4 MB flash.
// GPIO 22, 23, 26, 27, 13 and 36 are left alone: LilyGO's W5500 shield uses them.
// GPIO 12 is avoided because it selects flash voltage at reset.
constexpr RelayBoard RELAY_BOARD = {
	"trelay4-esp32", RELAY_OUTPUT_GPIO, 4, true,
	{21, 19, 18, 5, NOPIN, NOPIN, NOPIN, NOPIN},
	NOPIN, NOPIN, NOPIN, NOPIN,
	33, 32,
	15, 25,
	{{{NOPIN, NOPIN, NOPIN}, {4, 14, NOPIN, NOPIN}, {NOPIN, NOPIN, NOPIN, NOPIN},
	  NOPIN, NOPIN, NOPIN, NOPIN, NOPIN, NOPIN, NOPIN, NOPIN},
	 2, CAP_NONE, 0},
};
// Header pins the UI may offer as "GPIO" stations, e.g. for extra relay modules.
#define RELAY_BOARD_FREE_GPIO {13, 22, 23, 26, 27}

#elif defined(OS_BOARD_LILYGO_T_RELAY_S3)

// LilyGO T-Relay S3, 6 channels, 16 MB flash. Bits 6 and 7 of the 74HC595 are LEDs.
// The enable pin only exists on V1.1; driving it on V1.0 has no effect.
// I2C carries the onboard PCF8563 RTC. Sensor pins are not assigned yet.
constexpr RelayBoard RELAY_BOARD = {
	"trelay6-esp32s3", RELAY_OUTPUT_SHIFT_REGISTER, 6, true,
	{NOPIN, NOPIN, NOPIN, NOPIN, NOPIN, NOPIN, NOPIN, NOPIN},
	7, 5, 6, 4,
	16, 17,
	0, NOPIN,
	{{{NOPIN, NOPIN, NOPIN}, {NOPIN, NOPIN, NOPIN, NOPIN}, {NOPIN, NOPIN, NOPIN, NOPIN},
	  NOPIN, NOPIN, NOPIN, NOPIN, NOPIN, NOPIN, NOPIN, NOPIN},
	 0, CAP_NONE, 0},
};
#define RELAY_BOARD_FREE_GPIO {}

#endif

#if defined(OS_RELAY_BOARD)
static_assert(RELAY_BOARD.zone_count >= 1 && RELAY_BOARD.zone_count <= 8,
	"Onboard relays must fit the first bank of eight zones");
#endif

} // namespace osboard
