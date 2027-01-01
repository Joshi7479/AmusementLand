#pragma once
#include <optional>
#include <string>

std::optional<std::string> runMenu();
void runNewParkMenu();
void runPauseMenu();
inline int biome = 1;
extern bool pauseMenu;
extern bool resume;
extern bool back;
extern bool allowEscape;
extern bool sandbox;