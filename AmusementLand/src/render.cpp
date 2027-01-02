#include "render.h"

#include <cmath>
#include <iostream>
#include <ostream>

#include "build.h"
#include "color.h"
#include "rides.h"
#include "camera.h"

int totalTicks = 0;
int dayCycle = 0;
int guestCount = 0;
bool showingSummary = false;
void drawName(int x, int y, const char* name, bool reversed, bool isRide);
bool showFPS = false;
bool maxFPS = false;

namespace {

    void drawSwing(const Ride& r, const RideSpec& spec) {
        const float half = spec.outerRadius;
        const float distance = 2.0f * half / (float) spec.capacity;
        const Vector2 left = {r.pos.x - half, r.pos.y};
        const Vector2 right = {r.pos.x + half, r.pos.y};
        const Rectangle basePlate = {r.pos.x - half, r.pos.y - half, 2.0f * half, 2.0f * half};
        DrawRectangleRec(basePlate, DARKGRAY);

        for (int i = 0; i < spec.capacity; i++) {
            const Vector2 seat = swingSeatPos(r, i);
            const float x = seat.x;
            const float size = 1.0f + (1.0f - std::cos(swingAngle(r, i))) * 0.8f;
            const float b = distance * 0.6f * size;
            const float h = b * 0.45f;

            DrawEllipse(float (seat.x + 5), float (seat.y + 7), b / 2, h / 2, Fade(BLACK, 0.25f));
            DrawLineEx({x - b * 0.35f, r.pos.y}, {seat.x - b * 0.35f, seat.y}, 2.0f, BLACK);
            DrawLineEx({x + b * 0.35f, r.pos.y}, {seat.x + b * 0.35f, seat.y}, 2.0f, BLACK);
            const Color seatColor = ColorIsEqual(r.seatColor, BLANK) ? spec.seatColor : r.seatColor;
            DrawRectangleRounded({seat.x - b / 2, seat.y - h / 2, b, h}, 0.4f, 4, seatColor);
        }
        const Color poleColor = ColorIsEqual(r.mainColor, BLANK) ? DARKBROWN : r.mainColor;
        DrawCircleV(left, 7.0f, poleColor);
        DrawCircleV(right, 7.0f, poleColor);
    }

void drawSwingPole(const Ride& r, const RideSpec spec) {
        const float half = spec.outerRadius;
        const Color mainPoleColor = ColorIsEqual(r.secondColor, BLANK) ? DARKBROWN : r.secondColor;
        const Vector2 left = {r.pos.x - half, r.pos.y};
        const Vector2 right = {r.pos.x + half, r.pos.y};
        const Rectangle basePlate = {r.pos.x - half, r.pos.y - half, 2.0f * half, 2.0f * half};
        DrawRectangleLinesEx(basePlate, 1.0f, mainPoleColor);
        DrawLineEx(left, right, 6.0f, mainPoleColor);
    }

void drawRide(const Ride& r) {
        const RideSpec& spec = specOf(r.type);
        const Color mainColor   = ColorIsEqual(r.mainColor, BLANK)   ? YELLOW         : r.mainColor;
        const Color secondColor = ColorIsEqual(r.secondColor, BLANK) ? LIGHTGRAY      : r.secondColor;
        const Color seatColor   = ColorIsEqual(r.seatColor, BLANK)   ? spec.seatColor : r.seatColor;

        if (r.type == RideType::Swing || r.type == RideType::SwingXL) {
            drawSwing(r, spec);
        } else {
            DrawCircleV(r.pos, spec.outerRadius, r.breakdown ? RED : mainColor);
            DrawCircleV(r.pos, 15.0f, secondColor);

            const float radius = seatRadiusOf(r);
            for (int i = 0; i < spec.capacity; i++) {
                const float angle = r.angle + i * (2.0f * PI / spec.capacity);
                DrawCircleV({r.pos.x + std::cos(angle) * radius, r.pos.y + std::sin(angle) * radius}, 10.0f, seatColor);
            }
        }

        Vector2 center = {r.pos.x + TILE_SIZE / 2.0f, r.pos.y + TILE_SIZE / 2.0f};
        if (CheckCollisionPointCircle(getMouseWorldPos(), center, spec.seatRadius)) {
            int textX = r.pos.x - MeasureText(spec.name, 10) / 2;
            if (r.type != RideType::Swing && r.type != RideType::SwingXL) drawName(textX, r.pos.y - spec.outerRadius, spec.name, r.reversed, true);
            else drawName(textX, r.pos.y - spec.outerRadius, spec.name, r.reversed, false);
        }
    }


void drawShop(Shop s) {
    const float stripe = TILE_SIZE / 4.0f;
    Color primary = SKYBLUE;
    Color secondary = WHITE;
    if (!ColorIsEqual(s.primaryColor, BLANK)) primary = s.primaryColor;
    if (!ColorIsEqual(s.secondaryColor, BLANK)) secondary = s.secondaryColor;
    for (int i = 0; i < 4; i++) {
        DrawRectangleV({s.pos.x + i * stripe, s.pos.y}, {stripe, TILE_SIZE}, (i % 2 == 0) ? primary : secondary);
    }
    Vector2 center = {s.pos.x + TILE_SIZE / 2.0f, s.pos.y + TILE_SIZE / 2.0f};
    if (CheckCollisionPointCircle(getMouseWorldPos(), center, 10.0f)) {
        drawName(s.pos.x, s.pos.y, "Shop", false, false);
    }
}

void drawSummary(const int profit, const int guests, const int days) {
    static int i = 0;
    static int fontSize = 20;
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), BLUE);
    const char* title = TextFormat("Day %i Summary", days - 1);
    const char* guestCountText = TextFormat("Guests Today: %i", guests);
    const char* profitText = TextFormat("Profit made Today: %i$", profit);
    const char* exitHint = "ENTER to continue";
    int titleWidth = MeasureText(title, fontSize);
    int guestCountTextWidth = MeasureText(guestCountText, fontSize);
    int profitTextWidth = MeasureText(profitText, fontSize);
    int exitHintWidth = MeasureText(exitHint, fontSize);
    int titleX = (GetScreenWidth() - titleWidth) / 2;
    int guestCountTextX = (GetScreenWidth() - guestCountTextWidth) / 2;
    int profitTextX = (GetScreenWidth() - profitTextWidth) / 2;
    int exitHintX = (GetScreenWidth() - exitHintWidth) / 2;
    DrawText(title, titleX, 30, fontSize, GREEN);
    DrawText(guestCountText, guestCountTextX, 60, fontSize, WHITE);
    DrawText(profitText, profitTextX, 90, fontSize, WHITE);
    if (i<30) DrawText(exitHint, exitHintX, 140, fontSize, LIME), i++;
    else if (i<60) DrawText(exitHint, exitHintX, 142, fontSize, GREEN), i++;
    else i = 0;
    DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2, 80, YELLOW);
    DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2 + 60, 20, ORANGE);
    DrawCircle(GetScreenWidth() / 2 + 60, GetScreenHeight() / 2, 20, ORANGE);
    DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2 - 60, 20, ORANGE);
    DrawCircle(GetScreenWidth() / 2 - 60, GetScreenHeight() / 2, 20, ORANGE);
}

