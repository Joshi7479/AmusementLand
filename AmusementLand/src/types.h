#pragma once
#include "raylib.h"

enum class RideType { Small, Large, Special, SpecialXL, Fast, FastXL, Swing, SwingXL };

inline constexpr int RIDE_TYPE_COUNT = 8;
inline constexpr RideType ALL_RIDE_TYPES[] = {
    RideType::Small, RideType::Large, RideType::Special, RideType::SpecialXL,
    RideType::Swing, RideType::SwingXL, RideType::Fast, RideType::FastXL,
};

enum class GuestState {
    Walking, 
    ToRide,
    Waiting,
    toExit,
    Riding
};

struct Guest {
    Vector2 pos;
    Vector2 target;
    Vector2 lastTile;
    GuestState state = GuestState::Walking;
    Vector2 ridePos = {0, 0};
    Vector2 exitTile = {0, 0};
    int seat = 0;
    float cooldown = 0.0f;
    float shopWait = 0.0f;
    float shopCooldown = 0.0f;
    bool leaving = false;
    int money = 1000;
};

struct Ride {
    RideType type;
    Vector2 pos;
    float angle = 0.0f;
    float timer = 0.0f;
    float breakdownTimer = 0.0f;
    int phase = 0;
    bool breakdown = false;
    int profit = 0;
    Color seatColor;
    Color mainColor;
    Color secondColor = BLANK;
    int mainColorIndex = 0;
    int secondColorIndex = 0;
    int seatColorIndex = 0;
    bool reversed = false;
};

struct Shop {
    Vector2 pos;
    Color primaryColor;
    Color secondaryColor;
    int primaryColorIndex = 0;
    int secondaryColorIndex = 0;
};

struct Path {
    Vector2 pos;
    Color primaryColor;
    int primaryColorIndex = 0;
};

struct Entry {
    Vector2 pos;
    Color primaryColor;
    int primaryColorIndex = 0;
};

struct ATM {
    Vector2 pos;
    Color primaryColor;
    Color secondaryColor;
    int primaryColorIndex = 0;
    int secondaryColorIndex = 0;
};