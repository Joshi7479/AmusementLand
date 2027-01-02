#include "world.h"

void World::setAlarm(const char* text) {
    alarm = text;
    alarmTimer = 0.0f;
}

void World::updateAlarm(float dt) {
    if (alarm.empty()) return;

    alarmTimer += dt;
    if (alarmTimer >= ALARM_DURATION) {
        alarm.clear();
        alarmTimer = 0.0f;
    }
}

int World::guestLimit() const {
    return BASE_MAX_GUESTS + parkStars * GUESTS_PER_STAR;
}

int World::randomInt(int min, int max) {
    std::uniform_int_distribution<> dist(min, max);
    return dist(rng);
}