void drawHud(const World& world, const std::string& parkName) {
    static int tutorial = 0;
    static bool rideHasBreakdown = false;
    if (isFirstRun) {
        DrawRectangle(GetScreenWidth() / 2 - 500, 20, 1000, 30, BLUE);
        for (const Ride& r : world.rides) {
            if (r.breakdown) rideHasBreakdown = true;
            else rideHasBreakdown = false;
        }
        if (!rideHasBreakdown) {
            if (tutorial == 0) {
                char tuttext[64] = "Start with an Entry. Push E to place one";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (!world.entries.empty()) tutorial = 1;
            } else if (tutorial == 1) {
                char tuttext[65] = "Now place some paths (at least 5). Push P to start placing them.";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (world.paths.size() >= 5) tutorial = 2;
            } else if (tutorial == 2) {
                char tuttext[65] = "Now place a ride. Push R to start placing it.";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (!world.rides.empty()) tutorial = 3;
            } else if (tutorial == 3) {
                static int tuttime = 0;
                char tuttext[65] = "You get some Money for each guest riding a attraction";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (tuttime >= 60 * 5) tutorial = 4;
                else tuttime++;
            } else if (tutorial == 4) {
                char tuttext[65] = "Now place a shop next to a path. Push S to start placing it.";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (!world.shops.empty()) tutorial = 5;
            } else if (tutorial == 5) {
                char tuttext[65] = "Guests can ran out of money. Place an ATM to fix this (A).";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (!world.atm.empty()) tutorial = 6;
            } else if (tutorial == 6) {
                static int tuttime = 0;
                char tuttext[44] = "You can change the direction of a ride (D).";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (tuttime >= 60 * 5) tutorial = 7;
                else tuttime++;
            } else if (tutorial == 7) {
                static int tuttime = 0;
                char tuttext[61] = "Also you can change colors of paths, rides, entries etc. (C)";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (tuttime >= 60 * 5) tutorial++;
                else tuttime++;
            } else if (tutorial == 8) {
                static int tuttime = 0;
                char tuttext[72] = "But now, move a little bit. Toggle moving mode with M and WASD to move.";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (tuttime >= 60 * 5) tutorial++;
                else tuttime++;
            } else if (tutorial == 9) {
                char tuttext[15] = "Move Down (S)!";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (IsKeyReleased(KEY_S) && moving) tutorial++;
            } else if (tutorial == 10) {
                char tuttext[15] = "Move Up (W)!";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (IsKeyReleased(KEY_W) && moving) tutorial++;
            } else if (tutorial == 11) {
                char tuttext[16] = "Move Right (D)!";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (IsKeyReleased(KEY_D) && moving) tutorial++;
            } else if (tutorial == 12) {
                char tuttext[15] = "Move Left (A)!";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (IsKeyReleased(KEY_A) && moving) tutorial++;
            } else if (tutorial == 13) {
                static int tuttime = 0;
                char tuttext[72] = "With F3 you can see your FPS.";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (tuttime >= 60 * 5) tutorial++;
                else tuttime++;
            } else if (tutorial == 14) {
                static int tuttime = 0;
                char tuttext[72] = "With F4 you can enable 120FPS. (Restart needed)";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (tuttime >= 60 * 5) tutorial++;
                else tuttime++;
            } else if (tutorial == 15) {
                static int tuttime = 0;
                char tuttext[72] = "Use Shift + S to save the game";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (tuttime >= 60 * 5) tutorial++;
                else tuttime++;
            } else if (tutorial == 16) {
                static int tuttime = 0;
                char tuttext[72] = "Use ESC to pause";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (tuttime >= 60 * 5) tutorial++;
                else tuttime++;
            } else if (tutorial == 17) {
                static int tuttime = 0;
                char tuttext[72] = "Use Shift + ESC to quit and save the game";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (tuttime >= 60 * 5) tutorial++;
                else tuttime++;
            } else if (tutorial == 17) {
                static int tuttime = 0;
                char tuttext[72] = "In the Top right corner you can see the stats";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (tuttime >= 60 * 5) tutorial++;
                else tuttime++;
            } else {
                static int tuttime = 0;
                char tuttext[72] = "And now, have fun!";
                DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
                if (tuttime >= 60 * 5) tutorial++, isFirstRun = false;
                else tuttime++;
            }
        } else {
            char tuttext[66] = "It seems like a ride has a breakdown. Fix it with a middle click!";
            DrawText(tuttext, (GetScreenWidth() - MeasureText(tuttext, 20)) / 2, 25, 20, WHITE);
        }
    }
    const int oldDays = totalTicks / (10*60*60) + 1;

    if (!showingSummary && !maxFPS) {
        totalTicks += world.gamespeed;
    } else if (!showingSummary && maxFPS) {
        totalTicks += world.gamespeed / 2;
    }

    const int mins  = (totalTicks / 60) % 60;
    const int hours = (totalTicks / (60 * 60)) % 10 + 9;
    const int days  = totalTicks / (10 * 60 * 60) + 1;
    static int dayStartCoins = world.coins;
    static int lastProfit = 0;
    static int lastGuests = 0;

    if (oldDays < days) {
        lastProfit = world.coins - dayStartCoins;
        dayStartCoins = world.coins;
        lastGuests = guestCount;
        guestCount = 0;
        showingSummary = true;
    }

    if (showingSummary) {
        drawSummary(lastProfit, lastGuests, days);
        return;
    }

    if (hours < 12)       dayCycle = 1;
    else if (hours >= 18) dayCycle = 0;
    else                  dayCycle = 2;

    static int i = 0;
    static int textWidth = MeasureText(TextFormat("Park name: %s", parkName.c_str()), 10);
    int daySize = MeasureText(TextFormat("Day: %i Time: %ih:%imin", days, hours, mins), 10);
    if (textWidth < daySize) textWidth = daySize;
    DrawRectangle(0, 0, textWidth + 20, 100, BLUE);

    if (maxFPS != oldFps) {
        DrawText("Restart to apply the new FPS Setting", 10, 120, 30, RED);
    }

    DrawText(TextFormat("Park name: %s", parkName.c_str()), 10, 10, 10, LIGHTGRAY);
    DrawText(TextFormat("Guests:%i/%i", static_cast<int>(world.guests.size()), world.guestLimit()), 10, 20, 10, LIGHTGRAY);

    DrawText(TextFormat("--: %i", world.parkstars), 9, 30, 10, LIGHTGRAY);
    DrawText("/", 10, 30, 1, LIGHTGRAY);
    DrawText("\\", 10, 30, 1, LIGHTGRAY);
    DrawText(" |", 9, 30, 1, LIGHTGRAY);

    if (!world.sandbox) DrawText(TextFormat("%i $", world.coins), 10, 40, 10, LIGHTGRAY);
    else DrawText(TextFormat("Infinite Money", world.coins), 10, 40, 10, LIGHTGRAY);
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

    if (showFPS) DrawFPS(GetScreenWidth() - 120, 20);

    const Vector2 mouse = GetMousePosition();
    int middleOverMouseForNote = mouse.x - (MeasureText(world.note.c_str(), 10) / 2);
    int middleOverMouseForAlarm= mouse.x - (MeasureText(world.alarm.c_str(), 10) / 2);
    int alarmHeight;

    if (world.alarm.find("\n") != std::string::npos) {
        alarmHeight = 20;
    } else {
        alarmHeight = 10;
    }

    DrawRectangle(mouse.x - MeasureText(world.alarm.c_str(), 10) /2, static_cast<int>(mouse.y - 70.0f), MeasureText(world.alarm.c_str(), 10), alarmHeight, WHITE);
    DrawText(world.alarm.c_str(),  middleOverMouseForAlarm,  static_cast<int>(mouse.y - 70.0f), 10, RED);

    int height;

    if (world.note.find("\n") != std::string::npos) {
        height = 20;
    } else {
        height = 10;
    }

    DrawRectangle(mouse.x - MeasureText(world.note.c_str(), 10) /2, static_cast<int>(mouse.y - 50.0f), MeasureText(world.note.c_str(), 10), height, BLUE);
    DrawText(world.note.c_str(),  middleOverMouseForNote,  static_cast<int>(mouse.y - 50.0f), 10, LIGHTGRAY);
    DrawText(TextFormat("Day: %i Time: %ih:%imin", days, hours, mins), 10, 60, 10, LIGHTGRAY);

    const char* dayCycleDisplay = "";
    const char* parkState = "Open";
    Color parkStateColor = GREEN;
    static int colorIndex = 0;

    if (dayCycle == 0) {
        dayCycleDisplay = "Evening";
        parkState = "CLOSED";
        if (colorIndex < 60) {
            parkStateColor = RED;
            colorIndex++;
        } else {
            parkStateColor = WHITE;
            colorIndex++;
            if (colorIndex >= 120) colorIndex = 0;
        }
    } else if (dayCycle == 2) {
        parkState = "Open";
        dayCycleDisplay = "Day";
        parkStateColor = GREEN;
    } else {
        parkState = "Open";
        dayCycleDisplay = "Morning";
        parkStateColor = GREEN;
    }

    if (moving) {
        DrawRectangle(GetScreenWidth() - 20, 0, 20, 20, BLUE);
    } else {
        DrawRectangle(GetScreenWidth() - 20, 0, 20, 20, RED);
    }

    DrawText(TextFormat("Phase: %s", dayCycleDisplay), 10, 70, 10, LIGHTGRAY);
    DrawText(TextFormat("Park state: %s", parkState), 10, 80, 10, parkStateColor);
    if (world.sandbox) DrawText("Sandbox mode", 10, 90, 10, YELLOW);
}

}

