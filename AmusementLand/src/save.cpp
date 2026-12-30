#include "save.h"
#include "render.h"
#include "color.h"

#include <cstddef>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>

namespace {

    void writeTiles(std::ofstream& out, const std::vector<Vector2>& tiles) {
        out << tiles.size() << "\n";
        for (const Vector2& t : tiles) out << t.x << " " << t.y << "\n";
    }

    void writeRides(std::ofstream& out, const std::vector<Ride>& rides, RideType type) {
        std::size_t count = 0;
        for (const Ride& r : rides) {
            if (r.type == type) count++;
        }

        out << count << "\n";
        for (const Ride& r : rides) {
            if (r.type != type) continue;
            out << r.pos.x << " " << r.pos.y << " "
                << static_cast<unsigned int>(ColorToInt(r.mainColor)) << " "
                << static_cast<unsigned int>(ColorToInt(r.secondColor)) << " "
                << static_cast<unsigned int>(ColorToInt(r.seatColor)) << " "
                << r.mainColorIndex << " " << r.secondColorIndex << " " << r.seatColorIndex << "\n";
        }
    }

    void readRides(std::ifstream& in, std::vector<Ride>& rides, RideType type) {
        std::size_t n = 0;
        in >> n;
        for (std::size_t i = 0; i < n; i++) {
            std::string line;
            if (!std::getline(in >> std::ws, line)) return;
            std::istringstream data(line);

            Ride r{type, {}};
            if (!(data >> r.pos.x >> r.pos.y)) return;

            unsigned int mainValue, secondValue, seatValue;
            int mainIndex, secondIndex, seatIndex;
            if (data >> mainValue >> secondValue >> seatValue >> mainIndex >> secondIndex >> seatIndex) {
                r.mainColor = GetColor(mainValue);
                r.secondColor = GetColor(secondValue);
                r.seatColor = GetColor(seatValue);
                r.mainColorIndex = mainIndex;
                r.secondColorIndex = secondIndex;
                r.seatColorIndex = seatIndex;
            }
            rides.push_back(r);
        }
    }

    void readTiles(std::ifstream& in, std::vector<Vector2>& tiles) {
        std::size_t n = 0;
        in >> n;
        for (std::size_t i = 0; i < n; i++) {
            Vector2 t;
            if (!(in >> t.x >> t.y)) return;
            tiles.push_back(t);
        }
    }

}

void rememberPark(const std::string& name) {
    std::ofstream out(LAST_PARK_FILE);
    out << name;
}

void saveGame(const World& world, const std::string& name) {
    rememberPark(name);
    int time = totalTicks;

    std::ofstream out(name + ".amusave");
    out << world.coins << " " << world.parkstars << "\n";
    writeTiles(out, world.paths);
    writeTiles(out, world.entries);
    writeTiles(out, world.shops);
    writeTiles(out, world.atm);
    for (RideType type : ALL_RIDE_TYPES) writeRides(out, world.rides, type);
    out << time;
}

void loadGame(World& world, const std::string& name) {
    std::ifstream in(name + ".amusave");
    if (!in) return;

    in >> world.coins >> world.parkstars;
    readTiles(in, world.paths);
    readTiles(in, world.entries);
    readTiles(in, world.shops);
    readTiles(in, world.atm);

    world.rides.clear();
    for (RideType type : ALL_RIDE_TYPES) readRides(in, world.rides, type);

    in >> totalTicks;
}