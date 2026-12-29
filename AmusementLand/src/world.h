#pragma once
#include <random>
#include <string>
#include <vector>
#include "config.h"
#include "types.h"

struct World {
    std::vector<Vector2> paths;
    std::vector<Vector2> entries;
    std::vector<Vector2> shops;
    std::vector<Ride> rides;
    std::vector<Guest> guests;
    std::vector<Vector2> atm;

    int coins = 500;
    int parkstars = 0;
    int gamespeed = 1;

    float spawnTimer = 0.0f;
    float breakdownCooldown = BREAKDOWN_START_DELAY;

    std::string alarm;
    float alarmTimer = 0.0f;
    std::string note;

    std::mt19937 rng{std::random_device{}()};

    void setAlarm(const char* text);
    void updateAlarm(float dt);
    int guestLimit() const;
    int randomInt(int min, int max);
};
