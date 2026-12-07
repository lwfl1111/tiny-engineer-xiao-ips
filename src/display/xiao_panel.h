#pragma once
#include <stdint.h>

bool xiaoPanelBegin();
void xiaoPanelPushRow(int y, uint16_t* pixels);
void xiaoPanelDrawRobot(const char* state, const char* linkMode, uint32_t now);
