# Tricorder — Rev 3

> A working Star Trek Tricorder built around the Seeed Studio XIAO ESP32S3 Sense. It has an LCARS-style screen, real sensors, touch pads, moving lights and sound.

![Version](https://img.shields.io/badge/version-Rev%203-orange)
![Platform](https://img.shields.io/badge/platform-ESP32--S3-blue)
![IDE](https://img.shields.io/badge/IDE-Arduino-teal)
![License](https://img.shields.io/badge/license-MIT-green)
[![Compile](https://github.com/vishalqsoni/Tricoder-Rev3/actions/workflows/compile.yml/badge.svg)](https://github.com/vishalqsoni/Tricoder-Rev3/actions/workflows/compile.yml)

<img width="3024" height="3024" alt="Tricorder Rev 3" src="https://github.com/user-attachments/assets/f29d8313-310d-4ffa-adbf-023179df9996" />

**Rev 3 is the final version of this project.** It is a different and more efficient version than Rev 2, with WS2812B light animations, LCARS-style graphics and video animations that run from frames in header files.

**Which branch?** `main` has the stable firmware version. The current code files are in `rev3-documented-code`, until [pull request #1](https://github.com/vishalqsoni/Tricoder-Rev3/pull/1) is merged.

The full build story, with photos and videos, is on Hackster: [Star Trek Tricorder: A Forgotten Build Brought Back to Life](https://www.hackster.io/iwantmyspace2002/star-trek-tricorder-a-forgotten-build-brought-back-to-life-8a4cb5).

## Table of Contents

- [What's New in Rev 3](#whats-new-in-rev-3)
- [Features](#features)
- [Hardware](#hardware)
- [Wiring](#wiring)
- [Breadboard Version](#breadboard-version)
- [Getting Started](#getting-started)
- [Using the Tricorder](#using-the-tricorder)
- [How the Firmware Works](#how-the-firmware-works)
- [Files](#files)
- [Make It Your Own](#make-it-your-own)
- [Related Projects](#related-projects)
- [Credits](#credits)
- [License](#license)

---

## What's New in Rev 3

- **Moving lights:** 35 WS2812B LEDs with several patterns at the same time: running dots, a comet with a fading tail, blinking lights, and a dot that moves back and forth. During an alert, all of them turn red.
- **LCARS-style graphics:** frames and backgrounds in the style of the Star Trek computer screens.
- **Video animations:** 31 frames for the startup and 15 for the scan. Every frame is a picture in its own header file, in `Tricorder/graphics/`, and the firmware shows them one after another.
- **Alert:** a warning text that types itself out.
- **Sound:** 5 audio clips on a JQ6500 module: startup, click, scanning, alarm and a funny clip.
- **Two more touch pads:** `E` switches the lights, and `F1F2` starts the alert.
- **Power screen:** voltage, current and power. The charge bar is [not a real battery level](#known-limit-the-charge-bar).
- **Longer battery life:** the sensors sleep when they are not needed, and the lights can be switched off.
- **Cleaner code:** every part has its own file, named after what it does, and all settings are in one place.

## Features

| Feature | Description |
|---|---|
| LCARS-style screen | Menu and screens on a 1.8" ST7735 TFT (160 x 128 pixels) |
| Environment | Temperature and air pressure from a BME280. The altitude is estimated from the pressure. |
| Power | Voltage, current and power on the 5 V side, from an INA219 |
| Touch | 6 TTP223 touch pads, read through one MCP23008 chip |
| Lights | 35 WS2812B LEDs on two strips |
| Sound | JQ6500 module with its own memory for the audio clips |
| Scanning screen | 15 pictures with sound, just for show |
| Alert | Warning text, alarm sound and red lights |
| Camera | Code for the OV2640 of the XIAO is included, but not finished and switched off |

---

## Hardware

| Part | Used for |
|---|---|
| Seeed Studio XIAO ESP32S3 Sense | Controller |
| ST7735 1.8" TFT, 160 x 128 | Screen |
| BME280 | Temperature and pressure |
| INA219 | Voltage, current and power on the 5 V side, after the booster |
| MCP23008 | Reads the touch pads |
| TTP223 x 6 | Touch pads (one is a spare) |
| WS2812B-2020 x 35 | Lights: 20 on strip 1, 15 on strip 2 |
| JQ6500 and a small speaker | Sound |
| 1000 mAh Li-ion battery, TP4056 charger, 3.7 V to 5 V booster | Power |
| Reed switch and AO3407A MOSFET | Switches the power on when the lid opens |
| 20-pin FFC cable, 1 mm pitch, with 2 connectors | Joins the two main boards |

The schematics and board files are in [Tricoder-Rev2-Circuits](https://github.com/vishalqsoni/Tricoder-Rev2-Circuits). The circuit is the same as in Rev 2, only with a reed switch in place of the Hall sensor.

## Wiring

The custom boards and a breadboard use the same pins, so the firmware is the same for both.

| Module | Module pin | XIAO pin | GPIO |
|---|---|---|---|
| Display | CS | D3 | 4 |
| | A0 (also called DC) | D4 | 5 |
| | RESET | D5 | 6 |
| | SCK | D8 | 7 |
| | SDA (also called MOSI) | D10 | 9 |
| BME280, INA219, MCP23008 | SDA | D1 | 2 |
| | SCL | D2 | 3 |
| LED strip 1 (20 LEDs) | DIN | D9 | 8 |
| LED strip 2 (15 LEDs) | DIN | D0 | 1 |
| JQ6500 | TX | D7 | 44 |
| | RX | D6 | 43 |

I2C addresses: MCP23008 `0x20`, INA219 `0x40`, BME280 `0x76` or `0x77`.

The touch pads are connected to the MCP23008:

| MCP23008 | Pad | What it does |
|---|---|---|
| GP0 | `BIO` | Next menu entry, or back to the menu |
| GP1 | `MET` | Opens the selected entry |
| GP2 | `GEO` | Previous menu entry, or back to the menu |
| GP3 | `E` | Lights off or on |
| GP4 | spare | Not used yet |
| GP5 | `F1F2` | Starts the alert |

You can leave parts out. The Tricorder starts without them, and a screen whose sensor is missing says `NO SENSOR`.

## Breadboard Version

Three custom boards are a lot for a first build. You can also build the Tricorder on a breadboard with ready-made modules. The pins are the same as on the custom boards, so the same firmware runs without any changes.

![Wiring of the Tricorder on a breadboard, made with Fritzing](docs/breadboard_overview.png)

The pictures are made with [Fritzing](https://fritzing.org). To look closer or change something, open [tricorder_breadboard.fzz](docs/tricorder_breadboard.fzz) in Fritzing.

You need a XIAO ESP32S3, a 1.8" ST7735 display, an MCP23008 in the 18-pin DIP package, five TTP223 touch pads, two 4.7 kΩ resistors, a BME280 module, WS2812B LED strips, and a JQ6500 with a small speaker. The power comes from the USB-C cable, so no battery, charger or booster is needed.

Upload the firmware first. Then add one part at a time, and check it before you go on. The number of a step opens a picture with all its wires:

| Step | Add | Check |
|---|---|---|
| [1](docs/breadboard_step_1.png) | Display | The startup animation plays and the menu appears. |
| [2](docs/breadboard_step_2.png) | MCP23008, touch pads and resistors | `BIO` and `GEO` move through the menu. |
| [3](docs/breadboard_step_3.png) | BME280 | `TEMP` shows the temperature. |
| [4](docs/breadboard_step_4.png) | LED strips | The lights move, and `E` switches them off. |
| [5](docs/breadboard_step_5.png) | JQ6500 and speaker | Every touch clicks. |

- Unplug the USB cable before you change any wires.
- The two red rails carry different voltages: 3.3 V at the top (red wires) and 5 V at the bottom (orange wires). Never connect them to each other.
- The order of the pins differs between modules. Go by the names, not by the position in the picture.
- The notch of the MCP23008 points to the left.
- LED strips can need more than 500 mA. Use a USB charger with at least 1 A. Shorter strips work too.
- `BATT` says `NO SENSOR`, because the INA219 is not part of this version.

---

## Getting Started

### 1. Get the code

Click **Code > Download ZIP** at the top of this page and unpack it, or use git:

```bash
git clone https://github.com/vishalqsoni/Tricoder-Rev3.git
```

### 2. Prepare the Arduino IDE

Add this address in **Settings > Additional boards manager URLs**, then install **esp32 by Espressif Systems** in the Boards Manager:

```
https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

Install these libraries in the Library Manager:

- Adafruit GFX Library
- Adafruit ST7735 and ST7789 Library
- Adafruit BME280 Library
- Adafruit INA219
- Adafruit NeoPixel

The JQ6500 needs no library.

### 3. Copy the sounds to the JQ6500

The sounds are in `assets_raw/JQ6500 Audio `. The module knows them only by their number, so copy them in this order:

| Track | File | Played |
|---|---|---|
| 1 | `alarm.wav` | When the alert starts |
| 2 | `clicking.wav` | When a pad is touched |
| 3 | `Data talks.wav` | Not used yet |
| 4 | `scanning.wav` | During the scan |
| 5 | `startup.wav` | At the start |

### 4. Upload

1. Open `Tricorder/Tricorder.ino`.
2. Choose the board **XIAO_ESP32S3**.
3. Click **Upload**.

If something does not work, open the Serial Monitor at 115200 baud and press the reset button. It shows which chips were found:

```
MCP23008 ok
BME280 ok
INA219 not found
```

---

## Using the Tricorder

| Menu entry | What you see |
|---|---|
| `SCAN` | The scanning animation with its sound, for 16 seconds |
| `PRESS` | Air pressure in hPa |
| `ALT` | Altitude in meters, estimated from the pressure |
| `TEMP` | Temperature in °C |
| `BATT` | Voltage, current and power on the 5 V side. The charge bar stays near 100%, see below. |
| `FUNNY` | A starship picture and a Star Trek audio clip, just for fun |

The camera screen is not finished yet, so `CAMERA` is only in the menu when `USE_CAMERA` is `1` in `config.h`.

- `BIO` and `GEO` move through the menu, and `MET` opens an entry. On every other screen, `BIO` and `GEO` go back to the menu.
- `E` switches the lights off and on. With the lights off, the battery lasts longer.
- `F1F2` starts the alert. It takes 7 seconds.
- During a scan or an alert, the touch pads do nothing.

The altitude comes from the barometric formula, with 1013.25 hPa as the pressure at sea level. The real pressure at sea level changes with the weather, so it is only an estimate:

$$h = 44330 \left(1 - \left(\frac{P}{P_0}\right)^{0.1903}\right)$$

### Known limit: the charge bar

The INA219 is connected after the booster, so it measures the steady 5 V side and not the battery. The charge bar maps 3.0 to 4.2 V onto 0 to 100%, so it stays near 100% whatever the battery level is. If you build your own, put the INA219 between the battery and the booster. Then the bar can follow the battery.

---

## How the Firmware Works

**One screen at a time.** `Tricorder.ino` remembers which screen is open. On every pass of `loop()`, it does three things:

```
loop()
 ├── ledsUpdate()        moves the lights
 ├── updateScreen()      lets the open screen show something new
 └── handleTouch()       does what the touched pad is for
```

**Nothing waits.** After the startup, the code never stops to wait for something. It asks the clock whether it is time for the next step, and goes on if it is not. That is why the lights keep moving while the screen, the sensors and the sound are busy.

**Lights from the clock.** The position of every light is worked out from the time. For example, `3 + elapsed / 200 % 4` is a dot that runs over LEDs 3 to 6 and moves every 200 ms. The colors are sent to the LEDs only when something has changed.

**Fast pictures.** All pictures are stored in flash as RGB565 arrays, so no SD card is needed. A full screen is 41 kB. It is sent in one go, which takes about 12 ms at 27 MHz.

**No flicker.** The background is drawn once, when a screen opens. After that, only the number is drawn again, and only if it has changed by 0.2 or more.

**Sound on its own.** The JQ6500 plays the clips by itself. The ESP32 sends it 6 bytes to start one, and does not wait for an answer.

**Sleeping sensors.** The BME280 and the INA219 sleep until their screen is open. Then they wake up for one measurement at a time: every 2 seconds for the BME280, and 5 times a second for the INA219.

---

## Files

```
Tricorder/                    The sketch. Open Tricorder.ino in the Arduino IDE.
├── Tricorder.ino             Setup, loop, and what the touch pads do
├── config.h                  All pins, addresses and times
├── screens.h                 Names of all the screens
│
├── display                   The TFT display
├── touch_pads                The six touch pads (MCP23008)
├── audio_player              The sounds (JQ6500)
├── led_animations            The light patterns, with a map of all 35 LEDs
├── environment_sensor        Temperature, pressure and altitude (BME280)
├── power_monitor             Voltage, current and power (INA219)
│
├── startup_screen            Splash screen and startup animation
├── menu_screen               Main menu
├── sensor_screen             Pressure, altitude and temperature
├── battery_screen            Battery values and charge bar
├── scanning_screen           Scanning animation
├── alert_screen              Alert that types a warning
├── funny_screen              FUNNY: starship and audio clip
├── camera_screen             Camera (not finished, switched off in config.h)
│
└── graphics/                 All pictures the firmware shows

extras/                       Pictures and fonts the firmware does not use
assets_raw/                   Original pictures and sounds
```

Every name without an ending is a pair of files: the `.h` file says what the part can do, and the `.cpp` file does it.

---

## Make It Your Own

| To change this | Look here |
|---|---|
| Pins, volume, or how long something takes | `config.h` |
| A light pattern | `led_animations.cpp`. The map at the top shows which LED does what. |
| The alert message | `MESSAGE` in `alert_screen.cpp` |
| A menu entry | `MENU` in `menu_screen.cpp` |
| The scanning or startup pictures | `graphics/scanning_pictures.h` or `graphics/startup_pictures.h` |

To turn your own picture into an array, scale it to 160 x 128 pixels and convert it to RGB565 with an online "image to array" converter.

The camera code can be tried by setting `USE_CAMERA` to `1` in `config.h`. It also needs the **JPEGDecoder** library, and **OPI PSRAM** in the Tools menu.

---

## Related Projects

| Project | Contents |
|---|---|
| [Tricoder-Rev2-Circuits](https://github.com/vishalqsoni/Tricoder-Rev2-Circuits) | KiCad files of the main board, the sensor panel and the LED board |
| [TR-109](https://github.com/directive0/TR-109) by Chris "directive0" Barrett | The 3D model of the case |

## Credits

- **Firmware and electronics:** [Vishal Soni](https://github.com/vishalqsoni)
- **Case:** the [TR-109](https://github.com/directive0/TR-109) by Chris "directive0" Barrett (MIT license), printed without changes to the design
- **Breadboard picture:** made with [Fritzing](https://fritzing.org), with parts by Adafruit, GOKUX, Dean Cording and John De Cristofaro
- **LCARS backgrounds:** some of them come from [picorderOS](https://github.com/directive0/picorderOS)
- **3D printing service:** [JustWay](https://justway.com)

This is a fan-made project. Star Trek and related names belong to their respective owners, and this project is not affiliated with or endorsed by them. The Star Trek pictures and sounds in this repository belong to their respective owners too.

## License

The code is under the MIT License. See [LICENSE](LICENSE) for details.
