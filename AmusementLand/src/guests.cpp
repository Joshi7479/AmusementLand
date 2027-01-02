#include "guests.h"

#include "raylib.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <ostream>
#include <queue>
#include <utility>
#include <vector>

#include "render.h"
#include "rides.h"

namespace {

void followRide(Guest& g, const Ride& r) {
    if (r.type == RideType::Swing || r.type == RideType::SwingXL) {
        const Vector2 s = swingSeatPos(r, g.seat);
        g.pos = {s.x - TILE_SIZE / 2.0f, s.y - TILE_SIZE / 2.0f};
        g.target = g.pos;
        return;
    }
    const float angle = r.angle + g.seat * (2.0f * PI / specOf(r.type).capacity);
    const float radius = seatRadiusOf(r);
    g.pos.x = g.ridePos.x + std::cos(angle) * radius - TILE_SIZE / 2.0f;
    g.pos.y = g.ridePos.y + std::sin(angle) * radius - TILE_SIZE / 2.0f;
    g.target = g.pos;
}

bool nextToShop(const World& world, const Guest& g) {

    if (dayCycle == 0) return false;

    for (const Shop& s : world.shops) {
        const bool horizontal = s.pos.y == g.pos.y && std::fabs(s.pos.x - g.pos.x) == TILE_SIZE;
        const bool vertical = s.pos.x == g.pos.x && std::fabs(s.pos.y - g.pos.y) == TILE_SIZE;
        if (horizontal || vertical) return true;
    }
    return false;
}

