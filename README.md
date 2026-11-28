**The main aim of this repository is to help my friend build this camera.**

# CLICKY 📷

> A standalone, wireless point-and-shoot camera — built from scratch on an ESP32-CAM module.

CLICKY is a DIY digital camera that captures full-resolution JPEG photos and AVI videos to a microSD card, shows a live preview on a small TFT screen, and lets you browse, view, play, download, or delete your media from any phone or laptop browser over WiFi — no app, no internet, no cables required. Firmware can be updated over the air too.

---

# Snaps from the camera

[<img src="images/pic40.jpg" width="32%">](images/pic40.jpg) [<img src="images/pic18.jpg" width="32%">](images/pic18.jpg) [<img src="images/pic39.jpg" width="32%">](images/pic39.jpg)

[<img src="images/pic52.jpg" width="32%">](images/pic52.jpg) [<img src="images/pic76.jpg" width="32%">](images/pic76.jpg) [<img src="images/pic63.jpg" width="32%">](images/pic63.jpg)

---

## Table of Contents

- [What it does](#what-it-does)
- [What's new in this version](#whats-new-in-this-version)
- [Hardware you need](#hardware-you-need)
- [Wiring guide](#wiring-guide)
- [Software setup](#software-setup)
- [Partition scheme — important](#partition-scheme--important)
- [Libraries to install](#libraries-to-install)
- [Flashing the firmware](#flashing-the-firmware)
- [How to use CLICKY](#how-to-use-clicky)
  - [Live preview](#live-preview)
  - [Taking a photo](#taking-a-photo)
  - [Recording a video](#recording-a-video)
  - [Grayscale mode](#grayscale-mode)
  - [WiFi gallery mode](#wifi-gallery-mode)
  - [OTA firmware update](#ota-firmware-update)
- [Button behaviour at a glance](#button-behaviour-at-a-glance)
- [The progress bar explained](#the-progress-bar-explained)
- [WiFi gallery guide](#wifi-gallery-guide)
- [File naming on the SD card](#file-naming-on-the-sd-card)
- [Saved settings](#saved-settings)
- [Stability and recovery](#stability-and-recovery)
- [OTA update workflow](#ota-update-workflow)
- [Troubleshooting](#troubleshooting)
- [Technical details](#technical-details)
- [Prototype and Final Project Images](#project-images)

---

## What it does

| Feature            | Detail                                                                                                        |
| ------------------ | ------------------------------------------------------------------------------------------------------------- |
| Live preview       | Real-time viewfinder on a 160×80 TFT display                                                                  |
| Photo capture      | Full UXGA (1600×1200) JPEG saved to SD card                                                                   |
| Flash              | The onboard flash LED (GPIO 4) lights up for photos and stays on during video recording                       |
| Video recording    | QVGA (320×240) video clips saved as AVI (Motion-JPEG) to SD card — no live preview while recording            |
| Grayscale mode     | Hardware-level B&W toggle, persists across reboots                                                            |
| WiFi gallery       | Full-screen viewer with swipe and pinch-zoom, in-browser video playback, thumbnails, SD card usage, download and delete |
| OTA updates        | Push new firmware wirelessly — no USB cable needed after first flash                                          |
| Self-recovering    | Watchdog auto-reboot, "Recovered after hang" report, and automatic retry on camera and SD problems            |
| No internet needed | Everything runs as a self-contained WiFi access point                                                         |

---

## What's new in this version

**Gallery (WiFi mode)**

- **Full-screen viewer** — tap any photo or video to open it, just like a phone gallery.
- **Swipe left/right** to move to the next/previous item, with a **bottom filmstrip** that shows the neighbouring items and follows you as you move.
- **Pinch to zoom**, drag to pan, **double-tap** to zoom in/out, swipe down (or the phone's Back button) to close, tap once to hide/show the controls.
- **Long-press (0.5 s) to select.** Once something is selected, simply tap other items to add or remove them. Download / Delete work on the selection, and the viewer has its own Select, Download and Delete buttons.
- **Play .avi videos right in the browser** — no download needed (details [below](#playing-videos-in-the-gallery)).
- **Video thumbnails** — the first frame of each video with a play badge and its length. The filmstrip marks videos with the same badge.
- **SD card usage** — a compact bar showing percentage used, used/total size and free space.
- **One-file ZIP downloads** — selecting several items downloads a single streamed ZIP with a progress bar.
- **Three thumbnails per row on phones**, and the credit tag now sits at the bottom of the page instead of floating over it.

**Firmware**

- **Faster photo cycle** — after a photo the board restarts straight into the preview, skips the slow start-up banner and just shows `Saved picN`. The camera settles on elapsed time instead of a fixed number of discarded frames.
- **Instant file numbering** — both photo and video counters are stored in flash (NVS), so nothing scans the SD card when you capture.
- **Stability** — task watchdog (auto-reboot on any hang) with a "Recovered after hang" screen showing where it froze, camera init retries with a sensor power-cycle, JPEG validation before saving, checked and verified SD writes, and a "NO SD CARD" screen that waits for you to insert a card.
- **Correct AVI header** — 320×240, real frame sizes and real frame rate, so strict players behave.
- **WiFi gallery tuning** — bigger streaming buffer, WiFi power-save off, and up to 2 connected clients so a phone that dropped uncleanly can't lock you out.
- **New `/info` endpoint** that reports SD card total and used bytes for the usage bar.

---

## Hardware you need

| Part                                           | Notes                                                                                                      |
| ---------------------------------------------- | ---------------------------------------------------------------------------------------------------------- |
| ESP32-CAM (AI Thinker)                         | The main board — includes the OV2640/OV3660 camera                                                         |
| FTDI USB-to-Serial adapter (3.3 V)             | Only needed for the very first flash                                                                       |
| 0.96 inch ST7735 TFT display (160×128)         | Small colour screen for the viewfinder                                                                     |
| MicroSD card                                   | FAT32 formatted, 4 GB or smaller recommended                                                               |
| Tactile push button                            | Momentary normally-open button                                                                             |
| Jumper wires                                   | Male-to-female or male-to-male depending on your setup (Just for prototyping)                              |
| Breadboard                                     | For assembling everything (Just for prototyping)                                                           |
| 1000 mah lipo battery                          | Not necessarily 1000 mah is required                                                                       |
| 5V 2A Step-Up Boost Converter with USB Charger | This project uses fm5324ga ic board and is recommended                                                     |
| Switch                                         | To turn the setup on and off                                                                               |
| Blank/Prototyping PCBs                         | This project uses prototyping PCBs to make the casing; one can use MDF boards, cardboard, 3D printing, etc |

---

## Wiring guide

### ESP32-CAM → TFT Display (ST7735)

The TFT uses SPI. The ESP32-CAM shares SPI pins with the SD card slot, so the CS (chip select) pin is what separates them. As the SD card and display share the same pins, only one of them can be active at any given point. Because of this, video recording works but without a live preview — the screen shows a static "REC" indicator for the whole clip, since the SD card needs exclusive access to those pins to keep up with continuous frame writes.

| TFT Pin         | ESP32-CAM GPIO | Notes                         |
| --------------- | -------------- | ----------------------------- |
| VCC             | 3.3 V          | Power                         |
| GND             | GND            | Power                         |
| SCL (CLK)       | GPIO 3 (RX0)   | SPI clock                     |
| SDA (MOSI)      | GPIO 13        | SPI data                      |
| RES (RESET)     | GPIO -1        | Display reset                 |
| DC (A0)         | GPIO 2         | Data/command select           |
| CS              | GPIO 12        | **TFT\_CS — defined in code** |
| BLK (backlight) | 3.3 V          | Tie to 3.3 V for always-on    |

> The pin numbers above must match your `User_Setup.h` file inside the TFT_eSPI library. See the Software Setup section for details.

> GPIO 4 stays connected to the onboard flash LED, so nothing on the board needs to be modified. The firmware turns the flash on while a photo is captured and keeps it on for the whole video recording.

### Button

| Button pin | ESP32-CAM GPIO | Notes                               |
| ---------- | -------------- | ----------------------------------- |
| One leg    | GPIO 33        | Defined as `BUTTON_PIN` in code     |
| Other leg  | GND            | Internal pull-up is enabled in code |

> GPIO 3 (RX0) is used for the display clock, so we cannot use the serial monitor to send commands to the ESP32-CAM. However, we can still receive data from the ESP32-CAM on the serial monitor (GPIO 1 / TX0) for debugging.

The image below shows the place to connect the wire to use GPIO 33 as the button — solder one leg of the button here and the other leg to GND.

[<img src="images/gpio33-button-solder-point.jpg" width="25%">](images/gpio33-button-solder-point.jpg)

### Power System Wiring

**Battery → Boost/Charger Module**

| Battery      | Boost Converter Pin | Notes                  |
| ------------ | ------------------- | ---------------------- |
| Positive (+) | B+                  | Battery positive input |
| Negative (−) | B−                  | Battery negative input |

**Boost/Charger Module → Switch → ESP32-CAM**

| Boost Converter Pin  | Goes to              | Notes                                      |
| -------------------- | -------------------- | ------------------------------------------ |
| GND (output)         | ESP32-CAM GND        | Direct connection, no switch               |
| 5V (output)          | Slide switch — leg 1 | Positive side of the switch                |
| Slide switch — leg 2 | ESP32-CAM 5V         | Switch in series on the positive line only |

> **Why only the positive line goes through the switch** — it is standard and safe practice to break only the positive wire. The GND stays permanently connected between the module and ESP32-CAM, which is fine and actually helps avoid floating ground issues.

> **USB port on the boost module** — plug any USB-C (or micro-USB depending on your module) cable into it to charge the battery. You do not need to disconnect anything to charge — the module handles charge and output simultaneously.

### SD Card

The SD card is built into the AI Thinker ESP32-CAM module — you do not need to wire anything for it. Just format your microSD card as FAT32 and insert it.

---

## Software setup

### Step 1 — Install Arduino IDE

Download and install Arduino IDE 2.x from [arduino.cc](https://www.arduino.cc/en/software).
I have tested the code on Arduino IDE 2.3.6

### Step 2 — Add ESP32 board support

1. Open Arduino IDE → **File → Preferences**
2. In the "Additional boards manager URLs" field, paste:

```
https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
```

3. Click OK
4. Go to **Tools → Board → Boards Manager**
5. Search for `esp32` and install the package by **Espressif Systems** (version 3.x recommended). I have tested the code on version 3.3.8

### Step 3 — Select the correct board

Go to **Tools → Board → ESP32 Arduino** and select:

```
AI Thinker ESP32-CAM
```

---

## Partition scheme — important

This is the most important setting and it is easy to miss.

The default partition scheme does not have space for OTA updates. You must change it:

**Tools → Partition Scheme → Minimal SPIFFS (1.9MB APP with OTA)**

This creates two equal app slots so the board can hold a running firmware and a new one at the same time, swapping over safely when an update completes.

> If you skip this step, the board will still work but OTA updates will fail silently or corrupt the firmware.

Other board settings to check:

| Setting          | Value                               |
| ---------------- | ----------------------------------- |
| Board            | AI Thinker ESP32-CAM                |
| Upload Speed     | 115200                              |
| Flash Frequency  | 80 MHz                              |
| Flash Mode       | QIO                                 |
| Partition Scheme | Minimal SPIFFS (1.9MB APP with OTA) |
| Core Debug Level | None                                |
| Port             | Your FTDI COM port                  |

---

## Libraries to install

Go to **Tools → Manage Libraries** and install each of these:

| Library      | Author    | What it does                                              |
| ------------ | --------- | --------------------------------------------------------- |
| TFT\_eSPI    | Bodmer    | Drives the ST7735 TFT display (version 2.5.43)            |
| esp32-camera | Espressif | Camera driver (usually included with ESP32 board package) |

The following are part of the ESP32 Arduino core and do not need separate installation:

- `WiFi.h`
- `WebServer.h`
- `DNSServer.h`
- `Update.h`
- `Preferences.h`
- `EEPROM.h` (only used once to import settings from older firmware)
- `SD_MMC.h`
- `FS.h`

### Configuring TFT_eSPI

After installing TFT_eSPI you must edit its configuration file, otherwise the display will not work.

1. Find the library folder. On Windows it is usually:

```
C:\Users\YourName\Documents\Arduino\libraries\TFT_eSPI\
```

2. Open the file `User_Setup.h` in any text editor
3. Comment out all driver definitions and uncomment only:

```
#define ST7735_DRIVER
```

4. Set the colour order as:

```
#define TFT_RGB_ORDER TFT_BGR
```

5. Set the display dimensions:

```
#define TFT_WIDTH  128
#define TFT_HEIGHT 160
```

6. Set the type of display (If the below option does not work, try the others):

```
#define ST7735_REDTAB160x80
```

7. Set the pin definitions to match the wiring table above:

```
#define TFT_CS   12  // Chip Select
#define TFT_RST  -1  // Reset
#define TFT_DC   2   // Data/Command
#define TFT_MOSI 13  // SPI Data
#define TFT_SCLK 3   // SPI Clock
```

8. Save the file

---

## Flashing the firmware

You only need the FTDI adapter for this first flash. After this, everything is wireless.

### Wiring the FTDI adapter

| FTDI pin    | ESP32-CAM pin |
| ----------- | ------------- |
| GND         | GND           |
| VCC (3.3 V) | 3.3 V         |
| TX          | GPIO 3 (RX0)  |
| RX          | GPIO 1 (TX0)  |

> **Display clock shares GPIO 3 with the FTDI TX line.** Disconnect the display's SCL wire from GPIO 3 while flashing over FTDI, and reconnect it afterwards.

To put the ESP32-CAM into flash mode, connect **GPIO 0 to GND** before powering on. You can use a jumper wire. Once flashed, remove that wire and reset the board.

### Steps

1. Wire up the FTDI as above and connect GPIO 0 to GND
2. Plug the FTDI into your computer
3. Open the project `.ino` file (in the `clicky_main` folder) in Arduino IDE
4. Select the correct COM port under **Tools → Port**
5. Click **Upload** (the arrow button)
6. Once you see "Connecting...", press the RST button on the ESP32-CAM if the upload does not start automatically
7. Wait for "Done uploading"
8. Remove the GPIO 0 to GND jumper wire
9. Press RST to restart the board normally

The TFT should light up and show a live camera preview.

---

## How to use CLICKY

### Live preview

As soon as the board starts, the TFT display shows a live viewfinder from the camera. The preview runs at QQVGA resolution (160×120) to keep it smooth. No button press is needed — it just runs.

One important thing is that the display has a resolution of 80×160, while the live preview is at QQVGA (120×160). Due to this mismatch, 40 lines of data are not visible in the live preview but are still captured and saved on the SD card. In landscape mode, 20 lines of data from the top and 20 lines from the bottom are removed, and the preview is centred.

### Taking a photo

Press the button briefly (less than 2 seconds) and release it. The display shows "Capturing...", the board switches the camera to full UXGA (1600×1200), lets the sensor settle for auto exposure / white balance, turns on the flash, grabs a frame, checks that the JPEG is complete, writes it to the SD card and verifies the write. It then restarts straight back into the live preview, skipping the start-up banner and briefly showing `Saved picN`.

The whole cycle, from button press to being back in the live preview, takes approximately 4 seconds.

Photos are saved as `pic1.jpg`, `pic2.jpg`, and so on — see [File naming](#file-naming-on-the-sd-card).

### Recording a video

To start recording, quickly double-press the button — release the first press like a normal short press, then press it again within half a second, like a rapid double-click.

The screen switches to a red "REC" indicator along with the current colour/grayscale mode, and there's a short pause before recording actually begins — this is when the camera reinitialises for video and the SD card is mounted. The flash LED stays on for the whole recording.

**There is no live preview while recording.** The TFT display and SD card share the same SPI pins, and video needs continuous, uninterrupted access to the SD card to keep up with incoming frames in real time, so the display just stays on the static REC screen for the whole clip.

To stop recording, press the button once — a normal short press is enough. There's a brief debounce window right after recording starts, so the press that started the recording can't accidentally be read as the press that stops it. As a safety net, a forgotten recording stops by itself after 30 minutes.

When you stop, CLICKY finalises the video file (writing the real frame count, size and frame rate into the file header) and restarts automatically, returning you to the live preview.

Videos are saved to the SD card as `vid1.avi`, `vid2.avi`, and so on, alongside your photos. Recording is at QVGA (320×240), Motion-JPEG compressed, targeting ~20 fps, packaged in a standard AVI container — playable in VLC and most video players, and directly in the WiFi gallery.

### Grayscale mode

CLICKY supports a hardware grayscale mode using the OV2640/OV3660 camera sensor's built-in effect engine. This means the grayscale conversion happens inside the camera chip itself before the image is even processed — it costs nothing and works at full resolution.

**To toggle grayscale on or off:**

Press and hold the button until the progress bar on screen turns cyan (between 2 and 5 seconds), then release. The board will restart in the new mode.

- If you were in colour mode, it switches to grayscale
- If you were in grayscale, it switches back to colour

The selected mode is saved in the board's flash memory so it survives power cuts and restarts. Every time CLICKY boots, it reads the saved mode and applies it automatically.

When grayscale is active, the live preview on the TFT and all captured photos and videos will be in black and white.

### WiFi gallery mode

Press and hold the button for 5 seconds or more (until the progress bar turns green), then release. The board starts a WiFi access point.

**To access your photos and videos:**

1. On your phone or laptop, open WiFi settings
2. Connect to the network named **CLICKY** (no password)
3. Open any web browser
4. Type `192.168.4.1` in the address bar, or just try opening any website — the captive portal will redirect you automatically
5. The gallery page will load showing all photos and videos on the SD card

See the [WiFi gallery guide](#wifi-gallery-guide) for everything you can do there.

Note: On iOS devices, the gallery page may open automatically when connected to Wi-Fi, but the download feature might not work. In this case, close the gallery page, open a browser like Google Chrome, and manually enter the IP address mentioned above to download the files.

### OTA firmware update

When in WiFi mode, you (and only you, with the password) can push new firmware wirelessly.

1. Connect to the CLICKY WiFi network
2. Open your browser and go to `http://192.168.4.1/update`
3. Your browser will ask for a username and password. They are set by `OTA_USERNAME` and `OTA_PASSWORD` at the top of the source code — **change them before flashing**
4. Drag your new `.bin` firmware file onto the page, or click to browse for it
5. Click **Flash firmware**
6. A progress bar shows the upload. When done, the board restarts automatically with the new firmware

> **Where to get the `.bin` file:** In Arduino IDE, go to **Sketch → Export Compiled Binary**. It saves a file ending in `.ino.bin` in the same folder as your sketch. That is the file to upload — not the `.merged.bin` or `.bootloader.bin`.

> **Critical rule:** Every firmware version you flash must include the OTA code. If you flash a version without it, you will lose the ability to do wireless updates and will need the FTDI cable again.

---

## Button behaviour at a glance

| Press duration                                                   | What happens                                                  |
| ---------------------------------------------------------------- | ------------------------------------------------------------- |
| 0 – 2 seconds                                                    | Short press — takes a photo                                   |
| Quick double-press (two short presses within 0.5s of each other) | Starts video recording — one more press (any length) stops it |
| 2 – 5 seconds                                                    | Toggle press — switches grayscale on or off, then restarts    |
| 5+ seconds                                                       | Long press — starts WiFi gallery mode                         |

---

## The progress bar explained

When you press and hold the button, a progress bar appears on the TFT screen. The colour tells you which action will trigger when you release:

| Bar colour | Time range    | Release action   |
| ---------- | ------------- | ---------------- |
| Yellow     | 0 – 2 seconds | Capture photo    |
| Cyan       | 2 – 5 seconds | Toggle grayscale |
| Green      | 5+ seconds    | Start WiFi mode  |

The text label above the bar also updates:

- **"Toggle Effect"** (with `-> GRAYSCALE` or `-> NORMAL` underneath) — in the cyan zone, release here to toggle grayscale
- **"WiFi Mode"** — in the green zone, the gallery starts as soon as the bar is full

If you release the button while the bar is still yellow (under 2 seconds), the photo is taken immediately.

Video recording isn't tied to how long you hold the button — it's triggered by a quick second press right after you release the first yellow-zone press, so you won't see it represented on the progress bar itself.

---

## WiFi gallery guide

The gallery is a self-contained single-page app served directly from the ESP32's flash memory. It needs no internet connection and works in any modern browser (Chrome, Safari, Firefox, Edge).

### The grid

- Photos and videos are shown in a responsive grid — **three per row on phones**, more on tablets and desktops. Photos come first (newest first), then videos.
- Images load lazily as you scroll. Thumbnails are produced in the browser from the stored photos, so the SD card holds only your original files.
- **Videos show their first frame** with a play badge and their length in the corner.
- At the top, an **SD card** bar shows percentage used, used / total size and free space.
- The page's title area shows the number of photos and videos on the card.

### Opening, swiping and zooming

| Action                         | What it does                                                             |
| ------------------------------ | ------------------------------------------------------------------------ |
| Tap an item                    | Opens it full screen                                                     |
| Swipe left / right             | Next / previous item (arrow keys on a computer)                          |
| Pinch                          | Zoom in and out (mouse wheel on a computer)                              |
| Drag while zoomed              | Pan around the picture                                                   |
| Double-tap                     | Zoom in / back out                                                       |
| Tap once                       | Hide / show the controls                                                 |
| Swipe down, ✕, or phone Back   | Close the viewer                                                         |
| Tap a thumbnail in the strip   | Jump to that item                                                        |

The **filmstrip** at the bottom shows the neighbouring photos and videos (videos carry a play badge) and moves with you as you swipe. The top bar has **Select**, **Download** and **Delete** buttons for the item you are looking at.

### Selecting, downloading and deleting

1. **Press and hold an item for 0.5 s** — a fill animation shows the progress and the item becomes selected.
2. Once anything is selected, **simply tap other items** to add or remove them. (Tapping opens the viewer only while nothing is selected.)
3. Use the buttons above the grid:
   - **Download selected** — one file downloads directly; several files download as **one streamed ZIP** with a progress bar. Keep the page open until it finishes.
   - **Delete selected** — removes the selected files from the SD card after a confirmation.
   - **Select all / Deselect all**
   - **Stop WiFi** — exits WiFi mode and restarts the board, returning to camera mode.

### Playing videos in the gallery

Browsers cannot play `.avi` files directly, but CLICKY's videos are just a series of JPEG frames. The gallery page reads the file as it streams from the SD card, cuts out the frames and draws them on a canvas at the frame rate stored in the video, so **no download or conversion is needed**.

- Playback starts once about one second is buffered and automatically pauses to re-buffer if the WiFi is slower than the video.
- You get play/pause and a seek bar.
- While a video plays, the board is busy serving it, so other images wait; the page pauses its own image loading while the viewer is open.
- Videos are held in the phone's memory while playing, so for very long recordings download the file instead.
- There is no sound — CLICKY has no microphone.

### Good to know

- The ESP32 serves one request at a time, so large galleries load progressively. Photos you have already looked at are cached by the browser for the rest of that WiFi session.
- The very first SD usage reading on a large card can take a few seconds, because the board has to count the free space once.
- Only the first ~25 KB of each video is fetched to make its thumbnail.

---

## File naming on the SD card

Photos and videos are saved in the root directory of the SD card as:

```
pic1.jpg
pic2.jpg
pic3.jpg
...
vid1.avi
vid2.avi
vid3.avi
...
```

The gallery also understands `photos/` and `videos/` folders if you ever use them.

Both photo and video numbering use a **stored counter**, so a capture never has to scan the card:

- The counter keeps climbing, so numbers from deleted files are normally not reused.
- If you delete the newest files from the gallery, the counter rolls back over the gap (a bounded number of steps) so numbering stays tidy.
- If the card has been wiped completely, numbering restarts at 1.
- If the counter is ever behind reality (for example you copied files onto the card), the board detects the name collision and moves to the next free number instead of overwriting anything.

---

## Saved settings

Settings live in the ESP32's non-volatile storage (NVS), in a namespace called `clicky`:

| Key   | Meaning                                       |
| ----- | --------------------------------------------- |
| `fx`  | Camera effect: `0` = colour, `1` = grayscale  |
| `pic` | Next photo number                             |
| `vid` | Next video number                             |
| `init`| Marks that the one-time import has been done  |

On the very first boot of this firmware, any effect and photo number saved by older firmware in EEPROM are imported once, so upgrading does not lose your settings or restart your numbering.

---

## Stability and recovery

CLICKY is designed to fix itself instead of freezing:

- **Watchdog** — if anything hangs for more than 20 seconds the board reboots automatically. On the next start the screen shows **"Recovered after hang"** and the stage where it froze (for example `cap:camera` or `vid:rec`), which also helps debugging.
- **Camera init** — tries up to three times, power-cycling the sensor through its PWDN pin from the second attempt.
- **JPEG validation** — a frame is only saved if it has a valid start and end marker; truncated frames are retried.
- **Checked writes** — every photo is verified after writing (size matches), and a bad or short file is removed rather than left behind.
- **No SD card** — a red **"NO SD CARD"** screen is shown and the board waits quietly; as soon as a card is inserted it restarts and continues.
- **Clean restarts** — mode changes restart the whole board, which is far more reliable than re-initialising the display, camera and SD card in place.

---

## OTA update workflow

Here is the complete workflow for pushing a code change without a cable:

1. Make your changes in Arduino IDE
2. Go to **Sketch → Export Compiled Binary** — wait for compilation
3. Find the `.ino.bin` file in your sketch folder (not `.merged.bin`)
4. Power on CLICKY
5. Hold the button for 5+ seconds → connect to CLICKY WiFi
6. Go to `http://192.168.4.1/update` in your browser
7. Log in with your credentials
8. Drag the `.bin` file onto the page → click Flash
9. Wait for the board to restart
10. Confirm the new firmware is running (check serial output or test new features)

---

## Troubleshooting

**1) Display shows nothing / stays black**

Check your `User_Setup.h` pin definitions in the TFT_eSPI library. The most common cause is the CS, DC, SCLK or RST pins being wrong. Also confirm your wiring matches exactly.

**2) "Camera FAILED!" on screen at boot**

The camera failed to initialise even after retries. Restart the camera. If it persists, check that the camera ribbon cable on the AI Thinker module is fully seated and that your power supply can deliver enough current.

**3) Red "NO SD CARD" screen**

Insert a FAT32-formatted card. The board checks every couple of seconds and restarts by itself once it finds one. If the card is inserted and the message stays, try reformatting it (ExFAT and NTFS are not supported) or try a different card.

**4) WiFi network "CLICKY" does not appear**

Confirm the board has fully booted (display shows the WiFi mode screen). The AP can take a few seconds to appear after the board starts.

**5) OTA page asks for password but won't accept it**

Make sure you are typing the credentials exactly as defined in the source code (`OTA_USERNAME` and `OTA_PASSWORD`). Some browsers cache a failed login — try an incognito/private window.

**6) OTA upload fails halfway**

The `.bin` file may be too large for the partition scheme you selected. Confirm you are using "Minimal SPIFFS (1.9MB APP with OTA)" and that the sketch size is under 1.9 MB (check the output panel in Arduino IDE after compiling).

**7) Photos are all black or very dark**

Auto-exposure needs the sensor to have been running for a moment. The firmware waits for it to settle and discards a few warm-up frames before saving. If it persists, try capturing in better lighting.

**8) Button does nothing**

Check the button wiring — one leg to the pin set as `BUTTON_PIN` in the code (GPIO 33 in this build), the other to GND.

**9) Double-press doesn't start a recording**

The second press has to land within half a second of releasing the first one. If you pause too long between the two presses, the board treats them as two separate photo captures instead of a recording trigger.

**10) The screen shows "Recovered after hang"**

The watchdog rebooted the board after something froze. The second line tells you where. Occasional occurrences are usually a weak power supply or a flaky SD card; if it repeats at the same stage, check power and the card.

**11) A video won't play in the gallery**

Make sure you are using a current browser (Chrome, Safari 15+, Firefox, Edge) and that the page is still open while the video loads. Very long videos use a lot of phone memory — download those instead. If a recording was cut short by a power loss, the gallery plays the frames that were saved.

**12) Video thumbnails or images appear slowly**

The ESP32 serves one file at a time. Give the page a moment, and avoid opening several gallery tabs at once.

**13) Display glitches while using a breadboard**

Use short jumper wires and make sure all connections are secure. See the note at the bottom of this page.

---

## Technical details

| Property           | Value                                                                                                              |
| ------------------ | ------------------------------------------------------------------------------------------------------------------ |
| Microcontroller    | ESP32-S (dual-core 240 MHz)                                                                                        |
| Camera sensor      | OV2640/OV3660                                                                                                      |
| Preview resolution | QQVGA 160×120 RGB565                                                                                               |
| Capture resolution | UXGA 1600×1200 JPEG (with PSRAM), SVGA fallback                                                                    |
| Video resolution   | QVGA 320×240, Motion-JPEG frames in an AVI container, ~20 fps target, 30 minute safety limit                       |
| Display            | 0.96 inch ST7735 160×128 TFT via SPI (clock on GPIO 3)                                                             |
| Storage            | MicroSD via SD_MMC in 1-bit mode (capture, recording and gallery)                                                  |
| WiFi               | 802.11 b/g/n, AP mode only, power-save off, up to 2 clients                                                        |
| AP IP address      | 192.168.4.1                                                                                                        |
| Gallery transport  | Streamed from SD with an 8 KB buffer; multi-file downloads are one uncompressed (stored) ZIP, up to 4 GB           |
| Gallery endpoints  | `/list`, `/download`, `/zip`, `/delete`, `/info` (SD total/used bytes), `/stop`, `/update` (OTA)                   |
| OTA method         | HTTP multipart upload via ESP32 Update library                                                                     |
| Saved settings     | NVS namespace `clicky` (effect, next photo number, next video number); legacy EEPROM imported once                 |
| Watchdog           | 20 s task watchdog, auto-reboot with last-stage report                                                             |
| Flash size         | 4 MB                                                                                                               |
| PSRAM              | 4 MB (used for large frame buffers)                                                                                |
| Partition scheme   | Minimal SPIFFS — two 1.875 MB OTA app slots                                                                        |

---

## Project images

[<img src="images/1.jpeg" width="32%">](images/1.jpeg) [<img src="images/2.jpeg" width="32%">](images/2.jpeg) [<img src="images/3.jpeg" width="32%">](images/3.jpeg)

[<img src="images/4.jpeg" width="32%">](images/4.jpeg) [<img src="images/5.jpeg" width="32%">](images/5.jpeg) [<img src="images/6.jpeg" width="32%">](images/6.jpeg)

---

> **Important**
>
> When prototyping on a breadboard, use short jumper cables and ensure all connections are secure. Poor-quality wires or loose connections can cause the display to render incorrectly, often showing distorted colors such as green or yellow across the image. Soldering the connections as shown in the above images is recommended.

---

*A photo is forever.*
