#pragma once
#include "raylib.h"

constexpr float WORLD_WIDTH  = 3840.0f;  
constexpr float WORLD_HEIGHT = 2160.0f;

extern Camera2D camera;

void resetCamera();
void updateCamera(float dt);
Vector2 getMouseWorldPos();