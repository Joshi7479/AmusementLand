#include "camera.h"

#include <algorithm>
#include <cmath>

#include "build.h"

Camera2D camera{{0, 0}, {0, 0}, 0.0f, 1.0f};

namespace {
    Vector2 position{0, 0};
}

void resetCamera() {
    position = {0, 0};
    camera.target = position;
}

void updateCamera(float dt) {
    if (!moving) return;
    const float speed = IsKeyDown(KEY_LEFT_SHIFT) ? 1200.0f : 600.0f;

    if (IsKeyDown(KEY_LEFT_SHIFT)) return;
    if (IsKeyDown(KEY_A))  position.x -= speed * dt;
    if (IsKeyDown(KEY_D)) position.x += speed * dt;
    if (IsKeyDown(KEY_W))    position.y -= speed * dt;
    if (IsKeyDown(KEY_S))  position.y += speed * dt;

    const float maxX = std::max(0.0f, WORLD_WIDTH - GetScreenWidth());
    const float maxY = std::max(0.0f, WORLD_HEIGHT - GetScreenHeight());
    position.x = std::clamp(position.x, 0.0f, maxX);
    position.y = std::clamp(position.y, 0.0f, maxY);

    camera.target = {std::round(position.x), std::round(position.y)};
}

Vector2 getMouseWorldPos() {
    return GetScreenToWorld2D(GetMousePosition(), camera);
}