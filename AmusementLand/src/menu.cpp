#include "menu.h"

#include <algorithm>
#include <fstream>

#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include <iostream>
#include <cstdlib>
#include <filesystem>
#include <string>

#include "raygui.h"
#include "render.h"
#include "world.h"
#include "save.h"

bool pauseMenu = false;
bool resume = false;
bool back = false;
bool allowEscape = false;
bool sandbox = false;
bool close = false;
bool isFirstRun = false;
Texture2D menuBackground{};

namespace fs = std::filesystem;

std::optional<std::string> runMenu() {
    char textBuffer[64] = "name";
    bool editMode = true;
    std::string name;
    float i = 0;
    int j = 0;

    while (!WindowShouldClose()) {
        const Rectangle box = {(GetScreenWidth() - 240) / 2.0f, 180, 240, 40};
        BeginDrawing();
        ClearBackground(SKYBLUE);
        DrawTexturePro(menuBackground,
               {0, 0, (float)menuBackground.width, (float)menuBackground.height},
               {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()},
               {0, 0}, 0.0f, WHITE);
        if (GuiTextBox(box, textBuffer, 64, editMode)) {
            editMode = !editMode;
        }
        const char* title = "AMUSEMENTLAND";
        const char* tabHint = "TAB to continue your last park or enter park name to enter or create a park!";
        const char* escHint = "ESC to close the game";
        const char* name_hint = "Park name:";
        const char* madeByMe = "(F1 to open the file directory, may open in the background)\nMade by Joshi7479 in C++ with Raylib";
        const int middleForTitle = (GetScreenWidth() - MeasureText(title, 50)) / 2;
        const int middleForTAB = (GetScreenWidth() - MeasureText(tabHint, 20)) / 2;
        const int middleForESC = (GetScreenWidth() - MeasureText(escHint, 20)) / 2;
        const int middleForNameHint = (GetScreenWidth() - MeasureText(name_hint, 20)) / 2;
        const int xForMadeByMe = GetScreenWidth() - MeasureText(madeByMe, 21);
        const int yForMadeByMe = GetScreenHeight() - 45;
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
        if (isFirstRun) {
            const char* tutorial_mainMenu = "Welcome!\nLet us start! Name your first park, than hit enter to create it!";
            const int middleForTutorial = (GetScreenWidth() - MeasureText(tutorial_mainMenu, 20)) / 2;
            DrawText(tutorial_mainMenu, middleForTutorial, 220, 20, BLACK);
        }
        if (maxFPS) {
            i += 0.5;
        } else {
            i++;
        }
        EndDrawing();
        if (IsKeyReleased(KEY_F1)) openFileManager(), ToggleBorderlessWindowed();
        if (IsKeyReleased(KEY_F11)) ToggleBorderlessWindowed();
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
        DrawText(sandboxText, sandboxX, 70, fontSize, BLACK);
        if (isFirstRun) {
            const char* tutorial_mainMenu = "Here you can customise you new park.\nFor your first park, activate Sandbox mode and hit Enter.";
            const int middleForTutorial = (GetScreenWidth() - MeasureText(tutorial_mainMenu, 20)) / 2;
            DrawText(tutorial_mainMenu, middleForTutorial, 220, 20, BLACK);
        }
        EndDrawing();

        if (IsKeyReleased(KEY_ONE) && !isFirstRun) biome = 1;
        if (IsKeyReleased(KEY_TWO) && !isFirstRun) biome = 2;
        if (IsKeyReleased(KEY_S)) sandbox = !sandbox;
        if (IsKeyReleased(KEY_ESCAPE) && !isFirstRun) {
            back = true;
            break;
        }
        if (IsKeyPressed(KEY_ENTER)) {
            if (!isFirstRun) {
                stopped = false;
                break;
            } else if (isFirstRun && sandbox) {
                stopped = false;
                break;
            }
        }
    }
    if (!stopped) newPark = false;
    else newPark = true;
}

void runPauseMenu() {
    const int fontSize = 30;
    static int i = 0;
    const char* title = "PAUSED!\nESC --> Back to main menu";
    const char* exitHint = "ENTER --> continue";
    const char* closeHint = "SHIFT + ESC --> close the game";

    while (!WindowShouldClose()) {
        const int x = (GetScreenWidth() - MeasureText(title, fontSize)) / 2;
        const int exitHintX = (GetScreenWidth() - MeasureText(exitHint, fontSize)) / 2;

        BeginDrawing();
        ClearBackground(DARKGREEN);
        DrawRectangle(x - 10, 15, MeasureText(title, fontSize) + 20, fontSize * 2 + 10, BLUE);
        DrawText(title, x, 20, fontSize, GREEN);
        DrawText(closeHint, x, 90, fontSize, GREEN);
        if (i < 30) DrawText(exitHint, exitHintX, 140, fontSize, LIME);
        else DrawText(exitHint, exitHintX, 142, fontSize, GREEN);
        i = (i + 1) % 60;
        EndDrawing();

        if (IsKeyPressed(KEY_ENTER)) {
            resume = true;
            break;
        }
        if (IsKeyPressed(KEY_ESCAPE)) {
            if (IsKeyDown(KEY_LEFT_SHIFT)) close = true;
            else back = true;
            break;
        }
    }

    pauseMenu = false;
    newPark = false;
}

void openFileManager() {
    try {
        fs::path exePath = fs::canonical("/proc/self/exe");

        fs::path dirPath = exePath.parent_path();

        std::string command = "xdg-open \"" + dirPath.string() + "\" &";

        int result = std::system(command.c_str());
        if (result != 0) {
            std::cerr << "Failed while open filemanager.\n";
        }
    } catch (const fs::filesystem_error& e) {
        std::cerr << "File system error: " << e.what() << '\n';
    }
}