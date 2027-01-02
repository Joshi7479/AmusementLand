#include <optional>
#include <string>

#include "raylib.h"
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <fstream>

#include "build.h"
#include "camera.h"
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
        if (!CheckCollisionPointRec({mouseX, mouseY}, {pos.x, pos.y, float (width), (float)height})) continue;

        SetWindowPosition((int)pos.x + (width - GetScreenWidth()) / 2,
                          (int)pos.y + (height - GetScreenHeight()) / 2);

        BeginDrawing();
        EndDrawing();
        return;
    }
}

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 720, "AmusementLand");
    SetExitKey(KEY_NULL); 
    moveToMouseMonitor();
    ToggleBorderlessWindowed();
    std::ifstream fpsIn("fps.amusetting");
    menuBackground = LoadTexture(TextFormat("%sbackground.png", GetApplicationDirectory()));
    if (fpsIn) fpsIn >> maxFPS;
    else isFirstRun = true;
    oldFps = maxFPS;
    SetTargetFPS(maxFPS ? 120 : 60);

    while (const std::optional<std::string> name = runMenu()) {
        World world;
        BuildState build;
        loadGame(world, *name);
        resetCamera();
        bool backToMenu = false;
        static int oldSpeed = 1;
        while (!backToMenu && !WindowShouldClose() && !close) {
            const float dt = GetFrameTime();
            const float simDt = dt * float(world.gameSpeed);

            backToMenu = IsKeyPressed(KEY_ESCAPE) && build.mode == BuildMode::None && IsKeyPressed(KEY_LEFT_SHIFT);

            const bool esc = IsKeyPressed(KEY_ESCAPE);
            if (esc && IsKeyDown(KEY_LEFT_SHIFT)) close = true;
            if (IsKeyReleased(KEY_F11)) ToggleBorderlessWindowed();
            pauseMenu = esc && !close;

            if (newPark) {
                runNewParkMenu();
            } else {
                world.biome = biome;
                world.sandbox = sandbox;
            }

            if (pauseMenu) {
                oldSpeed = world.gameSpeed;
                world.gameSpeed = 0;
                runPauseMenu();
            }

            if (resume) {
                world.gameSpeed = oldSpeed;
                resume = false;
            }

            if (back) {
                back = false;
                world.gameSpeed = oldSpeed;
                backToMenu = true;
            }


            if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_S)) {
                saveGame(world, *name);
                world.note = "Saved!";
            }


            spawnGuests(world, simDt);
            world.updateAlarm(dt);
            updateCamera(dt);
            drawGame(world, *name);
            clearGuestsOnNewDay(world);
            updateGuests(world, simDt);
            updateBuilding(world, build);
            updateRides(world, simDt, build.mode == BuildMode::None);
            handleColorInput(world);
        }

        saveGame(world, *name);
        if (!backToMenu || close) break;
    }
    UnloadTexture(menuBackground);
    CloseWindow();
}