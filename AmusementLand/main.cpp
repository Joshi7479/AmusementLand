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
    std::vector<Vector2> rideone;
    bool bigtiles;
    bool pathmode = false;
    bool ridemode = false;
    float tileSize = 20.0f;
    float rideAngle = 0.0f;
    int ridecycle = 0;
    float rideTimer = 0.0f;
    float rideRadius = 50.0f;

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

        bigtiles = IsKeyDown(KEY_LEFT_SHIFT);

        if (IsKeyReleased(KEY_P)) {
            pathmode = !pathmode;
        }

        if (IsKeyReleased(KEY_R)) {
            ridemode = !ridemode;
        }

        if (pathmode) {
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
        }
        if (ridemode) {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                bool alreadyExists = false;
                for (const Vector2& r : rideone) {
                    if (r.x == snappedPos.x && r.y == snappedPos.y) {
                        alreadyExists = true;
                        break;
                    }
                }
                if (!alreadyExists) {
                    rideone.push_back(snappedPos);
                }
            }

            if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
                rideone.erase(
                    std::remove_if(rideone.begin(), rideone.end(), [&](const Vector2& p) {
                        return p.x == snappedPos.x && p.y == snappedPos.y;
                    }),
                    rideone.end()
                );
            }
        }
        
        BeginDrawing();
        ClearBackground(DARKGREEN);

        for (const Vector2& path : paths) {
            DrawRectangleV(path, {tileSize, tileSize}, DARKGRAY);
        }

        rideTimer += GetFrameTime();

        if (rideTimer < 5.0f) {
            rideAngle += 1.5f * GetFrameTime();
        } else if (rideTimer >= 8.0f) {
            rideTimer = 0.0f;
        }

        for (const Vector2& ride : rideone) {
            DrawCircleV(ride, 60.0f, YELLOW);

            for (int i = 0; i < 4; i++) {
                float currentAngle = rideAngle + i * (PI / 2.0f);
                float gondolaX = ride.x + std::cos(currentAngle) * rideRadius;
                float gondolaY = ride.y + std::sin(currentAngle) * rideRadius;

                DrawCircleV({gondolaX, gondolaY}, 10.0f, ORANGE);
            }
        }


        DrawRectangleLinesEx({snappedPos.x, snappedPos.y, tileSize, tileSize}, 1.0f, LIGHTGRAY);
        DrawCircleV(playerPos, 5.0f, RAYWHITE);
        DrawFPS(10, 10);

        EndDrawing();
    }



    CloseWindow();
    return 0;
}
