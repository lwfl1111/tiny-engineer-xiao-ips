#pragma once

#include <Adafruit_SSD1306.h>

#ifdef TE_XIAO_IPS
#include "display/xiao_display.h"
extern XiaoDisplay display;
#else
extern Adafruit_SSD1306 display;
#endif
