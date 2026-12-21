#ifdef TE_XIAO_IPS
#include <Arduino.h>
#include <Seeed_GFX.h>
#include <cstring>
#include "board/boards/XIAO_LCD_Board.h"
#include "driver/tft/Driver_ST7789.h"
#include "panel/Panel_TFT.h"
#include "display/xiao_panel.h"
#include "display/xiao_robot_asset.h"

namespace {
struct XiaoPanelConfig : Config_Seeed_1inch14_LCD_ST7789 {
  // The XIAO 1.14-inch panel displays red and blue swapped with RGB order.
  static constexpr uint8_t rgbOrder = TFT_MAD_BGR;
};

Seeed_GFX panel;
Seeed_Sprite canvas;
constexpr uint16_t kBackground = 0x0000;
constexpr uint16_t kCyan = 0x07ff;
constexpr uint16_t kBlue = 0x041b;
constexpr uint16_t kGreen = 0x07e8;
constexpr uint16_t kAmber = 0xffc0;
constexpr uint16_t kRed = 0xf984;
char lastState[24] = {};
uint32_t lastFrame = 0;

const char* stateLabel(const char* state) {
  if (strcmp(state, "reading") == 0) return "READING";
  if (strcmp(state, "thinking") == 0) return "THINKING";
  if (strcmp(state, "typing") == 0) return "CODING";
  if (strcmp(state, "ring") == 0) return "DONE!";
  if (strcmp(state, "error") == 0 || strcmp(state, "abort") == 0 ||
      strcmp(state, "dead") == 0) return "ERROR!";
  if (strcmp(state, "sleep") == 0) return "SLEEP";
  if (strcmp(state, "waiting") == 0) return "WAITING";
  if (strcmp(state, "talking") == 0) return "TALKING";
  return "READY";
}

uint16_t stateColor(const char* label) {
  if (strcmp(label, "ERROR!") == 0) return kRed;
  if (strcmp(label, "DONE!") == 0) return kGreen;
  return kCyan;
}

void drawStateDetails(const char* label, uint32_t now) {
  if (strcmp(label, "READING") == 0) {
    canvas.fillRect(43, 160, 49, 20, kAmber);
    canvas.drawRect(43, 160, 49, 20, 0xffff);
    canvas.drawLine(67, 161, 67, 179, 0x7be0);
    canvas.drawFastHLine(47, 165, 16, 0x0000);
    canvas.drawFastHLine(71, 165, 16, 0x0000);
  } else if (strcmp(label, "CODING") == 0) {
    canvas.fillRoundRect(29, 162, 77, 17, 3, kBlue);
    canvas.drawRoundRect(29, 162, 77, 17, 3, kCyan);
    for (int x = 35; x < 100; x += 9) {
      canvas.fillRect(x, 166 + ((now / 220 + x / 9) % 2), 5, 3, 0xffff);
      canvas.fillRect(x, 172, 5, 2, kCyan);
    }
  } else if (strcmp(label, "THINKING") == 0) {
    canvas.drawCircle(109, 70, 8, kCyan);
    canvas.drawCircle(100, 82, 3, kCyan);
    canvas.drawCircle(95, 89, 1, kCyan);
    canvas.drawString("?", 106, 65);
  } else if (strcmp(label, "DONE!") == 0) {
    canvas.drawString("*", 13, 73);
    canvas.drawString("*", 111, 81);
    canvas.drawString("+", 24, 96);
    canvas.drawString("+", 106, 104);
  } else if (strcmp(label, "ERROR!") == 0) {
    canvas.drawLine(53, 110, 61, 118, kRed);
    canvas.drawLine(61, 110, 53, 118, kRed);
    canvas.drawLine(74, 110, 82, 118, kRed);
    canvas.drawLine(82, 110, 74, 118, kRed);
    canvas.drawString("!", 110, 78);
  } else if (strcmp(label, "SLEEP") == 0 || strcmp(label, "READY") == 0) {
    if ((now / 4000) % 2 == 1) canvas.drawString("z", 108, 80);
  }
}
}

bool xiaoPanelBegin() {
  if (!panel.begin<Board_XIAO_1inch14_LCD<13, 12>, XiaoPanelConfig>()) {
    return false;
  }
  panel.setRotation(0);
  if (!canvas.createSprite(&panel, 135, 240)) return false;
  panel.startWrite();
  panel.fillScreen(kBackground);
  panel.endWrite();
  return true;
}

void xiaoPanelPushRow(int y, uint16_t* pixels) {
  panel.startWrite();
  panel.pushImage(3, y, 128, 1, pixels);
  panel.endWrite();
}

void xiaoPanelDrawRobot(const char* state, const char* linkMode, uint32_t now) {
  const bool stateChanged = strcmp(lastState, state) != 0;
  if (!stateChanged && now - lastFrame < 500) return;
  if (stateChanged) {
    strlcpy(lastState, state, sizeof(lastState));
  }
  lastFrame = now;
  canvas.fillSprite(kBackground);
  const char* label = stateLabel(state);
  const uint16_t color = stateColor(label);
  canvas.setTextSize(2);
  canvas.setTextColor(color, kBackground);
  canvas.fillRect(0, 0, 135, 40, kBackground);
  canvas.drawString(label, 8, 12);
  canvas.drawFastHLine(8, 38, 119, kBlue);
  canvas.fillRect(10, 45, 115, 142, kBackground);
  const int bob = (strcmp(label, "CODING") == 0 || strcmp(label, "DONE!") == 0)
      ? (now / 280) % 2 : 0;
  canvas.pushImage(19, 65 + bob, 96, 96, kXiaoRobotPixels);
  canvas.setTextSize(2);
  canvas.setTextColor(color, kBackground);
  drawStateDetails(label, now);
  if (strcmp(label, "READY") == 0 && (now % 4500) < 500) {
    canvas.fillRect(51, 106, 35, 10, kBackground);
    canvas.drawFastHLine(53, 114, 10, kCyan);
    canvas.drawFastHLine(73, 114, 10, kCyan);
  }
  canvas.fillRoundRect(9, 198, 117, 27, 8, 0x0846);
  canvas.drawRoundRect(9, 198, 117, 27, 8, kBlue);
  canvas.fillCircle(22, 211, 3, kGreen);
  canvas.setTextSize(1);
  canvas.setTextColor(0xffff, 0x0846);
  canvas.drawString(strcmp(linkMode, "usb") == 0 ? "USB MODE" : "WIFI MODE", 33, 207);
  panel.startWrite();
  if (stateChanged) {
    canvas.pushSprite(0, 0);
  } else if (strcmp(label, "CODING") == 0) {
    canvas.pushSprite(29, 160, 29, 160, 77, 20);
  } else if (strcmp(label, "THINKING") == 0) {
    canvas.pushSprite(90, 60, 90, 60, 35, 37);
  } else if (strcmp(label, "READY") == 0) {
    canvas.pushSprite(50, 105, 50, 105, 38, 13);
  }
  panel.endWrite();
}
#endif
