# OpenSprinkler for LilyGO relay boards

An unofficial port of the [OpenSprinkler firmware](https://github.com/OpenSprinkler/OpenSprinkler-Firmware)
to ESP32 relay boards, starting with the 4-channel LilyGO T-Relay.
**Early version:** it builds and flashes, but bench testing isn't finished.

- **[Simple phone guide](docs/phone-guide.md)**: WiFi, the app and everyday watering, in plain English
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

### Changing WiFi later

There is **no automatic hotspot fallback**. If the board can't join its saved network it
keeps retrying and does not reopen the setup page.

- **Board still reachable:** Edit Options > Reset > **Reset Wireless Settings**, then repeat the setup.
- **Board not reachable:** erase the whole flash, then flash again. This also wipes programs
  and settings. Flashing without erasing keeps the old WiFi details.

The official button combination for this needs button 2, which isn't assigned on the T-Relay.

---

### View Full Documentation:
[![MkDocs](https://img.shields.io/badge/docs%20by-MkDocs-1f77b4?style=for-the-badge&logo=readthedocs)](https://opensprinkler.github.io/OpenSprinkler-Firmware/)
