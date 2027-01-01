#include "color.h"
#include "types.h"

namespace {

    constexpr Color COLORS[] = {BLACK, DARKBLUE, BLUE, LIME, GREEN, DARKGREEN,
                                YELLOW, ORANGE, RED, DARKBROWN, BROWN, PINK, WHITE};
    constexpr int COLOR_COUNT = sizeof(COLORS) / sizeof(COLORS[0]);

    void cycleColor(Color& color, int& index) {
        index = (index + 1) % COLOR_COUNT;
        color = COLORS[index];
    }

}

void changeMainColor(Ride& r)   { cycleColor(r.mainColor, r.mainColorIndex); }
void changeSecondColor(Ride& r) { cycleColor(r.secondColor, r.secondColorIndex); }
void changeSeatColor(Ride& r)   { cycleColor(r.seatColor, r.seatColorIndex); }
void changeMainShopColor(Shop& s)   { cycleColor(s.primaryColor, s.primaryColorIndex); }
void changeSecondShopColor(Shop& s) { cycleColor(s.secondaryColor, s.secondaryColorIndex); }
void changePathColor(Path& p)   { cycleColor(p.primaryColor, p.primaryColorIndex); }
void changeEntryColor(Entry& e)   { cycleColor(e.primaryColor, e.primaryColorIndex); }
void changeMainATMColor(ATM& a)   { cycleColor(a.primaryColor, a.primaryColorIndex); }
void changeSecondATMColor(ATM& a) { cycleColor(a.secondaryColor, a.secondaryColorIndex); }