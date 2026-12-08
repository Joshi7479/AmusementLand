#include "raylib.h"
#include <vector>
#include <cmath>
#include <algorithm>

int main() {
    InitWindow(1280, 720, "AmusementLand");
    SetTargetFPS(60);

    Vector2 playerPos = {640.0f, 360.0f};
    std::vector<Vector2> paths;
    std::vector<Vector2> bigpaths;
    bool bigtiles;
    float tileSize = 20.0f;

    while (!WindowShouldClose()) {
        if (IsKeyDown(KEY_A)) playerPos.x -= 4.0f;
        if (IsKeyDown(KEY_D)) playerPos.x += 4.0f;
        if (IsKeyDown(KEY_W)) playerPos.y -= 4.0f;
        if (IsKeyDown(KEY_S)) playerPos.y += 4.0f;

        Vector2 mousePos = GetMousePosition();

        Vector2 snappedPos = {
            std::floor(mousePos.x / tileSize) * tileSize,
            std::floor(mousePos.y / tileSize) * tileSize
        };

        if (IsKeyDown(KEY_LEFT_SHIFT)) {
            bigtiles = true;
        } else {
            bigtiles = false;
        }

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            bool alreadyExists = false;
            for (const Vector2& p : paths) {
                if (p.x == snappedPos.x && p.y == snappedPos.y) {
                    alreadyExists = true;
                    break;
                }
            }
            if (!alreadyExists) {
                if (bigtiles) {
                    Vector2 rectone = {snappedPos.x - 20, snappedPos.y};
                    Vector2 recttwo = {snappedPos.x - 20, snappedPos.y - 20};
                    Vector2 rectthree = {snappedPos.x, snappedPos.y - 20};
                    paths.push_back(rectone);
                    paths.push_back(recttwo);
                    paths.push_back(rectthree);
                }
                paths.push_back(snappedPos);
            }
        }

        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            paths.erase(
                std::remove_if(paths.begin(), paths.end(), [&](const Vector2& p) {
                    return p.x == snappedPos.x && p.y == snappedPos.y;
                }),
                paths.end()
            );
        }

        BeginDrawing();
        ClearBackground(DARKGREEN);

        for (const Vector2& path : paths) {
            DrawRectangleV(path, {tileSize, tileSize}, DARKGRAY);
        }

        DrawRectangleLinesEx({snappedPos.x, snappedPos.y, tileSize, tileSize}, 1.0f, LIGHTGRAY);
        DrawCircleV(playerPos, 5.0f, RAYWHITE);
        DrawFPS(10, 10);

        EndDrawing();
    }

    float timer = 0.0f;
    while (timer < 2.0f && !WindowShouldClose()) {
        timer += GetFrameTime();
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Spiel wird beendet...", 520, 350, 20, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
