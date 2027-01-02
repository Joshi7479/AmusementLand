#include "rides.h"

#include <cmath>
#include <algorithm>

#include "camera.h"
#include "render.h"

namespace {

bool belongsTo(const Guest& g, const Ride& r) {
    return g.ridePos.x == r.pos.x && g.ridePos.y == r.pos.y;
}

    void sendWaitingHome(World& world, Ride& r) {
    for (Guest& g : world.guests) {
        if (g.state == GuestState::Waiting && belongsTo(g, r)) {
            g.state = GuestState::Walking;
            g.target = g.exitTile;
            g.cooldown = 20.0f;
        }
    }
    r.timer = 0.0f;
}

void checkBreakdown(World& world, Ride& r, float simDt) {
    if (r.breakdown || r.phase == 0 || world.breakdownCooldown > 0.0f) return;

    r.breakdownTimer += simDt;
    if (r.breakdownTimer < 1.0f) return;

    r.breakdownTimer = 0.0f;
    if (world.randomInt(0, 29) == 0 && world.gamespeed != 0) {
        r.breakdown = true;
        world.breakdownCooldown = BREAKDOWN_MIN_GAP;
        world.setAlarm(specOf(r.type).breakdownText);
    }
}

void tryRepair(World& world, Ride& r) {
    const RideSpec& spec = specOf(r.type);
    bool type_is_swing = false;
    if (r.type == RideType::Swing || r.type == RideType::SwingXL) type_is_swing = true;
    if (!IsMouseButtonReleased(MOUSE_BUTTON_MIDDLE) && !type_is_swing) return;
    if (!CheckCollisionPointCircle(getMouseWorldPos(), r.pos, spec.outerRadius) && !type_is_swing) return;
    if (world.sandbox) {
        r.breakdown = false;
        r.breakdownTimer = 0.0f;
        world.breakdownCooldown = BREAKDOWN_MIN_GAP;
    }

    r.breakdown = false;
    r.breakdownTimer = 0.0f;
    world.breakdownCooldown = BREAKDOWN_MIN_GAP;
    world.coins -= spec.repairCost;
}

void updateBoarding(World& world, Ride& r) {
    const RideSpec& spec = specOf(r.type);

    int walking = 0;
    int seated = 0;
    for (const Guest& g : world.guests) {
        if (!belongsTo(g, r)) continue;
        if (g.state == GuestState::ToRide) walking++;
        if (g.state == GuestState::Waiting) seated++;
    }

    if (walking > 0 || (seated < spec.capacity && r.timer < spec.maxWait)) return;

    int seat = 0;
    for (Guest& g : world.guests) {
        if (g.state == GuestState::Waiting && belongsTo(g, r)) {
            g.state = GuestState::Riding;
            g.seat = seat++;
        }
    }
    r.phase = 1;
    r.timer = 0.0f;
}

void updateRunning(World& world, Ride& r, float simDt) {

    const RideSpec& spec = specOf(r.type);

    const float speed = (spec.fast) ? 3.0f : 1.5f;

    if (r.reversed) {
        r.angle -= speed * simDt;
    } else {
        r.angle += speed * simDt;
    }
    if (r.timer < spec.duration) return;

    for (Guest& g : world.guests) {
        if (g.state == GuestState::Riding && belongsTo(g, r)) {
            world.coins += spec.incomePerGuest;
            r.profit += spec.incomePerGuest;
            g.money -= spec.incomePerGuest;
            g.state = GuestState::Walking;
            g.target = g.exitTile;
            g.cooldown = 20.0f;
        }
    }
    r.phase = 0;
    r.timer = 0.0f;
}

}

float seatRadiusOf(const Ride& ride) {
    const RideSpec& spec = specOf(ride.type);
    if (!spec.pulsing || ride.phase == 0) return spec.seatRadius;

    const float s = std::sin(2.0f * PI * ride.timer / spec.duration);
    return spec.seatRadius - 20.0f * s * s;
}

float swingAngle(const Ride& r, int seat) {
    if (r.phase == 0) return 0.0f;

    const float duration = specOf(r.type).duration;
    const float staerke = std::clamp(std::min(r.timer, duration - r.timer) / 2.0f, 0.0f, 1.0f);
    return staerke * std::sin(r.angle * 2.0f + seat * 1.3f);
}

Vector2 swingSeatPos(const Ride& r, int seat) {
    const RideSpec& spec = specOf(r.type);
    const float halb = spec.outerRadius;
    const float abstand = 2.0f * halb / spec.capacity;

    return {r.pos.x - halb + abstand * (seat + 0.5f),
            r.pos.y + std::sin(swingAngle(r, seat)) * halb * 0.8f};
}

const Ride* findRide(const World& world, Vector2 pos) {
    for (const Ride& r : world.rides) {
        if (r.pos.x == pos.x && r.pos.y == pos.y) return &r;
    }
    return nullptr;
}

void updateRides(World& world, float simDt, bool canRepair) {
    if (world.breakdownCooldown > 0.0f) world.breakdownCooldown -= simDt;

    for (Ride& r : world.rides) {
        checkBreakdown(world, r, simDt);

        if (r.breakdown) {
            if (canRepair) tryRepair(world, r);
            continue;
        }

        r.timer += simDt;

        if (r.phase == 1) updateRunning(world, r, simDt);
        else if (dayCycle != 0) updateBoarding(world, r);
        else sendWaitingHome(world, r);
    }
}
