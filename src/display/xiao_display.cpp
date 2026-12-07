#ifdef TE_XIAO_IPS
#include "display/xiao_display.h"
#include <Adafruit_SSD1306.h>
#include "display/xiao_panel.h"
#include "display/eyes.h"
#include "animation.h"
#include "settings/settings.h"

XiaoDisplay::XiaoDisplay() : GFXcanvas1(128, 32) {}

bool XiaoDisplay::begin() {
  if (getBuffer() == nullptr ||
      !xiaoPanelBegin()) {
    return false;
  }
  return true;
}

void XiaoDisplay::clearDisplay() {
  fillScreen(0);
}

void XiaoDisplay::display() {
  if (eyesActive()) {
    xiaoPanelDrawRobot(animationName(getAnimation()), settingsLinkMode(), millis());
    return;
  }
  // Keep the original status and setup messages legible in portrait mode.
  uint16_t row[128];
  for (int y = 0; y < 32; ++y) {
    for (int x = 0; x < 128; ++x) {
      row[x] = getRawPixel(x, y) ? 0xffff : 0x0000;
    }
    xiaoPanelPushRow(104 + y, row);
  }
}

void XiaoDisplay::ssd1306_command(uint8_t command) {
  if (command == SSD1306_DISPLAYOFF) {
    analogWrite(12, 0);
  } else if (command == SSD1306_DISPLAYON) {
    analogWrite(12, 255);
  }
}
#endif
