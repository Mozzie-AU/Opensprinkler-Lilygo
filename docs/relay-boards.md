# OpenSprinkler on ESP32 relay boards

Runs the official OpenSprinkler firmware on third-party ESP32 relay boards.

| Board | PlatformIO env | Status |
|---|---|---|
| LilyGO T-Relay, 4 channel (ESP32-WROVER, 4 MB) | `trelay4_esp32` | Compiles and flashes. **Bench testing not finished** |
| LilyGO T-Relay S3, 6 channel (16 MB) | `trelay6_esp32s3` | Compiles only |

## T-Relay 4 channel pin map

| Function | GPIO | Notes |
|---|---|---|
| Zones 1-4 | 21, 19, 18, 5 | Relays K1-K4 |
| Sensor 1 / Sensor 2 | 4 / 14 | Switch to GND (rain, flow, soil). 3.3 V only |
| I2C SDA / SCL | 33 / 32 | Optional SSD1306 OLED, RTC, zone expanders. Pull up to 3.3 V |
| Setup button | 15 | Optional, to GND. Hold 5 s to open the WiFi setup hotspot |
| Status LED | 25 | Onboard red LED. See [Status light](../README.md#status-light) |
| Extra GPIO stations | 13, 22, 23, 26, 27 | Selectable in the UI. LilyGO's W5500 shield also uses these |

Zones 5-8 appear in the UI but have no relay. Disable them, or set them to GPIO,
HTTP or Remote stations (a Remote station can be a second controller).

## Power and valve wiring

- Board: 12-24 V **DC** on the screw terminal, or 5 V over USB-C.
- Valves: a separate 24 V **AC** transformer. One leg goes to valve common, the other to
  each relay's COM. Each relay's NO goes to its valve.
- Never connect 24 V AC to the board's DC input.
- Fit one varistor per valve: **TDK/EPCOS S14K35** (B72214S0350K101), 35 V AC, 14 mm disc.
  Connect it at the controller from the relay's NO terminal to valve common, which puts it
  across the solenoid. Don't fit it across the relay contacts: varistors usually fail short,
  and there that would hold the valve open.
- Fuse the 24 V AC supply to suit the transformer, so a shorted varistor or solenoid blows the fuse.

## Flashing

Ready-built files are on the [Releases](https://github.com/Mozzie-AU/Opensprinkler-Lilygo/releases)
page: `-factory.bin` is PlatformIO's `firmware.factory.bin`, and `-update.bin` is `firmware.bin`.

The 4-channel board needs LilyGO's T-U2T adapter. For the first install, write
`firmware.factory.bin` at address `0x0`, either way:

- **Browser (nothing to install):** open <https://espressif.github.io/esptool-js/> in Chrome or
  Edge, connect at 460800 baud, set the address to `0x0`, choose the file and program it.
- **Command line:**

      esptool --chip esp32 --baud 460800 write-flash 0x0 firmware.factory.bin

Flashing replaces the firmware but **keeps saved settings, programs and WiFi details**. To
start clean, erase the whole flash first (Erase Flash in the browser tool, or
`esptool --chip esp32 erase-flash`).

Then follow [WiFi setup](../README.md#wifi-setup).

There are two app slots, so later updates should work over WiFi using
`firmware.bin` (not the factory image). Official online updates do not apply to
these boards: the firmware reports its own target name.

## First bench test (no valves connected)

1. Power up and watch the relay LEDs. K4 is on GPIO 5, which the ESP32 pulls high
   during reset, so check whether it clicks.
2. Reset ten times. No relay should stay on.
3. Run zones 1-4 for a few seconds each and confirm the relay order.
4. Pull the power while a zone runs. It must come back with every relay off.
5. Test a WiFi update (`http://<address>/update`, using `firmware.bin`) and confirm settings survive.
6. Turn the router off. The hotspot should open after 5 minutes with a zone still running, and
   close by itself once the router is back.
7. Hold the setup button for 5 seconds and check the hotspot opens.

## Adding a board

1. Add an entry to `boards/relay_board.h`: output type (GPIO or 74HC595), relay
   count, polarity, setup button, status LED and pins.
2. Add an `[env:...]` to `platformio.ini` that extends `relay_common`.
3. Add a partition table if the flash size needs one.

Up to 8 onboard relays are supported. Beyond that, use PCA9555 zone expanders on I2C
from address 0x24, as on official hardware.

## Differences from official hardware

- No current sensing, so no under/overcurrent alerts and no detection of a broken valve wire.
- No wired Ethernet yet.
- Time comes from the network unless an RTC is fitted. After a power cut with no internet the
  clock is wrong until it reconnects, so fit an RTC (DS1307 or PCF8563 on I2C) if that matters.

## Updating from upstream

    git remote add upstream https://github.com/OpenSprinkler/OpenSprinkler-Firmware
    git fetch upstream && git merge upstream/master
