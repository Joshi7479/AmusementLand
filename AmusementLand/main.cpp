#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include <vector>
#include <cmath>
#include <algorithm>
#include <charconv>
#include <iostream>
#include <ostream>
#include <string>
#include <random>
#include <fstream>

int main() {
    std::string resolution = "";
    int resolutionX = 1920;
    int resolutionY = 1080;
    std::ifstream resin("resolution.amusetting");
    if (resin) {
        std::getline(resin, resolution);
        if (resolution.empty()) {
            resolutionX = 1280;
            resolutionY = 720;
        } else if (resolution == "720p") {
            resolutionX = 1280;
            resolutionY = 720;
        } else if (resolution == "1080p") {
            resolutionX = 1920;
            resolutionY = 1080;
        }
    }
    InitWindow(resolutionX, resolutionY, "AmusementLand");
    SetTargetFPS(60);

    char textBuffer[64] = "name";
    bool textBoxEditMode = true;

    std::string lastpark = "";
    std::string name = "mypark";
    Rectangle nameedit = { 280, 180, 240, 40 };

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(SKYBLUE);

        if (GuiTextBox(nameedit, textBuffer, 64, textBoxEditMode)) {
            textBoxEditMode = !textBoxEditMode;
        }

        DrawText("TAB to continue your last park or enter park name to enter or create a park\nF1 to change resolution (supported are 720p and 1080p), restart needed!", 10, 20, 20, BLACK);
        DrawText(TextFormat("Resolution: %s", resolution.empty() ? "720p" : resolution.c_str()), 10, 70, 20, BLACK);
        EndDrawing();

        name = textBuffer;

        if (name.empty() || name == "name") {
            textBuffer[0] = '\0';
        }

        if (IsKeyPressed(KEY_TAB)) {
            std::ifstream in("lastpark.amusetting");
            if (in) {
                std::getline(in, lastpark);
                if (!lastpark.empty()) name = lastpark;
            }
            break;
        }

        if (IsKeyPressed(KEY_F1)) {
            resolution = (resolution == "720p") ? "1080p" : "720p";
            std::cout << "Resolution: " << resolution << std::endl;
            std::ofstream lp("resolution.amusetting");
            lp << resolution;
        }

        if (!textBoxEditMode && IsKeyPressed(KEY_ENTER)) break;
    }
    if (WindowShouldClose()) { CloseWindow(); return 0; }

    std::replace(name.begin(), name.end(), ' ', '_');
    std::replace(name.begin(), name.end(), '/', '\\');

    lastpark = name;
    {
        std::ofstream lp("lastpark.txt");
        lp << lastpark;
    }

    struct Guest {
        Vector2 pos;
        Vector2 target;
        Vector2 lastTile;
        int state = 0;
        Vector2 ridePos = {0, 0};
        Vector2 exitTile = {0, 0};
        int seat = 0;
        float cooldown = 0.0f;
    };

    struct Ride {
        Vector2 pos;
        float angle = 0.0f;
        float timer = 0.0f;
        float breakdownTimer = 0.0f;
        int phase = 0;
        bool breakdown = false;
    };

    std::vector<Vector2> paths;
    std::vector<Vector2> bigpaths;
    std::vector<Ride> rideone;
    std::vector<Vector2> entries;
    std::vector<Guest> guests;
    std::vector<Vector2> shopone;

    bool bigtiles;
    bool pathmode = false;
    bool ridemode = false;
    bool shopmode = false;
    bool entrymode = false;
    bool activealarm = false;
    bool spawnnewguest = false;
    bool saving = false;
    float tileSize = 20.0f;
    float alarmTimer = 0.0f;
    float spawnTimer = 0.0f;
    float rideRadius = 50.0f;
    float breakdownCooldown = 30.0f;
    const float breakdownMinGap = 45.0f;
    const float rideOuter = 60.0f;
    const float blockRadius = rideOuter - 1.0f;
    const float boardRadius = rideOuter + 2.0f;
    const int rideCapacity = 4;
    const int rideIncomePerGuest = 5;
    const float rideDuration = 5.0f;
    const float rideMaxWait = 10.0f;
    int coins = 500;
    int pathtilesone;
    int pathtilestwo;
    int entriesone;
    int entriestwo;
    int ridetilesone;
    int ridetilestwo;
    int shoptilesone;
    int shoptilestwo;
    int priceperpath;
    int spawnguest;
    int guestcount = 0;
    int maxguests = 20;
    int parkstars = 0;

    std::string alarm = "";
    std::string note = "";
    lastpark = name;
    std::random_device rd;
    std::mt19937 gen(rd());

    auto setAlarm = [&](const char* text) {
        alarm = text;
        alarmTimer = 0.0f;
        activealarm = true;
    };

    auto tileHitsRide = [&](Vector2 t) {
        Rectangle rec = {t.x, t.y, tileSize, tileSize};
        for (const Ride& r : rideone) {
            if (CheckCollisionCircleRec(r.pos, blockRadius, rec)) return true;
        }
        return false;
    };

    auto findRide = [&](Vector2 p) {
        for (size_t i = 0; i < rideone.size(); i++) {
            if (rideone[i].pos.x == p.x && rideone[i].pos.y == p.y) return (int)i;
        }
        return -1;
    };
    
    auto saveGame = [&]() {
        std::ofstream out(name + ".amusave");
        std::ofstream lastpark_out("lastpark.amusetting");

        lastpark_out << lastpark;

        out << coins << " " << parkstars << "\n";

        out << paths.size() << "\n";
        for (const Vector2& p : paths) out << p.x << " " << p.y << "\n";

        out << entries.size() << "\n";
        for (const Vector2& e : entries) out << e.x << " " << e.y << "\n";

        out << shopone.size() << "\n";
        for (const Vector2& s : shopone) out << s.x << " " << s.y << "\n";

        out << rideone.size() << "\n";
        for (const Ride& r : rideone) out << r.pos.x << " " << r.pos.y << "\n";
    };

    std::cout << "Park name: " + name << std::endl;
    std::ifstream in(name + ".amusave");
    if (in) {
        size_t n;

        in >> coins >> parkstars;

        in >> n;
        for (size_t i = 0; i < n && in; i++) {
            Vector2 p;
            in >> p.x >> p.y;
            paths.push_back(p);
        }

        in >> n;
        for (size_t i = 0; i < n && in; i++) {
            Vector2 e;
            in >> e.x >> e.y;
            entries.push_back(e);
        }

        in >> n;
        for (size_t i = 0; i < n && in; i++) {
            Vector2 s;
            in >> s.x >> s.y;
            shopone.push_back(s);
        }

        in >> n;
        for (size_t i = 0; i < n && in; i++) {
            Ride r;
            in >> r.pos.x >> r.pos.y;
            rideone.push_back(r);
        }
    }
    in.close();

    while (!WindowShouldClose()) {

        Vector2 mousePos = GetMousePosition();
        float dt = GetFrameTime();

        Vector2 snappedPos = {
            std::floor(mousePos.x / tileSize) * tileSize,
            std::floor(mousePos.y / tileSize) * tileSize
        };

        bigtiles = IsKeyDown(KEY_LEFT_SHIFT);
        bool ctrlDown = IsKeyDown(KEY_LEFT_CONTROL);

        if (IsKeyReleased(KEY_P)) {
            entrymode = false;
            ridemode = false;
            shopmode = false;
            pathmode = !pathmode;
        }

        if (IsKeyReleased(KEY_R)) {
            entrymode = false;
            pathmode = false;
            shopmode = false;
            ridemode = !ridemode;
        }

        if (IsKeyReleased(KEY_E)) {
            ridemode = false;
            pathmode = false;
            shopmode = false;
            entrymode = !entrymode;
        }

        if (IsKeyReleased(KEY_S) && !ctrlDown) {
            ridemode = false;
            pathmode = false;
            entrymode = false;
            shopmode = !shopmode;
        }

        if (pathmode) {
            note = "Left click to place path fields (-10$), right click to sell (+5$), shift to place 4";
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                bool alreadyExists = false;
                for (const Vector2& p : paths) {
                    if (bigtiles) {
                        if ((p.x == snappedPos.x - 20 && p.y == snappedPos.y - 20) || (p.x == snappedPos.x - 20 && p.y == snappedPos.y) || (p.x == snappedPos.x && p.y == snappedPos.y - 20)) {
                            alreadyExists = true;
                            break;
                        }
                    }
                    if (p.x == snappedPos.x && p.y == snappedPos.y) {
                        alreadyExists = true;
                        break;
                    }
                }
                for (const Vector2& e : entries) {
                    if (bigtiles) {
                        if ((e.x == snappedPos.x - 20 && e.y == snappedPos.y - 20) || (e.x == snappedPos.x - 20 && e.y == snappedPos.y) || (e.x == snappedPos.x && e.y == snappedPos.y - 20)) {
                            alreadyExists = true;
                            break;
                        }
                    }
                    if (e.x == snappedPos.x && e.y == snappedPos.y) {
                        alreadyExists = true;
                        break;
                    }
                }
                for (const Vector2& s : shopone) {
                    if (bigtiles) {
                        if ((s.x == snappedPos.x - 20 && s.y == snappedPos.y - 20) || (s.x == snappedPos.x - 20 && s.y == snappedPos.y) || (s.x == snappedPos.x && s.y == snappedPos.y - 20)) {
                            alreadyExists = true;
                            break;
                        }
                    }
                    if (s.x == snappedPos.x && s.y == snappedPos.y) {
                        alreadyExists = true;
                        break;
                    }
                }
                bool blockedByRide = tileHitsRide(snappedPos);
                if (bigtiles) {
                    blockedByRide = blockedByRide
                        || tileHitsRide({snappedPos.x - 20, snappedPos.y})
                        || tileHitsRide({snappedPos.x - 20, snappedPos.y - 20})
                        || tileHitsRide({snappedPos.x, snappedPos.y - 20});
                }

                if (blockedByRide) {
                    setAlarm("Not enough space.");
                } else if (!alreadyExists) {
                    if (bigtiles) {
                        priceperpath = 40;
                    } else {
                        priceperpath = 10;
                    }
                    if (coins >= priceperpath) {
                        if (bigtiles) {
                            Vector2 rectone = {snappedPos.x - 20, snappedPos.y};
                            Vector2 recttwo = {snappedPos.x - 20, snappedPos.y - 20};
                            Vector2 rectthree = {snappedPos.x, snappedPos.y - 20};
                            paths.push_back(rectone);
                            paths.push_back(recttwo);
                            paths.push_back(rectthree);
                        }
                        paths.push_back(snappedPos);
                        coins -= priceperpath;
                    } else {
                        setAlarm("Not enough coins.");
                    }
                }
            }

            if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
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

        if (shopmode) {
            note = "Left click to place shop fields (-50$), right click to sell (+25$)";
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                bool alreadyExists = false;
                for (const Vector2& s : shopone) {
                    if (s.x == snappedPos.x && s.y == snappedPos.y) {
                        alreadyExists = true;
                        break;
                    }
                }
                for (const Vector2& e : entries) {
                    if (e.x == snappedPos.x && e.y == snappedPos.y) {
                        alreadyExists = true;
                        break;
                    }
                }
                for (const Vector2& p : paths) {
                    if (p.x == snappedPos.x && p.y == snappedPos.y) {
                        alreadyExists = true;
                        break;
                    }
                }

                bool blockedByRide = tileHitsRide(snappedPos);

                if (blockedByRide) {
                    setAlarm("Not enough space.");
                } else if (!alreadyExists) {
                    if (coins >= 50) {
                        shopone.push_back(snappedPos);
                        coins -= 50;
                    } else {
                        setAlarm("Not enough coins.");
                    }
                }
            }

            if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
                shoptilesone = shopone.size();
                shopone.erase(
                    std::remove_if(shopone.begin(), shopone.end(), [&](const Vector2& s) {
                        return s.x == snappedPos.x && s.y == snappedPos.y;
                    }),
                    shopone.end()
                );
                shoptilestwo = shopone.size();
                coins += (shoptilesone - shoptilestwo) * 25;
            }
        }

        if (entrymode) {
            note = "Left click to place entry fields, right click to sell";
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                bool alreadyExists = false;
                for (const Vector2& e : entries) {
                    if (e.x == snappedPos.x && e.y == snappedPos.y) {
                        alreadyExists = true;
                        break;
                    }
                }
                for (const Vector2& p : paths) {
                    if (p.x == snappedPos.x && p.y == snappedPos.y) {
                        alreadyExists = true;
                        break;
                    }
                }
                for (const Vector2& s : shopone) {
                    if (s.x == snappedPos.x && s.y == snappedPos.y) {
                        alreadyExists = true;
                        break;
                    }
                }

                if (tileHitsRide(snappedPos)) {
                    setAlarm("Not enough space.");
                } else if (!alreadyExists) {
                    if (coins >= 50) {
                        entries.push_back(snappedPos);
                        coins -= 50;
                    } else {
                        setAlarm("Not enough coins.");
                    }
                }
            }

            if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
                entriesone = entries.size();
                entries.erase(
                    std::remove_if(entries.begin(), entries.end(), [&](const Vector2& e) {
                        return e.x == snappedPos.x && e.y == snappedPos.y;
                    }),
                    entries.end()
                );
                entriestwo = entries.size();
                coins += (entriesone - entriestwo) * 25;
            }
        }

        if (ridemode) {
            note = "Left click to place attractions (-160$ & +1 Star), right click to sell (+120$ and -1 star)";
            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
                bool blocked = false;
                for (const Vector2& e : entries) {
                    if (CheckCollisionCircleRec(snappedPos, blockRadius, {e.x, e.y, tileSize, tileSize})) {
                        blocked = true;
                        break;
                    }
                }
                if (!blocked) {
                    for (const Vector2& p : paths) {
                        if (CheckCollisionCircleRec(snappedPos, blockRadius, {p.x, p.y, tileSize, tileSize})) {
                            blocked = true;
                            break;
                        }
                    }
                }
                if (!blocked) {
                    for (const Ride& r : rideone) {
                        if (CheckCollisionCircles(snappedPos, blockRadius, r.pos, blockRadius)) {
                            blocked = true;
                            break;
                        }
                    }
                }
                if (!blocked) {
                    for (const Vector2& s : shopone) {
                        if (CheckCollisionCircleRec(snappedPos, blockRadius, {s.x, s.y, tileSize, tileSize})) {
                            blocked = true;
                            break;
                        }
                    }
                }

                if (blocked) {
                    setAlarm("Not enough space.");
                } else if (coins < 160) {
                    setAlarm("Not enough coins.");
                } else {
                    Ride nr;
                    nr.pos = snappedPos;
                    rideone.push_back(nr);
                    coins -= 160;
                    parkstars++;
                }
            }

            if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
                ridetilesone = rideone.size();
                rideone.erase(
                    std::remove_if(rideone.begin(), rideone.end(), [&](const Ride& r) {
                        return CheckCollisionPointCircle(mousePos, r.pos, rideOuter);
                    }),
                    rideone.end()
                );
                ridetilestwo = rideone.size();
                coins += (ridetilesone - ridetilestwo) * 120;
                parkstars--;
            }
        }

        if (ctrlDown && IsKeyPressed(KEY_S)) {
            saving = true;
            saveGame();
            saving = false;
            note = "Saved!";
        }

        if (!ridemode && !pathmode && !entrymode && !shopmode && note != "Saved!" && note != "Fixed!") {
            note = "";
        }

        BeginDrawing();
        ClearBackground(DARKGREEN);

        for (const Vector2& path : paths) {
            DrawRectangleV(path, {tileSize, tileSize}, DARKGRAY);
        }

        for (const Vector2& e : entries) {
            DrawRectangleV(e, {tileSize, tileSize}, BLUE);
        }

        spawnTimer += dt;

        std::uniform_int_distribution<> dis(0, 3);
        std::uniform_int_distribution<> breakdown(0, 29);
        std::uniform_int_distribution<> coinFlip(0, 1);

        if (breakdownCooldown > 0.0f) breakdownCooldown -= dt;
        bool anyBroken = std::any_of(rideone.begin(), rideone.end(), [](const Ride& ride) {
            return ride.breakdown;
        });
        std::uniform_real_distribution<float> spreadDist(-20.0f, 20.0f);
        spawnguest = dis(gen);

        if (spawnTimer >= 2.0f && guestcount < maxguests + 10 * parkstars) {
            if (!entries.empty() && dis(gen) == 1) {
                guests.push_back({entries[0], entries[0], entries[0]});
                coins += 10;
                guestcount++;
            }
            spawnTimer = 0.0f;
        }

        if (activealarm) {
            alarmTimer += dt;
            if (alarmTimer >= 3.0f) {
                alarmTimer = 0.0f;
                activealarm = false;
                alarm = "";
            }
        }

        for (Ride& r : rideone) {
            if (!r.breakdown && r.phase != 0 && breakdownCooldown <= 0.0f) {
                r.breakdownTimer += dt;
                if (r.breakdownTimer >= 1.0f) {
                    r.breakdownTimer = 0.0f;
                    if (breakdown(gen) == 0) {
                        r.breakdown = true;
                        anyBroken = true;
                        breakdownCooldown = breakdownMinGap;
                        std::cout << "A ride has a breakdown!" << std::endl;
                        setAlarm("A ride has a breakdown! Repair it with a middle click (-5$)!");
                    }
                }
            }

            if (r.breakdown) {
                if (!entrymode && !shopmode && !pathmode && !ridemode && IsMouseButtonReleased(MOUSE_BUTTON_MIDDLE) && CheckCollisionPointCircle(mousePos, r.pos, rideOuter)) {
                    r.breakdown = false;
                    r.breakdownTimer = 0.0f;
                    breakdownCooldown = breakdownMinGap;
                    coins -= 5;
                    note = "Fixed!";
                    std::cout << "A breakdown has been resolved!" << std::endl;
                }
                continue;
            }

            r.timer += dt;

            if (r.phase == 0) {
                int walking = 0;
                int seated = 0;
                for (const Guest& g : guests) {
                    if (g.state >= 1 && g.state <= 2 && g.ridePos.x == r.pos.x && g.ridePos.y == r.pos.y) {
                        if (g.state == 1) walking++;
                        else seated++;
                    }
                }

                if (walking == 0 && (seated >= rideCapacity || r.timer >= rideMaxWait)) {
                    int seatCounter = 0;
                    for (Guest& g : guests) {
                        if (g.state == 2 && g.ridePos.x == r.pos.x && g.ridePos.y == r.pos.y) {
                            g.state = 3;
                            g.seat = seatCounter++;
                        }
                    }
                    r.phase = 1;
                    r.timer = 0.0f;
                }
            } else {
                r.angle += 1.5f * dt;
                if (r.timer >= rideDuration) {
                    for (Guest& g : guests) {
                        if (g.state == 3 && g.ridePos.x == r.pos.x && g.ridePos.y == r.pos.y) {
                            coins += rideIncomePerGuest;
                            g.state = 0;
                            g.target = g.exitTile;
                            g.cooldown = 20.0f;
                        }
                    }
                    r.phase = 0;
                    r.timer = 0.0f;
                }
            }
        }

        for (const Ride& r : rideone) {
            DrawCircleV(r.pos, rideOuter, r.breakdown ? RED : YELLOW);
            DrawCircleV(r.pos, 40.0f, LIGHTGRAY);
            for (int i = 0; i < 4; i++) {
                float currentAngle = r.angle + i * (PI / 2.0f);
                float gondolaX = r.pos.x + std::cos(currentAngle) * rideRadius;
                float gondolaY = r.pos.y + std::sin(currentAngle) * rideRadius;

                DrawCircleV({gondolaX, gondolaY}, 10.0f, ORANGE);
            }
        }

        float guestSpeed = 30.0f;

        for (Guest& g : guests) {
            if (g.cooldown > 0.0f) g.cooldown -= dt;

            int rideIdx = (g.state >= 1) ? findRide(g.ridePos) : -1;
            if (g.state >= 1 && rideIdx < 0) {
                g.state = 0;
                g.target = g.exitTile;
            }

            if (g.state == 3) {
                float a = rideone[rideIdx].angle + g.seat * (PI / 2.0f);
                g.pos.x = g.ridePos.x + std::cos(a) * rideRadius - tileSize / 2.0f;
                g.pos.y = g.ridePos.y + std::sin(a) * rideRadius - tileSize / 2.0f;
                g.target = g.pos;
                continue;
            }

            float dx = g.target.x - g.pos.x;
            float dy = g.target.y - g.pos.y;
            float dist = std::sqrt(dx * dx + dy * dy);

            if (dist > 2.0f) {
                g.pos.x += (dx / dist) * guestSpeed * dt;
                g.pos.y += (dy / dist) * guestSpeed * dt;
            } else {
                g.pos = g.target;

                if (g.state == 1) {
                    g.state = 2;
                    continue;
                }
                if (g.state == 2) {
                    continue;
                }

                bool boarded = false;
                if (g.cooldown <= 0.0f) {
                    for (const Ride& r : rideone) {
                        if (r.phase != 0 || r.breakdown) continue;
                        if (!CheckCollisionCircleRec(r.pos, boardRadius, {g.pos.x, g.pos.y, tileSize, tileSize})) continue;

                        int occupied = 0;
                        for (const Guest& o : guests) {
                            if (o.state >= 1 && o.ridePos.x == r.pos.x && o.ridePos.y == r.pos.y) occupied++;
                        }
                        if (occupied < rideCapacity && coinFlip(gen) == 1) {
                            g.state = 1;
                            g.ridePos = r.pos;
                            g.exitTile = g.pos;
                            g.target = {r.pos.x - tileSize / 2.0f + spreadDist(gen),
                                        r.pos.y - tileSize / 2.0f + spreadDist(gen)};
                            boarded = true;
                        }
                        break;
                    }
                }
                if (boarded) continue;

                std::vector<Vector2> possibleDirs = {
                    {g.pos.x + tileSize, g.pos.y},
                    {g.pos.x - tileSize, g.pos.y},
                    {g.pos.x, g.pos.y + tileSize},
                    {g.pos.x, g.pos.y - tileSize}
                };

                std::vector<Vector2> validNeighbors;
                for (const Vector2& dir : possibleDirs) {
                    for (const Vector2& p : paths) {
                        if (p.x == dir.x && p.y == dir.y && !(p.x == g.lastTile.x && p.y == g.lastTile.y)) {
                            validNeighbors.push_back(p);
                        }
                    }
                }

                g.lastTile = g.pos;

                if (!validNeighbors.empty()) {
                    std::uniform_int_distribution<> nextDist(0, validNeighbors.size() - 1);
                    g.target = validNeighbors[nextDist(gen)];
                } else {
                    for (const Vector2& dir : possibleDirs) {
                        for (const Vector2& p : paths) {
                            if (p.x == dir.x && p.y == dir.y) {
                                g.target = p;
                                break;
                            }
                        }
                    }
                }
            }
        }

        for (const Guest& g : guests) {
            DrawCircleV({g.pos.x + tileSize / 2.0f, g.pos.y + tileSize / 2.0f}, 6.0f, SKYBLUE);
        }

        for (const Vector2 s : shopone) {
            DrawRectangle(s.x, s.y, tileSize / 4, tileSize, SKYBLUE);
            DrawRectangle(s.x + tileSize / 4, s.y, tileSize / 4, tileSize, WHITE);
            DrawRectangle(s.x + 2 * (tileSize / 4), s.y, tileSize / 4, tileSize, SKYBLUE);
            DrawRectangle(s.x + 3 * (tileSize / 4), s.y, tileSize / 4, tileSize, WHITE);
        }

        DrawRectangleLinesEx({snappedPos.x, snappedPos.y, tileSize, tileSize}, 1.0f, LIGHTGRAY);
        DrawText(TextFormat("Park name: %s", name.c_str()), 10, 10, 1.0f, LIGHTGRAY);
        DrawText(TextFormat("Guests:%i/%i", guestcount, maxguests), 10, 20, 1.0f, LIGHTGRAY);
        DrawText(TextFormat("--: %i", parkstars), 9, 30, 1.0f, LIGHTGRAY);
        DrawText(TextFormat("/"), 10, 30, 1.0f, LIGHTGRAY);
        DrawText(TextFormat("\\"), 10, 30, 1.0f, LIGHTGRAY);
        DrawText(TextFormat(" |"), 9, 30, 1.0f, LIGHTGRAY);
        DrawText(TextFormat("%i $", coins), 10, 40, 1.0f, LIGHTGRAY);
        DrawText(alarm.c_str(), GetMousePosition().x, GetMousePosition().y - 70.0f, 2.0f, RED);
        DrawText(note.c_str(), GetMousePosition().x, GetMousePosition().y - 50.0f, 2.0f, LIGHTGRAY);
        if (saving) DrawText(TextFormat("Saving..."), 10, 50, 2.0f, RED);
        EndDrawing();
    }

    saveGame();
    CloseWindow();
    return 0;
}