    bool nextToATM(const World& world, const Guest& g) {

    if (dayCycle == 0) return false;

    for (const ATM& a : world.atm) {
        const bool horizontal = a.pos.y == g.pos.y && std::fabs(a.pos.x - g.pos.x) == TILE_SIZE;
        const bool vertical = a.pos.x == g.pos.x && std::fabs(a.pos.y - g.pos.y) == TILE_SIZE;
        if (horizontal || vertical) return true;
    }
    return false;
}

bool nextToEntry(const World& world, const Guest& g) {

    if (dayCycle == 1) return false;

    for (const Entry& e : world.entries) {
        const bool horizontal = e.pos.y == g.pos.y && std::fabs(e.pos.x - g.pos.x) == TILE_SIZE;
        const bool vertical = e.pos.x == g.pos.x && std::fabs(e.pos.y - g.pos.y) == TILE_SIZE;
        if (horizontal || vertical && g.money <=50) return true;
    }
    return false;
}

bool tryBoard(World& world, Guest& g) {
    const Rectangle rec = {g.pos.x, g.pos.y, TILE_SIZE, TILE_SIZE};

    if (dayCycle == 0) return false;

    for (RideType type : ALL_RIDE_TYPES) {
        for (const Ride& r : world.rides) {
            if (r.type != type || r.phase != 0 || r.breakdown) continue;
            if (!CheckCollisionCircleRec(r.pos, boardRadius(type), rec)) continue;

            const auto occupied = std::count_if(world.guests.begin(), world.guests.end(), [&](const Guest& o) {
                return o.state != GuestState::Walking && o.ridePos.x == r.pos.x && o.ridePos.y == r.pos.y;
            });

            if (occupied < specOf(type).capacity && world.randomInt(0, 1) == 1 && g.money >= specOf(type).incomePerGuest) {
                std::uniform_real_distribution<float> spread(-20.0f, 20.0f);
                g.state = GuestState::ToRide;
                g.ridePos = r.pos;
                g.exitTile = g.pos;
                g.target = {r.pos.x - TILE_SIZE / 2.0f + spread(world.rng),
                            r.pos.y - TILE_SIZE / 2.0f + spread(world.rng)};
                return true;
            }
            break;
        }
    }
    return false;
}
    
constexpr int ATTRACTION_WEIGHT = 4;

using TileKey = std::pair<int, int>;

TileKey tileKey(Vector2 pos) {
    return {static_cast<int>(std::lround(pos.x)), static_cast<int>(std::lround(pos.y))};
}

std::map<TileKey, int> distancesToRides(const World& world, const Guest& g) {
    std::map<TileKey, int> dist;
    for (const Path& p : world.paths) dist[tileKey(p.pos)] = -1;

    std::queue<TileKey> open;
    for (const Path& p : world.paths) {
        const Rectangle rec = {p.pos.x, p.pos.y, TILE_SIZE, TILE_SIZE};
        for (const Ride& r : world.rides) {
            if (r.breakdown || g.money < specOf(r.type).incomePerGuest) continue;
            if (!CheckCollisionCircleRec(r.pos, boardRadius(r.type), rec)) continue;
            dist[tileKey(p.pos)] = 0;
            open.push(tileKey(p.pos));
            break;
        }
    }

    const int tile = static_cast<int>(TILE_SIZE);
    while (!open.empty()) {
        const TileKey current = open.front();
        open.pop();
        const TileKey neighbors[] = {
            {current.first + tile, current.second},
            {current.first - tile, current.second},
            {current.first, current.second + tile},
            {current.first, current.second - tile}
        };
        for (const TileKey& next : neighbors) {
            const auto it = dist.find(next);
            if (it == dist.end() || it->second != -1) continue;
            it->second = dist[current] + 1;
            open.push(next);
        }
    }
    return dist;
}

void chooseNextTile(World& world, Guest& g) {
    const Vector2 neighbors[] = {
        {g.pos.x + TILE_SIZE, g.pos.y},
        {g.pos.x - TILE_SIZE, g.pos.y},
        {g.pos.x, g.pos.y + TILE_SIZE},
        {g.pos.x, g.pos.y - TILE_SIZE}
    };

    std::vector<Vector2> forward;
    std::vector<Vector2> all;
    for (const Vector2& dir : neighbors) {
        for (const Path& p : world.paths) {
            if (p.pos.x != dir.x || p.pos.y != dir.y) continue;
            all.push_back(p.pos);
            if (p.pos.x != g.lastTile.x || p.pos.y != g.lastTile.y) forward.push_back(p.pos);
        }
    }

    g.lastTile = g.pos;

    if (!forward.empty()) {
        std::vector<int> weights(forward.size(), 1);
        if (forward.size() > 1 && dayCycle != 0 && g.cooldown <= 0.0f) {
            std::map<TileKey, int> dist = distancesToRides(world, g);
            const int here = dist[tileKey(g.pos)];
            for (std::size_t i = 0; i < forward.size(); ++i) {
                const int there = dist[tileKey(forward[i])];
                if (there == 0 || (there > 0 && there < here)) weights[i] = ATTRACTION_WEIGHT;
            }
        }

        int total = 0;
        for (int w : weights) total += w;
        int roll = world.randomInt(0, total - 1);
        std::size_t choice = 0;
        while (roll >= weights[choice]) roll -= weights[choice++];
        g.target = forward[choice];
    } else if (!all.empty()) {
        g.target = all.back();
    }
}

void updateGuest(World& world, Guest& g, float simDt) {



    if (g.cooldown > 0.0f) g.cooldown -= simDt;

    if (g.state != GuestState::Walking) {
        const Ride* ride = findRide(world, g.ridePos);
        if (!ride) {
            g.state = GuestState::Walking;
            g.target = g.exitTile;
        } else if (g.state == GuestState::Riding) {
            followRide(g, *ride);
            return;
        }
    }

    if (g.shopCooldown > 0.0f) g.shopCooldown -= simDt;
    if (g.shopWait > 0.0f) {
        g.shopWait -= simDt;
        return;
    }

    const float dx = g.target.x - g.pos.x;
    const float dy = g.target.y - g.pos.y;
    const float dist = std::sqrt(dx * dx + dy * dy);
    const float step = GUEST_SPEED * simDt;

    if (dist > std::max(2.0f, step)) {
        g.pos.x += (dx / dist) * step;
        g.pos.y += (dy / dist) * step;
        return;
    }

    g.pos = g.target;

    if (g.state == GuestState::ToRide) {
        g.state = GuestState::Waiting;
        return;
    }
    if (g.state == GuestState::Waiting) return;

    if (g.shopCooldown <= 0.0f && nextToShop(world, g) && world.randomInt(0, 2) == 0) {
        int shop_price = world.randomInt(5, 10);
        if (g.money < shop_price) {
            return;
        }
        g.shopWait = 2.0f;
        g.shopCooldown = 15.0f;
        world.coins += shop_price;
        g.money -= shop_price;
        return;
    }

    bool cameFromEntry = false;
    for (const Entry& e : world.entries) {
        if (e.pos.x == g.lastTile.x && e.pos.y == g.lastTile.y) cameFromEntry = true;
    }

    if (!cameFromEntry && nextToEntry(world, g) && world.randomInt(0, 10) == 0 && g.money < 50 || dayCycle == 0 && nextToEntry(world, g)) {
        g.leaving = true;
        return;
    }

    if (g.shopCooldown <= 0.0f && nextToATM(world, g) && world.randomInt(0, 2) == 0 && g.money < 70) {
        int atm_money = world.randomInt(150, 300);
        if (g.money < atm_money) {
            return;
        }
        g.shopWait = 2.0f;
        g.shopCooldown = 15.0f;
        world.coins += 2;
        g.money += atm_money;
        std::cout << "ATM was used: " << atm_money << std::endl;
        return;
    }

    if (g.cooldown <= 0.0f && tryBoard(world, g)) return;

    chooseNextTile(world, g);
}

}

void spawnGuests(World& world, float simDt) {
    world.spawnTimer += simDt;

    if (dayCycle == 0) return;
    if (dayCycle == 2) {
        if (world.randomInt(0, 2) == 0) return;
    }

    if (world.spawnTimer < SPAWN_INTERVAL) return;
    if (static_cast<int>(world.guests.size()) >= world.guestLimit()) return;

    if (!world.entries.empty() && world.randomInt(0, 3) == 1) {
        int startpos = world.randomInt(0, world.entries.size() - 1);
        const Vector2 start = {world.entries[startpos].pos.x, world.entries[startpos].pos.y };
        world.guests.push_back({start, start, start});
        world.coins += ENTRY_FEE;
        guestCount++;
    }
    world.spawnTimer = 0.0f;
}

void updateGuests(World& world, float simDt) {
    for (Guest& g : world.guests) {
        if (g.money == 1000) g.money = world.randomInt(150, 350);
    }

    for (Guest& g : world.guests) updateGuest(world, g, simDt);

    world.guests.erase(
        std::remove_if(world.guests.begin(), world.guests.end(),
                       [](const Guest& g) { return g.leaving; }),
        world.guests.end());
}

void distanceToRide(World& world, Guest& guest) {
    Vector2 nextRide;
    Vector2 ride;
    if (world.guests.empty()) return;
    for (Ride& r : world.rides) {
        ride = {r.pos.x - guest.pos.x, r.pos.y - guest.pos.y};

    }
}