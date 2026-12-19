#include "HomeFooter.h"
#include "../Book32_Core/BatteryMgr.h"
#include "../Book32_Core/FontMgr.h"
#include "../../include/Config.h"

namespace HomeFooter {

void drawBattery(Book32Display& display, int x, int baseline) {
    const BatteryStatus bat = BatteryMgr::getInstance().getStatus();
    const int filled = constrain((bat.percentage + 24) / 25, 0, 4);
    for (int bar = 0; bar < 4; ++bar) {
        const int bx = x + bar * 8;
        if (bar < filled) display.fillRect(bx, baseline - 17, 5, 17, GxEPD_BLACK);
        else display.drawRect(bx, baseline - 17, 5, 17, GxEPD_BLACK);
    }
    char text[8];
    snprintf(text, sizeof(text), "%d%%", bat.percentage);
    FontMgr::getInstance().drawText(display, text, x + 40, baseline, FONT_SIZE_BODY, GxEPD_BLACK);
}

void drawBatteryRight(Book32Display& display, int rightX, int baseline) {
    const BatteryStatus bat = BatteryMgr::getInstance().getStatus();
    char text[8];
    snprintf(text, sizeof(text), "%d%%", bat.percentage);
    const int textW = FontMgr::getInstance().getTextWidth(text, FONT_SIZE_BODY);
    drawBattery(display, rightX - 40 - textW, baseline);
}

void draw(Book32Display& display, bool details) {
    const int screenW = display.width();
    const int bottomY = display.height() - 10;
    drawBattery(display, MARGIN, bottomY);
    if (details) {
        FontMgr::getInstance().drawTextRight(display, "Book32 eReader", screenW - MARGIN,
                                             bottomY, FONT_SIZE_BODY, GxEPD_BLACK);
    }
}

} // namespace HomeFooter
