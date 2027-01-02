#include "build.h"
#include "render.h"
#include "color.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

#include "camera.h"

bool changingColor;
bool changingReversed = false;
bool oldFps = false;
bool moving = false;

namespace {

bool contains(const std::vector<Vector2>& tiles, Vector2 tile) {
    return std::any_of(tiles.begin(), tiles.end(), [&](const Vector2& t) {
        return t.x == tile.x && t.y == tile.y;
    });
}

    std::vector<Vector2> shopPositions(const World& world) {
    std::vector<Vector2> positions;
    for (const Shop& s : world.shops) positions.push_back(s.pos);
    return positions;
}

    std::vector<Vector2> pathPositions(const World& world) {
    std::vector<Vector2> positions;
    for (const Path& p : world.paths) positions.push_back(p.pos);
    return positions;
}
    std::vector<Vector2> entryPositions(const World& world) {
    std::vector<Vector2> positions;
    for (const Entry& e : world.entries) positions.push_back(e.pos);
    return positions;
}

    std::vector<Vector2> atmPositions(const World& world) {
    std::vector<Vector2> positions;
    for (const Entry& e : world.entries) positions.push_back(e.pos);
    return positions;
}

bool isOccupied(const World& world, Vector2 tile) {
    return contains(pathPositions(world), tile) || contains(entryPositions(world), tile) || contains(shopPositions(world), tile)
        || contains(atmPositions(world), tile);
}

bool isSwing(RideType type) {
    return type == RideType::Swing || type == RideType::SwingXL;
}

Rectangle swingArea(RideType type, Vector2 pos) {
    const float half = specOf(type).outerRadius;
    return {pos.x - half, pos.y - half, 2.0f * half, 2.0f * half};
}

bool rideHitsRect(RideType type, Vector2 pos, Rectangle rec) {
    if (isSwing(type)) return CheckCollisionRecs(swingArea(type, pos), rec);
    return CheckCollisionCircleRec(pos, blockRadius(type), rec);
}

bool ridesCollide(RideType a, Vector2 posA, RideType b, Vector2 posB) {
    if (isSwing(a)) return rideHitsRect(b, posB, swingArea(a, posA));
    if (isSwing(b)) return rideHitsRect(a, posA, swingArea(b, posB));
    return CheckCollisionCircles(posA, blockRadius(a), posB, blockRadius(b));
}

bool tileHitsRide(const World& world, Vector2 tile) {
    const Rectangle rec = {tile.x, tile.y, TILE_SIZE, TILE_SIZE};
    return std::any_of(world.rides.begin(), world.rides.end(), [&](const Ride& r) {
        return rideHitsRect(r.type, r.pos, rec);
    });
}

void placeTiles(World& world, std::vector<Vector2>& target, const std::vector<Vector2>& tiles, int price) {
    bool occupied = false;
    for (const Vector2& t : tiles) {
        if (tileHitsRide(world, t)) {
            world.setAlarm("Not enough space!");
            return;
        }
        if (isOccupied(world, t)) occupied = true;
    }
    if (occupied) return;

    if (world.coins < price) {
        world.setAlarm("Not enough coins!");
        return;
    }
    target.insert(target.end(), tiles.begin(), tiles.end());
    if (!world.sandbox) world.coins -= price;
}

void sellTile(World& world, std::vector<Vector2>& tiles, Vector2 tile, int refund) {
    const auto end = std::remove_if(tiles.begin(), tiles.end(), [&](const Vector2& t) {
        return t.x == tile.x && t.y == tile.y;
    });
    world.coins += static_cast<int>(tiles.end() - end) * refund;
    tiles.erase(end, tiles.end());
}

bool rideFits(const World& world, RideType type, Vector2 pos) {
    const std::vector<Vector2> shops = shopPositions(world);
    const std::vector<Vector2> paths = pathPositions(world);
    const std::vector<Vector2> entries = entryPositions(world);
    const std::vector<Vector2> atms = atmPositions(world);
    for (const auto* tiles : {&paths, &entries, &shops, &atms}) {
        for (const Vector2& t : *tiles) {
            if (rideHitsRect(type, pos, {t.x, t.y, TILE_SIZE, TILE_SIZE})) return false;
        }
    }
    for (const Ride& r : world.rides) {
        if (ridesCollide(type, pos, r.type, r.pos)) return false;
    }
    return true;
}

void placeRide(World& world, RideType type, Vector2 pos) {
    const RideSpec& spec = specOf(type);

    if (!rideFits(world, type, pos)) {
        world.setAlarm("Not enough space!");
    } else if (world.coins < spec.price) {
        world.setAlarm("Not enough coins!");
    } else {
        world.rides.push_back({type, pos});
        if (!world.sandbox) world.coins -= spec.price;
        world.parkstars++;
    }
}

void sellRides(World& world, Vector2 mouse) {
    const auto end = std::remove_if(world.rides.begin(), world.rides.end(), [&](const Ride& r) {
        if (!CheckCollisionPointCircle(mouse, r.pos, specOf(r.type).outerRadius)) return false;
        world.coins += specOf(r.type).resell;
        world.parkstars--;
        return true;
    });
    world.rides.erase(end, world.rides.end());
}

void toggle(BuildState& build, BuildMode mode) {
    build.mode = (build.mode == mode) ? BuildMode::None : mode;
}

void handleKeys(World& world, BuildState& build) {
    const bool ctrlDown = IsKeyDown(KEY_LEFT_CONTROL);
    static int lastSpeed = 1;

    if (IsKeyReleased(KEY_M)) moving = !moving;
    if (IsKeyReleased(KEY_P)) toggle(build, BuildMode::Path);
    if (IsKeyReleased(KEY_R)) toggle(build, BuildMode::Ride);
    if (IsKeyReleased(KEY_E)) toggle(build, BuildMode::Entry);
    if (IsKeyReleased(KEY_S) && !ctrlDown && !moving) toggle(build, BuildMode::Shop);
    if (IsKeyReleased(KEY_A) && !moving) toggle(build, BuildMode::ATM);
    if (IsKeyReleased(KEY_F3)) showFPS = !showFPS;
    if (IsKeyReleased(KEY_F4)) maxFPS = !maxFPS;


    if (IsKeyReleased(KEY_D) && !moving) {
        changingReversed = !changingReversed;
    }

    if (changingReversed && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        for (Ride& r : world.rides) {
            if (CheckCollisionPointCircle(getMouseWorldPos(), r.pos, specOf(r.type).outerRadius)) {
                r.reversed = !r.reversed;
            }
        }
    }

    if (IsKeyReleased(KEY_ENTER) && showingSummary) showingSummary = false;

    if (IsKeyReleased(KEY_UP) && world.gamespeed < 6) world.gamespeed++; else if (IsKeyReleased(KEY_UP) && world.gamespeed >= 6)world.gamespeed = 1;
    if (IsKeyReleased(KEY_SPACE) && world.gamespeed != 0) {
        lastSpeed = world.gamespeed;
        world.gamespeed = 0;
    } else {
        if (IsKeyReleased(KEY_SPACE) && world.gamespeed == 0) world.gamespeed = lastSpeed;
    }
    if (IsKeyReleased(KEY_DOWN) && world.gamespeed > 1) world.gamespeed--; else if (IsKeyReleased(KEY_DOWN) && world.gamespeed <= 1) world.gamespeed = 3;

    if (build.mode == BuildMode::Ride) {
        int index = static_cast<int>(build.selected);
        if (IsKeyReleased(KEY_RIGHT) && index < RIDE_TYPE_COUNT - 1) index++;
        if (IsKeyReleased(KEY_LEFT) && index > 0) index--;
        build.selected = static_cast<RideType>(index);
    }
}

}

