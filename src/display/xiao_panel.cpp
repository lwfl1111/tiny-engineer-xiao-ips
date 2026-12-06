#ifdef TE_XIAO_IPS
#include <Seeed_GFX.h>
#include "board/boards/XIAO_LCD_Board.h"
#include "driver/tft/Driver_ST7789.h"
#include "panel/Panel_TFT.h"
#include "display/xiao_panel.h"

namespace {
Seeed_GFX panel;
}

bool xiaoPanelBegin() {
  if (!panel.begin<Board_XIAO_1inch14_LCD<13, 12>, Config_Seeed_1inch14_LCD_ST7789>()) {
    return false;
  }
  panel.setRotation(1);
  panel.fillScreen(TFT_BLACK);
  return true;
}

void xiaoPanelPushRow(int y, uint16_t* pixels) {
  panel.pushImage(0, y, 240, 1, pixels);
}
#endif
