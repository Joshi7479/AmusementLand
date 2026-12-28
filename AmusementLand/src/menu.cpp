#include "menu.h"

#include <algorithm>
#include <fstream>

#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include "save.h"

std::optional<std::string> runMenu() {
    char textBuffer[64] = "name";
    bool editMode = true;
    std::string name;
    const Rectangle box = {280, 180, 240, 40};

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(SKYBLUE);
        if (GuiTextBox(box, textBuffer, 64, editMode)) {
            editMode = !editMode;
        }
        DrawText("TAB to continue your last park or enter park name to enter or create a park!", 10, 20, 20, BLACK);
        EndDrawing();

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