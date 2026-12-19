#pragma once

// Book32 eReader-only build for the Seeed Studio TRMNL 7.5" OG DIY Kit.
// This firmware intentionally targets one board only.
#define SYSTEM_VERSION "1.5.1-reader"
#define DEVICE_NAME "Book32 eReader"

#define SLEEP_TIMEOUT_DEFAULT_MINUTES 10
#define SLEEP_CONFIG_VERSION 4
#define SLEEP_MESSAGE_DEFAULT "Press a button to wake up"

// The TRMNL panel is natively 800 x 480 (landscape). The reader UI runs in
// portrait: 480 x 800 (display rotation 1 or 3).
// To go back to landscape: SCREEN 800x480, BOOK32_LANDSCAPE_UI 1,
// BOOK32_UI_WIDTH/HEIGHT 800/480 and rotation 0/2 in DisplayMgr.cpp.
#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 800
#define PANEL_WIDTH 800
#define PANEL_HEIGHT 480
#define BOOK32_LANDSCAPE_UI 0

#define FONT_SIZE_DEFAULT 28
#define READER_FULL_REFRESH_INTERVAL_DEFAULT 15
#define READER_FONT_SIZE_DEFAULT 9
#define READER_FONT_FAMILY_DEFAULT "openSans"

// Seeed XIAO ESP32-S3 Plus / TRMNL OG board.
#define PIN_BAT_VOLT 1
#define PIN_VBAT_SWITCH 6
#define VBAT_SWITCH_LEVEL HIGH

// Front buttons: KEY1 previous, KEY2 home/back, KEY3 next/hold-select.
#define PIN_BUTTON 5
#define PIN_BUTTON_PREV 2
#define PIN_BUTTON_HOME 3

// 7.5-inch e-paper display SPI pins.
#define EPD_SCK 7
#define EPD_MOSI 9
#define EPD_MISO -1       // Display is write-only; shared SPI bus MISO is SD_MISO.
#define EPD_CS 44
#define EPD_DC 10
#define EPD_RST 38
#define EPD_BUSY 4

// External SPI microSD adapter. SCK and MOSI are shared with the display.
// Connect adapter MISO to XIAO D9 / GPIO8, and CS to the exposed D12 / GPIO39 (Plus version).
// Keep SD_CS separate from EPD_CS; they must never be tied together.
#define SD_SCK 7
#define SD_MOSI 9
#define SD_MISO 8
#define SD_CS 39

#if SD_CS == EPD_CS
#error "The SD card and e-paper display require separate chip-select GPIOs."
#endif
#if SD_MISO < 0
#error "The SPI microSD adapter requires a connected MISO pin."
#endif

#define BOOK32_HAS_TOUCH 0
#define BOOK32_HAS_SD 1
#define BOOK32_HAS_BUZZER 0
#define BOOK32_HAS_GAMEPAD 0
#define BOOK32_HAS_INKBOY 0
#define BOOK32_HAS_MULTITOUCH 0
// Page books (CBZ files; PDFs converted to CBZ on the PC) are shown from the
// SD card and driven with the buttons: KEY3/KEY1 turn the page, a long press
// on KEY3 zooms in and out.
#define BOOK32_HAS_PAGE_BOOKS BOOK32_HAS_SD
#define BOOK32_HAS_LIVE_VIEW 0
#define INKADE_INKBOY_VIDEO 0
#define INKADE_VIDEO_SCAN 0
#define BOOK32_HAS_PAGE_FLIP 0
#define BOOK32_IDLE_ALL_APPS 0
#define BOOK32_HAS_SPEAKER 0
#define BOOK32_PARALLEL_EPD 0

#define CPU_FULL_SPEED_MHZ 240
#define BOOK32_UI_WIDTH 480
#define BOOK32_UI_HEIGHT 800
#define BOOK32_UI_SCALE_PCT 100

#define BOOK32_VERBOSE_BOOT_LOG 0

// Battery calibration for the TRMNL OG board's ADC divider.
#define BATTERY_VOLTAGE_CALIBRATION 1.075f
#define BATTERY_EMPTY_VOLTAGE 3.00f
#define BATTERY_FULL_VOLTAGE 4.20f
