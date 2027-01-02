#pragma once
#include <string>
#include "world.h"

void drawGame(const World& world, const std::string& parkName);

extern int totalTicks;
extern int dayCycle;
extern bool showingSummary;
extern int guestCount;
extern bool showFPS;
extern bool maxFPS;
extern bool isFirstRun;
void clearGuestsOnNewDay(World& world);