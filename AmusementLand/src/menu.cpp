#include "menu.h"

#include <algorithm>
#include <fstream>

#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include <iostream>

#include "raygui.h"
#include "world.h"
#include "save.h"

bool pauseMenu = false;
bool resume = false;
bool back = false;
bool allowEscape = false;
bool sandbox = false;

std::optional<std::string> runMenu() {
    char textBuffer[64] = "name";
    bool editMode = true;
    std::string name;
    int i = 0;
    int j = 0;

    while (!WindowShouldClose()) {
        const Rectangle box = {(GetScreenWidth() - 240) / 2.0f, 180, 240, 40};
        BeginDrawing();
        ClearBackground(SKYBLUE);
        if (GuiTextBox(box, textBuffer, 64, editMode)) {
            editMode = !editMode;
        }
        const char* title = "AMUSEMENTLAND";
        const char* tabHint = "TAB to continue your last park or enter park name to enter or create a park!";
        const char* escHint = "ESC to close the game";
        const char* name_hint = "Park name:";
        const char* madeByMe = "Made by Joshi7479 in C++ with Raylib";
        const int middleForTitle = (GetScreenWidth() - MeasureText(title, 50)) / 2;
        const int middleForTAB = (GetScreenWidth() - MeasureText(tabHint, 20)) / 2;
        const int middleForESC = (GetScreenWidth() - MeasureText(escHint, 20)) / 2;
        const int middleForNameHint = (GetScreenWidth() - MeasureText(name_hint, 20)) / 2;
        const int xForMadeByMe = GetScreenWidth() - MeasureText(madeByMe, 21);
        const int yForMadeByMe = GetScreenHeight() - 25;
        if (i < 30) {
            DrawText(title, middleForTitle, 20, 50, GREEN);
        } else if (i >= 30) {
            if (i > 60) i = 0;
            DrawText(title, middleForTitle, 20, 50, DARKGREEN);
        }
        DrawText(tabHint, middleForTAB, 80, 20, BLACK);
        DrawText(escHint, middleForESC, 100, 20, BLACK);
        DrawText("Park name", middleForNameHint, 160, 20, BLACK);
        DrawText(madeByMe, xForMadeByMe, yForMadeByMe, 20, BLACK);
        DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2, 80, YELLOW);
        DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2 + 60, 20, ORANGE);
        DrawCircle(GetScreenWidth() / 2 + 60, GetScreenHeight() / 2, 20, ORANGE);
        DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2 - 60, 20, ORANGE);
        DrawCircle(GetScreenWidth() / 2 - 60, GetScreenHeight() / 2, 20, ORANGE);
        i++;
        EndDrawing();
        if (IsKeyPressed(KEY_ESCAPE)) return std::nullopt;

        name = textBuffer;
        if (name.empty() || name == "name") {
            textBuffer[0] = '\0';
        }

        const bool tab = IsKeyPressed(KEY_TAB);
        if (!tab && !IsKeyPressed(KEY_ENTER)) continue;

        if (tab) {
            std::ifstream in(LAST_PARK_FILE);
            std::string lastpark;
            if (std::getline(in, lastpark) && !lastpark.empty()) name = lastpark;
        }
        if (name.empty()) name = "mypark";

        std::replace(name.begin(), name.end(), ' ', '_');
        std::replace(name.begin(), name.end(), '/', '\\');
        rememberPark(name);
        return name;
    }

    return std::nullopt;
}

void runNewParkMenu() {
    const char* title = "Choose the biome for your park! (1: Grassland, 2: Desert)";
    char enabledText[8] = "Enabled";
    char disabledText[9] = "Disabled";
    const char* sandboxHint = "Toggle Sandbox mode by pushing S; Current state: %s";
    const int fontSize = 30;
    sandbox = false;
    bool stopped = true;

    while (!WindowShouldClose()) {
        BeginDrawing();
        Color background;
        if (biome == 1) background = DARKGREEN;
        else background = BEIGE;
        ClearBackground(background);
        const int width = MeasureText(title, fontSize);
        const int x = (GetScreenWidth() - width) / 2;
        DrawRectangle(x - 10, 15, width + 20, fontSize + 10, BLUE);
        DrawText(title, x, 20, fontSize, GREEN);
        const char* sandboxText = TextFormat(sandboxHint, sandbox ? "Enabled" : "Disabled");
        const int sandboxX = (GetScreenWidth() - MeasureText(sandboxText, fontSize)) / 2;
        DrawText(sandboxText, sandboxX, 50, fontSize, BLACK);
        EndDrawing();

        if (IsKeyReleased(KEY_ONE)) biome = 1;
        if (IsKeyReleased(KEY_TWO)) biome = 2;
        if (IsKeyReleased(KEY_S)) sandbox = !sandbox;
        if (IsKeyReleased(KEY_ESCAPE)) {
            back = true;
            break;
        }
        if (IsKeyPressed(KEY_ENTER)) {
            stopped = false;
            break;
        }
    }
    if (!stopped) newPark = false;
    else newPark = true;
}

void runPauseMenu() {
    allowEscape = false;
    World world;
    const int fontSize = 30;
    static int i = 1;
    const char* title = "PAUSED!\nESC --> Back to main menu";
    const char* exitHint = "ENTER to continue";
    int exitHintWidth = MeasureText(exitHint, fontSize);
    int exitHintX = (GetScreenWidth() - exitHintWidth) / 2;
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKGREEN);
        const int width = MeasureText(title, fontSize);
        const int x = (GetScreenWidth() - width) / 2;
        DrawRectangle(x - 10, 15, width + 20, fontSize, BLUE);
        DrawText(title, x, 20, fontSize, GREEN);
        if (i<30) DrawText(exitHint, exitHintX, 140, fontSize, LIME), i++;
        else if (i<60) DrawText(exitHint, exitHintX, 142, fontSize, GREEN), i++;
        else i = 0;
        if (IsKeyReleased(KEY_ENTER)) {
            pauseMenu = false;
            resume = true;
            break;
        }
        if (IsKeyUp(KEY_ESCAPE)) allowEscape = true;
        if (IsKeyDown(KEY_ESCAPE) && allowEscape) {
            back = true;
            break;
        }
        EndDrawing();

    }

    newPark = false;
}