Vector2 snapToTile(Vector2 pos) {
    return {
        std::floor(pos.x / TILE_SIZE) * TILE_SIZE,
        std::floor(pos.y / TILE_SIZE) * TILE_SIZE
    };
}

void handleColorInput(World& world) {
    static int index = 1;

    if (IsKeyReleased(KEY_C)) {
        changingColor = !changingColor;
        if (!changingColor) world.note.clear();
    }
    if (!changingColor) return;

    if (IsKeyReleased(KEY_RIGHT)) index++;
    if (IsKeyReleased(KEY_LEFT)) index--;
    index = std::clamp(index, 1, 3);

    const char* selectedColor = index == 1 ? "Main color"
                              : index == 2 ? "Secondary color"
                                           : "Seat color";

    world.note = std::string("Arrow left/right to select, left click on a ride to change the Color, C to exit; Current: ")
        + selectedColor;

    if (!IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) return;

    for (Ride& r : world.rides) {
        const Vector2 center = {r.pos.x + TILE_SIZE / 2.0f, r.pos.y + TILE_SIZE / 2.0f};
        if (!CheckCollisionPointCircle(getMouseWorldPos(), center, specOf(r.type).seatRadius)) continue;

        if (index == 1) changeMainColor(r);
        else if (index == 2) changeSecondColor(r);
        else changeSeatColor(r);
    }

    for (Shop& s : world.shops) {
        const Vector2 center = {s.pos.x + TILE_SIZE / 2.0f, s.pos.y + TILE_SIZE / 2.0f};
        if (!CheckCollisionPointCircle(getMouseWorldPos(), center, 10)) continue;

        if (index == 1) changeMainShopColor(s);
        else if (index == 2) changeSecondShopColor(s);
        else world.alarm = "Shops have no seat Color!";
    }

    for (Path& p : world.paths) {
        const Vector2 center = {p.pos.x + TILE_SIZE / 2.0f, p.pos.y + TILE_SIZE / 2.0f};
        if (!CheckCollisionPointCircle(getMouseWorldPos(), center, 10)) continue;

        if (index == 1) changePathColor(p);
        else world.alarm = "Paths only have the Main color!";
    }

    for (Entry& e : world.entries) {
        const Vector2 center = {e.pos.x + TILE_SIZE / 2.0f, e.pos.y + TILE_SIZE / 2.0f};
        if (!CheckCollisionPointCircle(getMouseWorldPos(), center, 10)) continue;

        if (index == 1) changeEntryColor(e);
        else world.alarm = "Paths only have the Main color!";
    }

    for (ATM& a : world.atm) {
        const Vector2 center = {a.pos.x + TILE_SIZE / 2.0f, a.pos.y + TILE_SIZE / 2.0f};
        if (!CheckCollisionPointCircle(getMouseWorldPos(), center, 10)) continue;

        if (index == 1) changeMainATMColor(a);
        else if (index == 2) changeSecondATMColor(a);
        else world.alarm = "ATMs have no seat Color!";
    }

}

