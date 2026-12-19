# Book32 eReader — TRMNL OG

A stripped-down, offline EPUB reader for the **Seeed Studio TRMNL 7.5-inch OG DIY Kit** (XIAO ESP32-S3 Plus, 800 × 480 e-paper display).

This version uses the original Book32 EPUB reader, bookshelf, cover thumbnails, reading-position persistence, font renderer and battery/sleep handling. The main menu, Todo, Klipper, Inkade/game code, web server, Wi-Fi, Bluetooth, OTA updates and other board configurations have been removed.

## Features

- Bookshelf is the home screen and scans `.epub` files from the **root of the microSD card** on startup.
- Selectable settings gear at the **top-left** of the bookshelf.
- Settings for English/Dutch, landscape/landscape 180° rotation, Open Sans/FreeSans, font size and sleep timeout.
- Language changes immediately. Edit Dutch labels in `lib/Apps/AppReader/ReaderLanguage.h`.
- Bookmarks/reading progress are saved on the SD card.
- Internal LittleFS remains as a fallback if no SD card is detected.
- Landscape display only (0° and 180°).

## Hardware and microSD wiring

The display and SD adapter share the SPI bus clock and MOSI lines. The adapter needs its own chip-select and a real MISO connection. **Do not connect SD CS to the display CS.**

| TRMNL / XIAO signal | SD adapter |
|---|---|
| D8 / GPIO7 / SCK | SCK |
| D10 / GPIO9 / MOSI | MOSI |
| D9 / GPIO8 / MISO | MISO |
| D12 / GPIO39 (Plus) | CS |
| 3V3 | VCC (only if the adapter supports 3.3 V supply) |
| GND | GND |

Display SPI remains SCK GPIO7, MOSI GPIO9, CS GPIO44. Its MISO is unused. The firmware configures the SD adapter's CS as GPIO39 (XIAO ESP32-S3 Plus D12) and the SD MISO as GPIO8.

**Important electrical notes**

- Use 3.3 V logic. Do not feed 5 V logic signals from an SD adapter into the XIAO.
- Check the adapter's supply requirements before connecting VCC. Some breakout boards have a regulator and accept 5 V on VCC; others are 3.3 V-only. The GPIO signals must remain 3.3 V-compatible.
- On the XIAO ESP32-S3 Plus, D12 maps to GPIO39 and is shared with the external JTAG MTCK function. That is suitable as a GPIO chip-select when you are not using an external JTAG debugger. Do not confuse this with the standard/Sense XIAO mapping: GPIO41 is D14/PDM_DATA on the Plus. The XIAO Plus pinout and pin-conflict tables document this distinction.
- Keep GPIO39/CS separate from GPIO44/display-CS. The firmware contains a compile-time guard against assigning them the same pin.
- Seeed's [XIAO ESP32-S3 series pin map](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/) lists D8/GPIO7 as SCK, D9/GPIO8 as MISO, D10/GPIO9 as MOSI and the Plus-specific D12/GPIO39 mapping.

Format the card as **FAT32**. Put EPUB files directly in the card's root; there is no required `ebooks` directory:

```text
SD card/
  The Hobbit.epub
  Dune.epub
  De Avonden.epub
```

Book32 creates hidden/cache and settings files (for example `/.covers`, `/reader_config.json`, `/reader_progress.json` and `/sleep_config.json`) on the same card. Leave those files in place.

## Button controls

| Button | In bookshelf/settings | While reading |
|---|---|---|
| KEY1 | Previous item / setting | Previous page |
| KEY2 | Return to bookshelf | Return to bookshelf |
| KEY3 short click | Next item / setting | Next page |
| KEY3 hold (250 ms or longer) | Select / change setting | Return to bookshelf |

On the bookshelf, KEY1 wraps from the settings gear to the last book; KEY3 moves from the gear to the first book. The settings gear is the initial focus after boot. In Settings, KEY1/KEY3 move between rows, hold KEY3 activates the selected row, and KEY2 returns to the bookshelf.

## Settings

- **Language:** English / Nederlands. Edit the strings in `ReaderLanguage.h`.
- **Orientation:** Landscape or Landscape 180°. Portrait rotation is disabled.
- **Font family:** Open Sans or FreeSans.
- **Font size:** cycles through the supported reader sizes.
- **Sleep timeout:** Off, 1, 5, 10, 15, 30 or 60 minutes.

Settings and reading progress are saved to the microSD card. The rotation is also mirrored into ESP32 Preferences so the screen starts in the selected orientation.

## Build and upload in VS Code / PlatformIO

1. Open this folder (the folder containing `platformio.ini`) in VS Code with the PlatformIO extension.
2. Allow PlatformIO to install the dependencies in `platformio.ini`.
3. Connect the TRMNL OG over USB.
4. Select the `seeed_xiao_esp32s3` environment.
5. Run **PlatformIO: Build**, then **PlatformIO: Upload**.

The build is intentionally restricted to one PlatformIO environment: `seeed_xiao_esp32s3`. The partition table `partitions_16MB.csv` is retained from the TRMNL/Book32 target and allocates an internal `ebooks` partition for fallback storage.

## Notes

- The adapter's GPIO39 (XIAO ESP32-S3 Plus D12) CS connection is the hardware-specific assumption in this build. If you connect CS to a different free GPIO, change `SD_CS` in `include/Config.h`.
- The display and SD card share SPI. The startup code finishes the display boot-screen transfer before mounting the card to avoid overlapping SPI operations.
- This project was prepared from the original Book32 ZIP and statically reviewed in this environment. PlatformIO itself was not available here, so no successful compile/upload is claimed.
