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
| New router or WiFi password | See below |

### Changing your WiFi

**Before** you change your router or WiFi password, while the app still works:

1. Main menu > **Edit Options** > **Reset** > **Reset Wireless Settings**.
2. Change your WiFi, then do Part 1 again.

If the WiFi has already changed, the controller can't be reached from a phone.
Give your router its old network name and password if you can. Otherwise, ask whoever
set the controller up to re-flash it.
