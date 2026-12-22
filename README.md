# OpenSprinkler for LilyGO relay boards

An unofficial port of the [OpenSprinkler firmware](https://github.com/OpenSprinkler/OpenSprinkler-Firmware)
to ESP32 relay boards, starting with the 4-channel LilyGO T-Relay.
**Early version:** it builds and flashes, but bench testing isn't finished.

- **[Simple phone guide](docs/phone-guide.md)**: WiFi, the app and everyday watering, in plain English
- **[Download the firmware](https://github.com/Mozzie-AU/Opensprinkler-Lilygo/releases)**: ready-built files for the 4-channel T-Relay
- **[Technical notes](docs/relay-boards.md)**: wiring, pin map, flashing, bench tests and adding a board

Licensed under the GPL, as upstream (see LICENSE.txt).

## WiFi setup

The firmware has its own setup page, so no extra tool is needed.

1. Flash the board, then press reset. It broadcasts an open network named `OS_` plus six characters.
2. Join it from a phone. Stay connected if warned there is no internet, and turn off
   mobile data if the page won't load.
3. Open <http://192.168.4.1>.
4. Pick your network and enter its password. It must be 2.4 GHz. Leave BSSID and Channel blank.
5. Tap **Submit** and stay on the page until it shows the board's new IP address.
   **Write it down.** The board then reboots.
6. Rejoin your normal WiFi and open that address, or add it to the OpenSprinkler app.
   The default device password is `opendoor`; change it.

Reserve the address in your router so it doesn't change. The browser interface needs
internet access to load; watering programs run on the board without it.

### If WiFi is lost or changes

After **5 minutes** without WiFi the setup hotspot opens by itself. Join `OS_xxxxxx`, open
<http://192.168.4.1> and enter the new details.

- Watering programs keep running and the board does not reboot.
- It keeps trying the old network, and closes the hotspot when that comes back.
- New details are saved only if they connect, so a typo can't lose the old ones.
- To open the hotspot at any time, hold the **setup button** (GPIO 15 to GND) for 5 seconds.
  Unused, it closes after 10 minutes.

The hotspot has no password, so while it is open anyone in range can move the board to another
network. Controlling watering still needs the device password.

## Status light

| Red light | Meaning |
|---|---|
| Solid for a few seconds at power-up | Starting |
| One short blip every 5 seconds | **All is well**: online, no faults |
| Slow, even blink (1 s on, 1 s off) | Trying to join WiFi. Watering still runs |
| Fast, even blink (4 a second) | WiFi setup hotspot is open |
| Groups of flashes with a 2 second pause | Count the flashes and use the table below |
| Stays solid, or stays dark | Firmware not running. Power off and on |

| Flashes | Meaning | What to do |
|---|---|---|
| 2 | Watering on hold: rain delay, rain or soil sensor, or paused | Usually nothing |
| 3 | Watering switched off in the app | Side menu > Enable Operation |
| 4 | Clock not set | Check the internet connection. **Programs can run at the wrong time** |
| 5 | No weather update for over a day | Check internet and weather settings |
| 6 | Settings storage failed | Back up, erase and re-flash |
| 7 | Restarted because the supply voltage dipped | Check the power supply and wiring |
| 8 | Restarted after a crash | If it repeats, report it |

Several codes take turns. Codes show only while online; the WiFi patterns come first.
Codes 7 and 8 clear after a day or at the next normal restart.

## Hardware notes

Full wiring and pin map: [docs/relay-boards.md](docs/relay-boards.md).

- **Power:** the board takes 12-24 V **DC** (or 5 V over USB-C). Valves need a separate 24 V **AC**
  transformer. Never connect 24 V AC to the board's DC input.
- **Varistors:** fit one **TDK/EPCOS S14K35** (B72214S0350K101, 35 V AC) per valve, from the relay's
  NO terminal to valve common. Don't fit it across the relay contacts: varistors usually fail short,
  and there that would hold the valve open. Mains types (275 V AC) won't protect a 24 V circuit.
- **Fuse:** fuse the 24 V AC supply to suit the transformer. The board can't sense current, so it
  won't detect a shorted solenoid or a broken valve wire.
- **Setup button (optional):** a normally open push button from GPIO 15 to GND.
- **Clock module (recommended):** a DS1307 or PCF8563 on GPIO 33 (SDA) and 32 (SCL), with I2C
  pull-ups to 3.3 V, never 5 V. Without one, a power cut with no internet leaves the clock wrong,
  and programs can run at the wrong time until the board reconnects.

## Updating the firmware

Download the files from [Releases](https://github.com/Mozzie-AU/Opensprinkler-Lilygo/releases).

- **Over WiFi:** open `http://<board address>/update` and upload the file ending in `-update.bin`.
- **Over USB:** flash the file ending in `-factory.bin` at `0x0` without erasing.

Both keep settings, programs and WiFi details. Export a backup from the app first
(side menu > **Export Configuration**).

---

### View Full Documentation:
[![MkDocs](https://img.shields.io/badge/docs%20by-MkDocs-1f77b4?style=for-the-badge&logo=readthedocs)](https://opensprinkler.github.io/OpenSprinkler-Firmware/)
