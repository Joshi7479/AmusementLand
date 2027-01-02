#pragma once
#include "world.h"

enum class BuildMode { None, Path, Ride, Shop, Entry, ATM };

struct BuildState {
    BuildMode mode = BuildMode::None;
    RideType selected = RideType::Small;
};

extern bool changingColor;
extern bool oldFps;
extern bool moving;

void handleColorInput(World& world);

Vector2 snapToTile(Vector2 pos);

void updateBuilding(World& world, BuildState& build);