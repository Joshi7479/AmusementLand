#include <optional>
#include <string>

#include "raylib.h"
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "build.h"
#include "guests.h"
#include "menu.h"
#include "render.h"
#include "rides.h"
#include "save.h"
#include "world.h"

static void moveToMouseMonitor() {
    double x = 0.0;
    double y = 0.0;
    glfwGetCursorPos(glfwGetCurrentContext(), &x, &y);

    const Vector2 window = GetWindowPosition();
    const float mouseX = window.x + static_cast<float>(x);
    const float mouseY = window.y + static_cast<float>(y);

    for (int i = 0; i < GetMonitorCount(); i++) {
        const Vector2 pos = GetMonitorPosition(i);
        const int width = GetMonitorWidth(i);
        const int height = GetMonitorHeight(i);
        if (!CheckCollisionPointRec({mouseX, mouseY}, {pos.x, pos.y, (float)width, (float)height})) continue;

        SetWindowPosition((int)pos.x + (width - GetScreenWidth()) / 2,
                          (int)pos.y + (height - GetScreenHeight()) / 2);

        BeginDrawing();
        EndDrawing();
        return;
    }
}

int main() {
    InitWindow(1280, 720, "AmusementLand");
    SetExitKey(KEY_NULL); 
    moveToMouseMonitor();
    ToggleBorderlessWindowed();
    SetTargetFPS(60);

    while (const std::optional<std::string> name = runMenu()) {
        World world;
        BuildState build;
        loadGame(world, *name);

        bool backToMenu = false;
        while (!backToMenu && !WindowShouldClose()) {
            const float dt = GetFrameTime();
            const float simDt = dt * world.gamespeed;

            backToMenu = IsKeyPressed(KEY_ESCAPE) && build.mode == BuildMode::None;

            updateBuilding(world, build);

            if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_S)) {
                saveGame(world, *name);
                world.note = "Saved!";
            }

            spawnGuests(world, simDt);
            world.updateAlarm(dt);
            updateRides(world, simDt, build.mode == BuildMode::None);
            updateGuests(world, simDt);
            handleColorInput(world);
            drawGame(world, *name);
        }

        saveGame(world, *name);
        if (!backToMenu) break;
    }

    CloseWindow();
}