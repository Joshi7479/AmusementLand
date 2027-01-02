#pragma once
#include "types.h"

inline constexpr float TILE_SIZE = 20.0f;

inline constexpr int PATH_PRICE = 10;
inline constexpr int PATH_RESELL = 5;
inline constexpr int SHOP_PRICE = 50;
inline constexpr int SHOP_RESELL = 25;
inline constexpr int ENTRY_PRICE = 50;
inline constexpr int ENTRY_RESELL = 25;
inline constexpr int ENTRY_FEE = 10;
inline constexpr int ATM_PRICE = 10;
inline constexpr int ATM_RESELL = 10;
inline constexpr int ATM_FEE = 5;

inline constexpr int BASE_MAX_GUESTS = 20;
inline constexpr int GUESTS_PER_STAR = 2;
inline constexpr float GUEST_SPEED = 30.0f;
inline constexpr float SPAWN_INTERVAL = 2.0f;

inline constexpr float BREAKDOWN_START_DELAY = 30.0f;
inline constexpr float BREAKDOWN_MIN_GAP = 45.0f;
inline constexpr float ALARM_DURATION = 3.0f;

struct RideSpec {
    const char* name;
    const char* breakdownText;
    int price;
    int resell;
    int capacity;
    int incomePerGuest;
    int repairCost;
    float seatRadius;
    float outerRadius;
    float duration;
    float maxWait;
    bool pulsing; 
    Color seatColor;
    bool fast = false;
};

inline constexpr RideSpec RIDE_SPECS[RIDE_TYPE_COUNT] = {
    {"Merry-go-round",
     "A merry-go-round has a breakdown! Repair it with a middle click (-5$)!",
     160, 120, 4, 5, 5, 30.0f, 40.0f, 10.0f, 10.0f, false, ORANGE},
    {"Merry-go-round XL",
     "A merry-go-round XL has a breakdown! Repair it with a middle click (-10$)!",
     300, 240, 8, 10, 10, 50.0f, 60.0f, 11.0f, 15.0f, false, GREEN},
    {"Special merry-go-round",
     "A special merry-go-round has a breakdown! Repair it with a middle click (-15$)!",
     360, 300, 8, 14, 15, 50.0f, 60.0f, 12.0f, 10.0f, true, BLUE},
    {"Special merry-go-round XL",
     "A special merry-go-round XL has a breakdown! Repair it with a middle click (-20$)!",
     450, 380, 16, 18, 20, 70.0f, 80.0f, 11.0f, 15.0f, true, GREEN},
    {"Fast merry-go-round",
     "A fast merry-go-round has a breakdown! Repair it with a middle click (-20$)!",
     330, 280, 8, 12, 25, 30.0f, 40.0f, 14.0f, 10.0f, false, BLACK, true},
 {"Fast merry-go-round XL",
     "A fast merry-go-round XL has a breakdown! Repair it with a middle click (-20$)!",
     400, 350, 16, 16, 25, 70.0f, 80.0f, 14.0f, 15.0f, false, BLACK, true},
    {"Swing",
    "",
    140, 100, 4, 6, 5, 30.0f, 40.0f, 9.0f, 10.0f, false, LIME},
    {"SwingXL",
    "",
    240, 190, 8, 10, 5, 60.0f, 80.0f, 14.0f, 15.0f, false, LIME},
};

inline const RideSpec& specOf(RideType type) {
    return RIDE_SPECS[static_cast<int>(type)];
}

inline float blockRadius(RideType type) { return specOf(type).outerRadius - 1.0f; }
inline float boardRadius(RideType type) { return specOf(type).outerRadius + 2.0f; }