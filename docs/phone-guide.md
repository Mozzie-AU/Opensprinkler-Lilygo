# Watering from your phone: the simple guide

The controller calls each sprinkler zone a **station**. This one has four, 1 to 4.

**You need:** the controller powered up, your home WiFi password, and your phone.

---

## Part 1: Put the controller on your WiFi (once only)

1. **Turn off mobile data** on your phone. Turn it back on in step 9.
2. Open your phone's **WiFi settings**.
3. Tap the network that starts with **OS_**. It has no password.
4. If your phone says "no internet", choose to **stay connected**.
5. Open your web browser and type this in the address bar: **http://192.168.4.1**
6. Tap your home WiFi in the list and type its password. Leave BSSID and Channel empty.
7. Tap **Submit** and wait. Don't close the page.
8. It will say **Connected!** and show a **Device IP**, such as 192.168.1.57.
   **Write it down:**

   > My controller's address: ______________________

9. Put your phone back on your **home WiFi** and turn mobile data back on.

**It says "Could not connect"?** Check the password and try again.

**The page vanished?** Look at the red light on the controller. One short blip every 5 seconds
means it worked. Look in your router's device list for a name starting with **os-** to find
the address.

**Can't see your home WiFi?** The controller only works with 2.4 GHz WiFi, not 5 GHz.

---

## Part 2: Set up the app (once only)

1. Install the free **OpenSprinkler** app
   ([iPhone](https://apps.apple.com/app/id830988967) |
   [Android](https://play.google.com/store/apps/details?id=com.albahra.sprinklers)).
2. Open it and tap **Add Controller**. If it asks, choose **Manually Add Device**.
3. Fill in:
   - **Device Name:** anything, such as Home
   - **Device Address:** the address you wrote down
   - **Device Password:** opendoor
4. Tap **Submit**.
5. **Change the password.** Open the side menu (top left) and tap **Change Password**.

No app? Type the address you wrote down into your phone's browser. It works the same way.

---

## Part 3: Everyday jobs

The **main menu** is the grid button at the bottom of the screen.

| I want to... | Do this |
|---|---|
| **Stop all watering now** | Main menu > **Stop All Stations** > confirm |
| **Water something once** | Main menu > **Run-Once** > set a time for each station > **Submit** |
| **Skip watering because of rain** | Main menu > **Rain Delay** > set how long |
| **Cancel a rain delay** | Main menu > **Rain Delay** > set it to 0 |
| **Change the watering times** | Main menu > **Edit Programs** |
| **See what is due to run** | Main menu > **Preview Programs** |
| **Rename a station** | Tap the settings icon on its card > **Station Name** |

### Make a watering schedule

1. Main menu > **Edit Programs**, then add a new program.
2. Give it a name, such as Front lawn.
3. Pick the days and the start time.
4. Set how long each station runs. Leave the ones you don't want at 0.
5. Tap **Save New Program**.
6. Check it with **Preview Programs**.

Schedules are stored in the controller. They keep running when your phone is off or away.

---

## Something's wrong

| Problem | Try this |
|---|---|
| The app can't connect | Check your phone is on your **home WiFi**. The app won't reach the controller from elsewhere unless remote access has been set up |
| It still can't connect | Turn the controller off for 10 seconds, turn it on, and wait 2 minutes |
| It worked before, but not now | Its address may have changed. Look in your router's device list for a name starting with **os-** |
| Stations 5 to 8 do nothing | That's normal. This controller has four |
| Water won't stop | Turn off the **tap** first, then the controller's power |
| New router or WiFi password | See **Changing your WiFi** below |
| The red light is flashing | See **What the red light means** below |

### Changing your WiFi

1. Change your router or WiFi password.
2. Wait **5 minutes**. The controller opens its own **OS_** network again.
3. Do **Part 1** again.

In a hurry? If your controller has a setup button, hold it for 5 seconds.
Your watering schedules are kept, and keep running, the whole time.

### What the red light means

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
