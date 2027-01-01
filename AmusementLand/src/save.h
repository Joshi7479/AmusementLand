#pragma once
#include <string>
#include "world.h"

inline constexpr const char* LAST_PARK_FILE = "lastpark.amusetting";

void rememberPark(const std::string& name);
void saveGame(const World& world, const std::string& name);
void loadGame(World& world, const std::string& name);
inline bool newPark = false;