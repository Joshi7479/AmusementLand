#include "raylib.h"
#include <vector>
#include <cmath>
#include <algorithm>
#include <string>

int main() {
    InitWindow(1280, 720, "AmusementLand");
    SetTargetFPS(60);

    std::vector<Vector2> paths;
    std::vector<Vector2> bigpaths;
    std::vector<Vector2> rideone;
    bool bigtiles;
    bool pathmode = false;
    bool ridemode = false;
    bool paid = false;
    bool activealarm = false;
    float tileSize = 20.0f;
    float rideAngle = 0.0f;
    float rideTimer = 0.0f;
    float alarmTimer = 0.0f;
    float rideRadius = 50.0f;
    int coins = 200;
    int pathtilesone;
    int pathtilestwo;
    int ridetilesone;
    int ridetilestwo;
    int priceperpath;

    std::string alarm = "";

    while (!WindowShouldClose()) {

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
                    if (bigtiles) {
                        if (p.x == snappedPos.x - 20 && p.y == snappedPos.y - 20 || p.x == snappedPos.x -20 && p.y == snappedPos.y || p.x == snappedPos.x && p.y == snappedPos.y -20) {
                            alreadyExists = true;
                            break;
                        }
                    }
                    if (p.x == snappedPos.x && p.y == snappedPos.y) {
                        alreadyExists = true;
                        break;
                    }
                }
                if (!alreadyExists) {
                    if (coins >= 10) {
                        if (bigtiles) {
                            Vector2 rectone = {snappedPos.x - 20, snappedPos.y};
                            Vector2 recttwo = {snappedPos.x - 20, snappedPos.y - 20};
                            Vector2 rectthree = {snappedPos.x, snappedPos.y - 20};
                            paths.push_back(rectone);
                            paths.push_back(recttwo);
                            paths.push_back(rectthree);
                        }
                        paths.push_back(snappedPos);
                        if (bigtiles) {
                            priceperpath = 40;
                        } else {
                            priceperpath = 10;
                        }
                        coins -= priceperpath;
                    } else {
                        alarm = "Not enough coins.";
                        alarmTimer = 0.0f;
                        activealarm = true;
                    }

                }
            }

            if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
                pathtilesone = paths.size();
                paths.erase(
                    std::remove_if(paths.begin(), paths.end(), [&](const Vector2& p) {
                        return p.x == snappedPos.x && p.y == snappedPos.y;
                    }),
                    paths.end()
                );
                pathtilestwo = paths.size();
                coins += (pathtilesone - pathtilestwo) * 5;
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
                if (!alreadyExists && coins > 160) {
                    rideone.push_back(snappedPos);
                    coins -= 160;
                } else if (coins < 160) {
                    alarm = "Not enough coins.";
                    alarmTimer = 0.0f;
                    activealarm = true;
                } else {
                    alarm = "Not enough space.";
                    alarmTimer = 0.0f;
                    activealarm = true;
                }
            }

            if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
                ridetilesone = rideone.size();
                rideone.erase(
                    std::remove_if(rideone.begin(), rideone.end(), [&](const Vector2& p) {
                        return p.x == snappedPos.x && p.y == snappedPos.y;
                    }),
                    rideone.end()
                );
                ridetilestwo = rideone.size();
                coins += (ridetilesone - ridetilestwo) * 120;
            }
        }

        BeginDrawing();
        ClearBackground(DARKGREEN);

        for (const Vector2& path : paths) {
            DrawRectangleV(path, {tileSize, tileSize}, DARKGRAY);
        }

        rideTimer += GetFrameTime();

        if (activealarm) {
            alarmTimer += GetFrameTime();
            if (alarmTimer >= 3.0f) {
                alarmTimer = 0.0f;
                activealarm = false;
                alarm = "";
            }
        }

        if (rideTimer < 5.0f) {
            rideAngle += 1.5f * GetFrameTime();
            if (!paid) {
                coins += 16 * rideone.size();
                paid = true;
            }
        } else if (rideTimer >= 8.0f) {
            rideTimer = 0.0f;
            paid = false;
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
        DrawFPS(10, 10);
        DrawText(TextFormat("%i $", coins), 10, 30, 1.0f, LIGHTGRAY);
        DrawText(TextFormat(alarm.c_str()), GetMousePosition().x, GetMousePosition().y - 50.0f, 1.0f, RED);
        EndDrawing();
    }



    CloseWindow();
    return 0;
}
