#include "render.h"

#include <cmath>
#include <iostream>
#include <ostream>

#include "build.h"
#include "build.h"
#include "rides.h"

int totalTicks = 0;
int dayCycle = 0;

namespace {

void drawRide(const Ride& r) {
    const RideSpec& spec = specOf(r.type);
    DrawCircleV(r.pos, spec.outerRadius, r.breakdown ? RED : YELLOW);
    DrawCircleV(r.pos, 15.0f, LIGHTGRAY);

    const float radius = seatRadiusOf(r);
    for (int i = 0; i < spec.capacity; i++) {
        const float angle = r.angle + i * (2.0f * PI / spec.capacity);
        DrawCircleV({r.pos.x + std::cos(angle) * radius, r.pos.y + std::sin(angle) * radius}, 10.0f, spec.seatColor);
    }
}

void drawShop(Vector2 s) {
    const float stripe = TILE_SIZE / 4.0f;
    for (int i = 0; i < 4; i++) {
        DrawRectangleV({s.x + i * stripe, s.y}, {stripe, TILE_SIZE}, (i % 2 == 0) ? SKYBLUE : WHITE);
    }
}

    void drawHud(const World& world, const std::string& parkName) {
    totalTicks += world.gamespeed;

    const int mins  = (totalTicks / 60) % 60;
    const int hours = (totalTicks / (60 * 60)) % 10 + 9;
    const int days  = totalTicks / (10 * 60 * 60) + 1;

    if (hours < 12) {
        dayCycle = 1;
    } else if (hours >= 18) {
        dayCycle = 0;
    } else {
        dayCycle = 2;
    }

    static int i = 0;
    static int textWidth = MeasureText(TextFormat("Park name: %s", parkName.c_str()), 10);
    int daySize = MeasureText(TextFormat("Day: %i Time: %ih:%imin", days, hours, mins), 10);
    if (textWidth < daySize) textWidth = daySize;
    DrawRectangle(0, 0, textWidth + 20, 90, BLUE);

    DrawText(TextFormat("Park name: %s", parkName.c_str()), 10, 10, 10, LIGHTGRAY);
    DrawText(TextFormat("Guests:%i/%i", static_cast<int>(world.guests.size()), world.guestLimit()), 10, 20, 10, LIGHTGRAY);

    DrawText(TextFormat("--: %i", world.parkstars), 9, 30, 10, LIGHTGRAY);
    DrawText("/", 10, 30, 1, LIGHTGRAY);
    DrawText("\\", 10, 30, 1, LIGHTGRAY);
    DrawText(" |", 9, 30, 1, LIGHTGRAY);

    DrawText(TextFormat("%i $", world.coins), 10, 40, 10, LIGHTGRAY);
    if (world.gamespeed != 0) DrawText(TextFormat("Game speed: %i", world.gamespeed), 10, 50, 10, LIGHTGRAY);
    else if (i<30){
        DrawText(TextFormat("Game paused"), 10, 50, 10, LIGHTGRAY);
        DrawCircle(MeasureText(TextFormat("Game paused"), 10) + 20, 55, 3, RED);
        i++;
    } else {
        DrawText(TextFormat("Game paused"), 10, 50, 10, LIGHTGRAY);
        DrawCircle(MeasureText(TextFormat("Game paused"), 10) + 20, 55, 3, LIGHTGRAY);
        i++;
        if (i>=60) i = 0;
    }

    const Vector2 mouse = GetMousePosition();
    int middleOverMouseForNote = mouse.x - (MeasureText(world.note.c_str(), 10) / 2);
    int middleOverMouseForAlarm= mouse.x - (MeasureText(world.alarm.c_str(), 10) / 2);
    DrawText(world.alarm.c_str(), middleOverMouseForAlarm, static_cast<int>(mouse.y - 70.0f), 10, RED);
    DrawText(world.note.c_str(),  middleOverMouseForNote,  static_cast<int>(mouse.y - 50.0f), 10, LIGHTGRAY);
    DrawText(TextFormat("Day: %i Time: %ih:%imin", days, hours, mins), 10, 60, 10, LIGHTGRAY);
    DrawText(TextFormat("Phase: %i", dayCycle), 10, 70, 10, LIGHTGRAY);
}

}

void drawGame(const World& world, const std::string& parkName) {
    BeginDrawing();
    ClearBackground(DARKGREEN);

    for (const Vector2& p : world.paths) DrawRectangleV(p, {TILE_SIZE, TILE_SIZE}, DARKGRAY);
    for (const Vector2& e : world.entries) DrawRectangleV(e, {TILE_SIZE, TILE_SIZE}, BLUE);

    for (RideType type : ALL_RIDE_TYPES) {
        for (const Ride& r : world.rides) {
            if (r.type == type) drawRide(r);
        }
    }

    for (const Guest& g : world.guests) {
        Vector2 center = {g.pos.x + TILE_SIZE / 2.0f, g.pos.y + TILE_SIZE / 2.0f};
        DrawCircleV(center, 6.0f, SKYBLUE);
    }

    for (const Vector2& s : world.shops) drawShop(s);

    const Vector2 tile = snapToTile(GetMousePosition());
    DrawRectangleLinesEx({tile.x, tile.y, TILE_SIZE, TILE_SIZE}, 1.0f, LIGHTGRAY);

    drawHud(world, parkName);

    for (const Guest& g : world.guests) {
        Vector2 center = {g.pos.x + TILE_SIZE / 2.0f, g.pos.y + TILE_SIZE / 2.0f};
        bool showMoney = CheckCollisionPointCircle(GetMousePosition(), center, 10.0f);

        if (g.state == GuestState::Riding) showMoney = false;

        if (showMoney) {
            DrawText(TextFormat("%d$", g.money), (int)g.pos.x, (int)(g.pos.y - TILE_SIZE * 2), 50, VIOLET);
        }
    }
    EndDrawing();
}


