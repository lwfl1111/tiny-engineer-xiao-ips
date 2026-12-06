#pragma once

#include <Adafruit_GFX.h>

// Keeps the original 128x32 drawing surface used by the eye renderer.
class XiaoDisplay : public GFXcanvas1 {
 public:
  XiaoDisplay();
  bool begin();
  void clearDisplay();
  void display();
  void ssd1306_command(uint8_t command);

};
