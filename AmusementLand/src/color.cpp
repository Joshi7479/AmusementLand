
#include "color.h"

#include "types.h"

void changeColor(Ride& r) {
    static const Color colors[] = {BLACK, DARKBLUE, BLUE, LIME, GREEN, DARKGREEN,
                                   YELLOW, ORANGE, RED, PINK, WHITE};
    constexpr int count = sizeof(colors) / sizeof(colors[0]);

    r.colorIndex = (r.colorIndex + 1) % count;
    r.seatColor = colors[r.colorIndex];
}
