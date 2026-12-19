#include "Config.h"
#include <Arduino.h>
#include <driver/gpio.h>
#include <esp_sleep.h>

#include "DisplayMgr.h"
#include "InputMgr.h"
#include "AppMgr.h"
#include "BatteryMgr.h"
#include "FontMgr.h"
#include "SoundMgr.h"
#include "Book32FS.h"
#include "../lib/Apps/AppReader/AppReader.h"

void setup() {
#if !BOOK32_HAS_TOUCH
    // Release GPIO holds left by deep sleep and avoid treating the wake press
    // as a new KEY3 action.
    {
        const bool wokeFromButton = esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_EXT0;
        gpio_deep_sleep_hold_dis();
#ifdef PIN_VBAT_SWITCH
        gpio_hold_dis(static_cast<gpio_num_t>(PIN_VBAT_SWITCH));
#endif
        gpio_hold_dis(static_cast<gpio_num_t>(EPD_CS));
        gpio_hold_dis(static_cast<gpio_num_t>(EPD_RST));
#if BOOK32_HAS_SD
        gpio_hold_dis(static_cast<gpio_num_t>(SD_CS));
#endif
        if (wokeFromButton) {
            pinMode(PIN_BUTTON, INPUT_PULLUP);
            while (digitalRead(PIN_BUTTON) == LOW) delay(20);
            delay(50);
        }
    }
#endif

    Serial.begin(115200);
    delay(250);
    Serial.println();
    Serial.println("Book32 eReader starting");
    Serial.printf("Build: %s %s\n", __DATE__, __TIME__);

    DisplayMgr& displayMgr = DisplayMgr::getInstance();
    displayMgr.init();
    // displayMgr.showBootScreen(20, "Book32 eReader");
    // The panel and microSD share SPI clock/MOSI. Finish the asynchronous
    // boot-screen transfer before mounting/reading the SD card.
    displayMgr.finishBootScreen();

    const bool storageOK = mountBook32Storage();
    if (!storageOK) Serial.println("WARNING: book storage unavailable");

    SoundMgr::getInstance().init();
    FontMgr::getInstance().init();
    displayMgr.loadDisplaySettings();

    BatteryMgr::getInstance().init();
    InputMgr::getInstance().init();

    AppMgr& appMgr = AppMgr::getInstance();
    AppReader* reader = new AppReader();
    appMgr.registerApp(reader);
    appMgr.setHome(0);
    BatteryMgr::getInstance().setSleepCoverRenderer(AppReader::drawSleepCover);

    appMgr.switchTo(0);

    Serial.println("Book32 eReader ready");
}

void loop() {
    InputMgr::getInstance().update();
    AppMgr::getInstance().update();
    AppMgr::getInstance().draw();
    BatteryMgr::getInstance().update();
    BatteryMgr::getInstance().drawStatusIndicator();
    DisplayMgr::getInstance().update();
    if (BatteryMgr::getInstance().cpuReduced()) vTaskDelay(pdMS_TO_TICKS(10));
}
