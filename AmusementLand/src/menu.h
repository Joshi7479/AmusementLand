#pragma once
#include <optional>
#include <string>

#include "raylib.h"

std::optional<std::string> runMenu();
void runNewParkMenu();
void runPauseMenu();
void openFileManager();
inline int biome = 1;
extern bool pauseMenu;
extern bool resume;
extern bool back;
extern bool allowEscape;
extern bool sandbox;
extern bool close;
extern Texture2D menuBackground;