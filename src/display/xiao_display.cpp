#ifdef TE_XIAO_IPS
#include "display/xiao_display.h"
#include <Adafruit_SSD1306.h>
#include "display/xiao_panel.h"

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
  // A 128x32 frame scales to 240x60, centered on the 240x135 panel.
  uint16_t row[240];
  for (int y = 0; y < 60; ++y) {
    for (int x = 0; x < 240; ++x) {
      row[x] = getRawPixel(x * 128 / 240, y * 32 / 60) ? 0xffff : 0x0000;
    }
    xiaoPanelPushRow(37 + y, row);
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
