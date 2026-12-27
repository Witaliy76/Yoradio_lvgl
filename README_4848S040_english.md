[Back to the English project README](readme_english.md) — [Russian board guide](README_4848S040.md)

# ESP32-4848S040 — wiring and flashing YoRadio

Hardware guide for ESP32-4848S040, the board supported in the public YoRadio LVGL beta: specifications, audio, configuration, ready-to-flash packages, and wiring notes. Interface, themes, and Web UI are described in the [main English README](readme_english.md).

Stable version on `main`: `0.9.434m-r2-lvgl-beta.3.01`. `night_build` sources: `0.9.434m-r2-lvgl-beta.3.10` (the `YOVERSION` string, not a GitHub Release). The packages below are the beta.3.10 night_build snapshot of 2026-12-27.

<p align="center">
  <img src="readme/english/device-front.jpg" alt="ESP32-4848S040 with the YoRadio interface" width="450">
</p>

## Board specifications

| Item | Value |
|---|---|
| MCU | ESP32-S3-WROOM-1-N16R8 (240 MHz, dual core) |
| Flash | 16 MB |
| PSRAM | 8 MB (Octal) |
| Display | ST7701S, RGB Panel, 480×480 |
| Touch | GT911 (I2C) |
| USB / power | USB-C |
| Filesystem | LittleFS |

## What you need

