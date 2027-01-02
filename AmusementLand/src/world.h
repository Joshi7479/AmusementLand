#pragma once
#include <random>
#include <string>
#include <vector>
#include "config.h"
#include "types.h"

struct World {
    std::vector<Path> paths;
    std::vector<Entry> entries;
    std::vector<Shop> shops;
    std::vector<Ride> rides;
    std::vector<Guest> guests;
    std::vector<ATM> atm;

    int coins = 500;
    int parkStars = 0;
    int gameSpeed = 1;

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
    int biome;
    bool sandbox = false;
};