void updateBuilding(World& world, BuildState& build) {
    handleKeys(world, build);

    const Vector2 mouse = getMouseWorldPos();
    const Vector2 tile = snapToTile(mouse);

    switch (build.mode) {
    case BuildMode::Path: {
        world.note = "Left click to place path fields (-10$), right click to sell (+5$), shift to place 4";
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            std::vector<Vector2> positions = pathPositions(world);
            const auto before = positions.size();
            std::vector<Vector2> tiles = {tile};
            if (IsKeyDown(KEY_LEFT_SHIFT)) {
                tiles.push_back({tile.x - TILE_SIZE, tile.y});
                tiles.push_back({tile.x - TILE_SIZE, tile.y - TILE_SIZE});
                tiles.push_back({tile.x, tile.y - TILE_SIZE});
            }
            placeTiles(world, positions, {tile}, PATH_PRICE);
            if (positions.size() > before) world.paths.push_back({tile});
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
            const auto end = std::remove_if(world.paths.begin(), world.paths.end(), [&](const Path& p) {
                return p.pos.x == tile.x && p.pos.y == tile.y;
            });
            world.coins += static_cast<int>(world.paths.end() - end) * PATH_RESELL;
            world.paths.erase(end, world.paths.end());
        }
        break;
    }
    case BuildMode::Shop:
        world.note = "Left click to place shop fields (-50$), right click to sell (+25$)";
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                std::vector<Vector2> positions = shopPositions(world);
                const auto before = positions.size();
                placeTiles(world, positions, {tile}, SHOP_PRICE);
                if (positions.size() > before) world.shops.push_back({tile});
            }
            if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
                const auto end = std::remove_if(world.shops.begin(), world.shops.end(), [&](const Shop& s) {
                    return s.pos.x == tile.x && s.pos.y == tile.y;
                });
                world.coins += static_cast<int>(world.shops.end() - end) * SHOP_RESELL;
                world.shops.erase(end, world.shops.end());
            }
        break;

    case BuildMode::Entry:
        world.note = "Left click to place entry fields, right click to sell";
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                std::vector<Vector2> positions = entryPositions(world);
                const auto before = positions.size();
                placeTiles(world, positions, {tile}, ENTRY_PRICE);
                if (positions.size() > before) world.entries.push_back({tile});
            }
            if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
                const auto end = std::remove_if(world.entries.begin(), world.entries.end(), [&](const Entry& e) {
                    return e.pos.x == tile.x && e.pos.y == tile.y;
                });
                world.coins += static_cast<int>(world.entries.end() - end) * ENTRY_RESELL;
                world.entries.erase(end, world.entries.end());
            }
        break;

        case BuildMode::ATM:
    world.note = "Left click to place ATM fields (-100$), right click to sell (+75$$)";
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                std::vector<Vector2> positions = shopPositions(world);
                const auto before = positions.size();
                placeTiles(world, positions, {tile}, ATM_PRICE);
                if (positions.size() > before) world.atm.push_back({tile});
            }
            if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
                const auto end = std::remove_if(world.atm.begin(), world.atm.end(), [&](const ATM& a) {
                    return a.pos.x == tile.x && a.pos.y == tile.y;
                });
                world.coins += static_cast<int>(world.atm.end() - end) * ATM_RESELL;
                world.atm.erase(end, world.atm.end());
            }
    break;

    case BuildMode::Ride: {
        const RideSpec& spec = specOf(build.selected);
        world.note = std::string("Left click to place attractions, right click to sell, Arrow left and right to change selected ride\nCurrent: ")
            + spec.name + " Price: " + std::to_string(spec.price) + "$ Sells for: " + std::to_string(spec.resell) + "$";
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) placeRide(world, build.selected, tile);
        if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) sellRides(world, mouse);
        break;
    }
    case BuildMode::None:
        if (world.note != "Saved!") world.note.clear();
        break;
    }
    if (changingReversed) world.note = "Change the direction of a ride";
}