- ESP32-4848S040 board.
- USB-C cable.
- External I2S DAC or amplifier with an I2S input (recommended).
- Wires for the rear connector.
- Powered speakers or an amplifier on the DAC output.
- [PlatformIO](https://platformio.org/) — if you build from source.

## Important audio note

The default YoRadio LVGL configuration for ESP32-4848S040 is designed for an **external I2S DAC** connected to the board’s rear connector. That is the primary working path: the stock output is the I2S bus (`DOUT` / `BCLK` / `LRCK`), and with a matching DAC or amplifier the path works as stereo.

The board’s built-in mono audio path is **not** the default output option. You can enable it with jumpers **R21 / R22 / R23** for an initial check and setup — for example, to confirm that the board works before connecting an external DAC.

The DAC wiring on the board has not changed — the verified photos below are kept as-is.

## Connecting an external DAC

Lines required for an external DAC:

| Signal | GPIO | Purpose |
|---|---|---|
| DATA (DOUT) | 40 | I2S data |
| BCLK | 1 | Bit Clock |
| LRCK / WS (LRC) | 2 | Word Select |
| GND | — | Common ground |
| Power | — | Per DAC requirements |

All three signals are ESP32 outputs in I2S master mode. Connect DOUT to the DAC DIN/DATA input, BCLK to BCK, and LRC to LRCK/WS. The firmware does not use an I2S data input and does not drive MCLK: there is no MCLK macro.

The numbers 40 / 1 / 2 are the rear-connector wiring of this board, not a list of free GPIO. They are the board profile defaults. For different wiring, uncomment and change only `I2S_DOUT`, `I2S_BCLK`, and `I2S_LRC` in `src/myoptions.h`. That is not Custom Wiring. Take the new numbers from your DAC schematic. The build rejects a collision with display or touch pins. It does not range-check GPIO 22–37 or numbers above 48 on these three macros, and it does not prove that a pin is free of USB, BOOT, or SD.

Build the `[env:S3_N16R8]` environment and flash your own `firmware.bin`. A `build_bin/` package does not contain `myoptions.h` edits. After boot, Serial prints `i2s-dout`, `i2s-bclk`, and `i2s-lrc` inside `[HARDWARE CONFIG]`. Those are the values compiled into the firmware. That log does not include a successful reply from the I2S driver.

Layer details: [src/src/platform/README.md](src/src/platform/README.md), [Board Contract](src/src/platform/board/README.md), [Display Contract](src/src/platform/display/README.md), [Touch Contract](src/src/platform/touch/README.md).

Rear connector with the wiring lines:

<p align="center">
  <img src="https://github.com/user-attachments/assets/a40160ec-31af-463c-88bb-d60b51b0e37b" alt="ESP32-4848S040 rear connector" width="450">
</p>

Built-in mono DAC jumpers (R21, R22, R23):

<p align="center">
  <img src="https://github.com/user-attachments/assets/d2fbc24c-9036-4c09-ace8-5323dc4e30fb" alt="ESP32-4848S040 built-in DAC jumpers" width="450">
</p>

Board rear side:

<p align="center">
  <img src="https://github.com/user-attachments/assets/34dd64a3-305e-4486-a07c-fedf7416baa0" alt="ESP32-4848S040 rear side" width="450">
</p>

Confirm the exact electrical details of your board revision against its marking and schematic.

## Preparing the configuration

1. Open `src/myoptions.h`. The build reads this file through `src/src/core/options.h`. There is no separate template to copy.
2. Set `L10N_LANGUAGE`: `RU`, `EN`, `PL`, or `SK`.
3. In PlatformIO select the `[env:S3_N16R8]` environment. It sets the SoC, flash, and PSRAM. The board is selected by `YORADIO_BOARD` in `src/myoptions.h`.
4. Wi-Fi and the station list are configured on first start and through the Web UI / files in `data/`.

Build-from-source details, including the matched ESP-IDF library set, are in the [main English README](readme_english.md#note-on-building-from-source) and in `platformio.ini`.

## Different wiring of the same ST7701 and GT911

Factory display and touch GPIO live in the [board profile](src/src/platform/board/profiles/esp32s3_4848s040/README.md). To move individual lines of the same ST7701 480×480 panel and the same GT911:

1. In `src/myoptions.h` set `YORADIO_CUSTOM_WIRING` to `1`.
2. Uncomment only the `DISP_*` or `TOUCH_*` lines that changed and write your board's GPIO.
3. Do not define `ST7701_*` or `TS_*`. The build stops and names the `DISP_*` or `TOUCH_*` replacement.

Lines you leave commented stay at factory values. Custom Wiring does not change the controller, the 480×480 size, panel timing, or the GT911 address `0x5D`. There is no RESX line: panel reset must stay disconnected. `TOUCH_INT` does not switch touch to interrupt mode; the supported path polls. The build checks the display and touch GPIO range and a GPIO reused among display, touch, and the three I2S pins. It does not prove the wire is correct, and it does not assign a free GPIO.

Serial line `wiring: custom` means the flag is on. `backlight-gpio` is printed too. Individual RGB, SDA, and SCL lines are not printed in that log.

## Ready-to-flash packages

Ready packages for the beta.3 line are in [build_bin/4848S040/](build_bin/4848S040/) for **RU**, **EN**, **PL**, and **SK**. They are builds of the current `night_build` sources; these exact binaries have not been hardware-tested. Exact checksums and the exact source commit for each package are listed in the README inside the corresponding language directory. These packages are not a GitHub Release.

Each language folder contains:

- `bootloader.bin`
- `partitions.bin`
- `boot_app0.bin`
- `firmware.bin`
- `littlefs.bin`

`firmware.bin` and `littlefs.bin` must come from the **same** language folder.
LittleFS holds the Web UI, assets, and AI prompt for that language.

A full flash uses the five-file set; the detailed address map,
Espressif Flash Download Tool settings, and a current screenshot are in
[build_bin/4848S040/README.md](build_bin/4848S040/README.md).

## First start

After power-on YoRadio shows the boot screen and tries to connect to a saved network. If the network is not configured or unavailable, Wi-Fi Setup / Recovery opens: scan, choose a network, enter the password (not asked for an open network), and save. After saving, the device reboots and opens Main.

If Recovery is left idle, the `yoRadioAP` access point comes up (no password). Connect to it and continue setup through the Web UI at the AP IP address.

## YoRadio interface

Descriptions of Main, Info, Visual, Station, Weather, and Settings, as well as Preset Temporary, Screensaver, Deep Sleep / TIMERS, and the Web UI, are in the [main project README](readme_english.md#interface).

## Control notes for ESP32-4848S040

On this board control is touch-only; no encoder is wired.

| Gesture | Action |
|---|---|
| Horizontal swipe | Switch Info / Main / Visual / Station / Weather / Settings |
| Volume slide on Main | Adjust volume |
| Vertical swipe on Station | Page through the station list |
| Downward swipe from the top edge (Info / Main / Visual / Weather) | Open Preset Temporary |
| Short / long press in Preset | Play a station / save the current one to the slot |
| Tap in Screensaver | Exit the screensaver |
| Short BOOT press in Deep Sleep | Wake the device (see section below) |

## Waking from Deep Sleep

Deep Sleep puts the ESP32-S3 into its low-power sleep state. The GT911 touchscreen is not a wake source, but wake through the configurable `WAKE_PIN` is supported; in the stock configuration that is the BOOT button on GPIO0, active LOW.

Default configuration (`src/myoptions.h`):

```cpp
#define WAKE_PIN      0     // stock BOOT button
#define WAKE_LEVEL    LOW   // BOOT shorts GPIO0 to GND
```

The stock **BOOT** button sits on **GPIO0** and shorts it to GND when pressed, so wake works without extra soldering and without an external pull-up — the pull-up is already on the board.

GPIO0 is also used by the RGB panel as factory red line R4 (`DISP_R4` in Custom Wiring). Do not define the name `ST7701_R4`: the build rejects it. So that this share does not block wake, the firmware calls `rtc_gpio_deinit()` at the very start of `setup()` — before configuration and display init — and returns GPIO0 from RTC IO mode to ordinary digital GPIO. The log then shows:

```text
[WAKE] cause=EXT0
[WAKE] pin=0 restored to digital GPIO
```

**Operating sequence:**

1. Enter Deep Sleep: through Settings → TIMERS → DEEP SLEEP (`SLEEP NOW`, see below), or with the `deepsleep` Telnet/Serial command. Wait until the screen and backlight are fully off.
2. Briefly press BOOT and release immediately.
3. The board boots normally.

> **Caution.** Do not press BOOT while the display is active: GPIO0 carries RGB panel data at that time.

> **Caution.** Do not hold BOOT during a hardware Reset — GPIO0 is a boot strapping pin, and holding it LOW through Reset puts the chip into download mode instead of normal boot.

Reset and power reconnect remain fallback startup methods. `WAKE_PIN=255` fully disables GPIO wake (it does not affect the RTC timer below). On ESP32-4848S040 the default is the BOOT button on GPIO0. This text does not name another RTC GPIO as free. `WAKE_PIN` may be 255 or an RTC GPIO 0–21; the active level is LOW or HIGH. The build checks only that range.

Before Deep Sleep the firmware cleanly stops playback, saves state, turns off the display, and only then puts the ESP32-S3 to sleep.

### TIMERS page and relative wake

The general description of Radio and Deep Sleep timers is in the [main English README](readme_english.md#timers). Below are the points that matter specifically for ESP32-4848S040.

In Settings → TIMERS → `DEEP SLEEP`:

- `DEEP SLEEP AFTER` sets the delay before entering deep sleep;
- `WAKE AFTER SLEEP` is the RTC interval that starts counting only after actual sleep entry;
- Sleep 5 MIN + Wake 3 MIN means: after 5 minutes the board sleeps, then wakes roughly 3 minutes later;
- if Sleep is off and Wake is on, the UI shows `WAKE AFTER NEXT SLEEP`: no countdown is running yet; the preset applies to the next `SLEEP NOW` or `deepsleep` command;
- BOOT and the RTC timer may be enabled together — the first source wins;
- absolute `HH:MM` scheduling is not implemented;
- if the local clock is not synchronized yet (`CLOCK NOT SYNCED`), relative timers still keep running.

For normal use the commands below are not required; they are for optional Telnet/Serial control.

| Telnet / Serial command | Action |
|---|---|
| `sleeptimer N` / `sleeptimer 0` | Set / cancel Radio Stop after `N` minutes; the UI preset is unchanged |
| `playtimer N` / `playtimer 0` | Set / cancel Radio Start after `N` minutes |
| `deepsleep` | Immediate Deep Sleep with the saved `WAKE AFTER SLEEP` |
| `deepsleep N` / `deepsleep 0` | Set / cancel Deep Sleep after `N` minutes |
| `sleep N` | Compatibility with the old CLI: immediate Deep Sleep with a one-shot wake after `N` minutes |
| `sleep N M` | Compatibility with the old CLI: Deep Sleep after `M` minutes and a one-shot wake after `N` minutes from entry |

The commands work over Serial and Telnet. The valid range is 0…1499 minutes where applicable. A one-shot wake interval from the legacy `sleep` command does not overwrite the saved `WAKE AFTER SLEEP` preset.

## GPIO reference table

Factory wiring of ESP32-4848S040. The full display and touch map is in the [board profile](src/src/platform/board/profiles/esp32s3_4848s040/README.md). Live DAC and wake pins are macros in `src/myoptions.h`.

| Purpose | GPIO |
|---|---|
| Display: CS / SCK / SDA (SWSPI) | 39 / 48 / 47 |
| Display: DE / VSYNC / HSYNC / PCLK | 18 / 17 / 16 / 21 |
| Display: data R0–R4, G0–G5, B0–B4 | 16-bit RGB bus; factory numbers are in the [board profile](src/src/platform/board/profiles/esp32s3_4848s040/README.md) |
| Backlight (PWM) | 38 |
| Touch GT911: SDA / SCL | 19 / 45 |
| I2S: DATA / BCLK / LRCK | 40 / 1 / 2 |
| BOOT button / Deep Sleep wake (`WAKE_PIN`, active LOW) | 0 — shared with factory line R4 |
| Physical MUTE button (`BTN_MUTE`, optional) | 255 — unused by default |
| Amplifier MUTE/enable output (`MUTE_PIN`, optional) | 255 — unused by default |

In the current sources SD is switched by `YORADIO_SD_ENABLE` in `src/myoptions.h` and by the Board Profile slot. The ordinary environment is `[env:S3_N16R8]`. `YORADIO_STORAGE_OWNER_ENABLED` is an internal build flag. Do not use `USE_SD`, `SDC_CS`, or the legacy SDManager. The lines are DAT0 41, CS 42, CMD/SDA 47, and CLK/SCK 48. GPIO 47/48 are taken for the 400 kHz entry, released before Type9, and taken again for the 20 MHz runtime mount. Details are in the [Storage Contract](src/src/platform/storage/README.md). The updated `build_bin/` packages on this branch include this path.

**MUTE.** `BTN_MUTE` is an optional physical button to GND with an internal pull-up. `MUTE_PIN` is an independent optional GPIO output for mute/enable of an external amplifier (not the same signal as the button). Both lines are disabled by default (`255`) on ESP32-4848S040. If the amplifier needs a hardware mute/enable line, set the GPIO in `src/myoptions.h`. The build does not check whether that GPIO collides with the display, touch, I2S, USB, BOOT, or SD. Compare the number with the profile map and your schematic. This text does not assign a free GPIO.

## Closing

- Main project README → [readme_english.md](readme_english.md).
- Questions and bugs → [Issues](https://github.com/Witaliy76/Yoradio_lvgl/issues).
- Adaptation author: [Witaliy76](https://github.com/Witaliy76).
- License: GNU General Public License v3 or later — [LICENSE](LICENSE).
