#pragma once
#include "DisplayMgr.h"

// Compact footer shared by the reader bookshelf and sleep/status surfaces.
// Shows battery status at left and the Book32 eReader label at right.
namespace HomeFooter {
constexpr int MARGIN = 22;
constexpr int HEIGHT = 62;  // from the upper line's tallest letter to the bottom
void draw(Book32Display& display, bool details);
// A compact battery: four upright bars, one filled per quarter of charge,
// with the percentage to their right. `baseline` is the text's baseline.
void drawBattery(Book32Display& display, int x, int baseline);
// The same battery, its right edge at `rightX` (top right of the screen).
void drawBatteryRight(Book32Display& display, int rightX, int baseline);
}