void drawName (const int x, const int y, const char* name, const bool reversed, const bool isRide) {
    int width = MeasureText(name, 10);
    static int height = 10;
    DrawRectangle(x, y - TILE_SIZE * 2, width, height, BLUE);
    DrawText(name, x, y - TILE_SIZE * 2, 10, WHITE);
    if (isRide) {
        height = 20;
        if (reversed) {
            DrawText("\nReversed", x, y - TILE_SIZE * 2, 10, WHITE);
        } else {
            DrawText("\nNot reversed", x, y - TILE_SIZE * 2, 10, WHITE);
        }
    } else {
        height = 10;
    }
}

void drawGame(const World& world, const std::string& parkName) {
    BeginDrawing();
    Color background;
    if (world.biome == 1) background = DARKGREEN;
    else if (world.biome==2) background = BEIGE;
    ClearBackground(background);

    BeginMode2D(camera);
    for (const Path& p : world.paths) {
        Color main = DARKGRAY;
        if (!ColorIsEqual(p.primaryColor, BLANK)) main = p.primaryColor;
        DrawRectangleV(p.pos, {TILE_SIZE, TILE_SIZE}, main);
        DrawRectangleLines(p.pos.x, p.pos.y, TILE_SIZE, TILE_SIZE, BLACK);
        DrawLine(p.pos.x, p.pos.y + TILE_SIZE / 2, p.pos.x + TILE_SIZE, p.pos.y + TILE_SIZE / 2, BLACK);
        DrawLine(p.pos.x + TILE_SIZE / 2, p.pos.y, p.pos.x + TILE_SIZE / 2, p.pos.y + TILE_SIZE, BLACK);
    }
    for (const Entry& e : world.entries) {
        Color main = BLUE;
        if (!ColorIsEqual(e.primaryColor, BLANK)) main = e.primaryColor;
        DrawRectangleV(e.pos, {TILE_SIZE, TILE_SIZE}, main);
        Vector2 center = {e.pos.x + TILE_SIZE / 2.0f, e.pos.y + TILE_SIZE / 2.0f};
        if (CheckCollisionPointCircle(getMouseWorldPos(), center, 10.0f)) drawName(e.pos.x, e.pos.y, "Entry", false, false);
    }

    for (RideType type : ALL_RIDE_TYPES) {
        for (const Ride& r : world.rides) {
            if (r.type == type) drawRide(r);
        }
    }

    for (const Shop& s : world.shops) drawShop(s);

    for (const ATM& a : world.atm) {
        Color main = YELLOW;
        Color secondary = BLACK;
        if (!ColorIsEqual(a.primaryColor, BLANK)) main = a.primaryColor;
        if (!ColorIsEqual(a.secondaryColor, BLANK)) secondary = a.secondaryColor;
        DrawRectangleV(a.pos, {TILE_SIZE, TILE_SIZE}, main);
        DrawRectangle(a.pos.x, a.pos.y, TILE_SIZE / 4, TILE_SIZE / 4, secondary);
        DrawRectangle(a.pos.x + TILE_SIZE / 4 * 3, a.pos.y, TILE_SIZE / 4, TILE_SIZE / 4, secondary);
        DrawRectangle(a.pos.x, a.pos.y + TILE_SIZE / 4 * 3, TILE_SIZE / 4, TILE_SIZE / 4, secondary);
        DrawRectangle(a.pos.x + TILE_SIZE / 4 * 3, a.pos.y + TILE_SIZE / 4 * 3, TILE_SIZE / 4, TILE_SIZE / 4, secondary);
        Vector2 center = {a.pos.x + TILE_SIZE / 2.0f, a.pos.y + TILE_SIZE / 2.0f};
        if (CheckCollisionPointCircle(getMouseWorldPos(), center, 10.0f)) {
            drawName(a.pos.x, a.pos.y, "ATM", false, false);
        }
    }

    for (const Guest& g : world.guests) {
        Vector2 center = {g.pos.x + TILE_SIZE / 2.0f, g.pos.y + TILE_SIZE / 2.0f};
        DrawCircleV(center, 6.0f, SKYBLUE);
    }

    for (const Ride& r : world.rides) {
        const RideSpec ridespecs = specOf(r.type);
        if (r.type == RideType::Swing || r.type == RideType::SwingXL) drawSwingPole(r, ridespecs);
    }

    const Vector2 tile = snapToTile(getMouseWorldPos());
    DrawRectangleLinesEx({tile.x, tile.y, TILE_SIZE, TILE_SIZE}, 1.0f, LIGHTGRAY);

    EndMode2D();

    drawHud(world, parkName);

    BeginMode2D(camera);

    for (const Guest& g : world.guests) {
        Vector2 center = {g.pos.x + TILE_SIZE / 2.0f, g.pos.y + TILE_SIZE / 2.0f};
        bool showMoney = CheckCollisionPointCircle(getMouseWorldPos(), center, 10.0f);

        if (g.state == GuestState::Riding) showMoney = false;

        if (showMoney) {
            const char* money_display = TextFormat("Money: %i $", g.money);
            drawName(g.pos.x, g.pos.y, money_display, false, false);
        }
    }
    EndMode2D();
    EndDrawing();
}

void clearGuestsOnNewDay(World& world) {
    static bool wasShowingSummary = false;
    if (showingSummary && !wasShowingSummary) {
        world.guests.clear();
    }
    wasShowingSummary = showingSummary;
}


