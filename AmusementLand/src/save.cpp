#include "save.h"
#include "render.h"
#include "color.h"
#include "menu.h"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <vector>
#include <sstream>
#include <string>

namespace {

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
                << r.mainColorIndex << " " << r.secondColorIndex << " " << r.seatColorIndex << " "
                << r.reversed << "\n";
        }
    }

    void writeShops(std::ofstream& out, const std::vector<Shop>& shops) {
        std::size_t count = 0;

        for (const Shop& s : shops) {
            count++;
        }

        out << count << "\n";
        for (const Shop& s : shops) {
            out << s.pos.x << " " << s.pos.y << " "
                << static_cast<unsigned int>(ColorToInt(s.primaryColor)) << " "
                << static_cast<unsigned int>(ColorToInt(s.secondaryColor)) << " "
                << s.primaryColorIndex << " " << s.secondaryColorIndex << " " << "\n";
        }
    }

    void writePaths(std::ofstream& out, const std::vector<Path>& paths) {
        std::size_t count = 0;

        for (const Path& p : paths) {
            count++;
        }

        out << count << "\n";
        for (const Path& p : paths) {
            out << p.pos.x << " " << p.pos.y << " "
                << static_cast<unsigned int>(ColorToInt(p.primaryColor)) << " "
                << p.primaryColorIndex << " " << "\n";
        }
    }

    void writeEntries(std::ofstream& out, const std::vector<Entry>& entries) {
        std::size_t count = 0;

        for (const Entry& e : entries) {
            count++;
        }

        out << count << "\n";
        for (const Entry& e : entries) {
            out << e.pos.x << " " << e.pos.y << " "
                << static_cast<unsigned int>(ColorToInt(e.primaryColor)) << " "
                << e.primaryColorIndex << " " << "\n";
        }
    }

    void writeATMs(std::ofstream& out, const std::vector<ATM>& atms) {
        std::size_t count = 0;

        for (const ATM& a : atms) {
            count++;
        }

        out << count << "\n";
        for (const ATM& a : atms) {
            out << a.pos.x << " " << a.pos.y << " "
                << static_cast<unsigned int>(ColorToInt(a.primaryColor)) << " "
                << static_cast<unsigned int>(ColorToInt(a.secondaryColor)) << " "
                << a.primaryColorIndex << " " << a.secondaryColorIndex << " " << "\n";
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
            bool reversed = false;
            if (data >> reversed) r.reversed = reversed;
            rides.push_back(r);
        }
    }

    void readShops(std::ifstream& in, std::vector<Shop>& shops) {
        std::size_t n = 0;
        in >> n;
        for (std::size_t i = 0; i < n; i++) {
            std::string line;
            if (!std::getline(in >> std::ws, line)) return;
            std::istringstream data(line);

            Shop s{{}};
            if (!(data >> s.pos.x >> s.pos.y)) return;

            unsigned int mainValue, secondValue;
            int mainIndex, secondIndex;
            if (data >> mainValue >> secondValue >> mainIndex >> secondIndex) {
                s.primaryColor = GetColor(mainValue);
                s.secondaryColor = GetColor(secondValue);
                s.primaryColorIndex = mainIndex;
                s.secondaryColorIndex = secondIndex;
            }
            shops.push_back(s);
        }
    }

    void readPaths(std::ifstream& in, std::vector<Path>& paths) {
        std::size_t n = 0;
        in >> n;
        for (std::size_t i = 0; i < n; i++) {
            std::string line;
            if (!std::getline(in >> std::ws, line)) return;
            std::istringstream data(line);

            Path p{{}};
            if (!(data >> p.pos.x >> p.pos.y)) return;

            unsigned int mainValue;
            int mainIndex;
            if (data >> mainValue >> mainIndex) {
                p.primaryColor = GetColor(mainValue);
                p.primaryColorIndex = mainIndex;
            }
            paths.push_back(p);
        }
    }

    void readEntries(std::ifstream& in, std::vector<Entry>& entries) {
        std::size_t n = 0;
        in >> n;
        for (std::size_t i = 0; i < n; i++) {
            std::string line;
            if (!std::getline(in >> std::ws, line)) return;
            std::istringstream data(line);

            Entry e{{}};
            if (!(data >> e.pos.x >> e.pos.y)) return;

            unsigned int mainValue;
            int mainIndex;
            if (data >> mainValue >> mainIndex) {
                e.primaryColor = GetColor(mainValue);
                e.primaryColorIndex = mainIndex;
            }
            entries.push_back(e);
        }
    }

    void readATMs(std::ifstream& in, std::vector<ATM>& atms) {
        std::size_t n = 0;
        in >> n;
        for (std::size_t i = 0; i < n; i++) {
            std::string line;
            if (!std::getline(in >> std::ws, line)) return;
            std::istringstream data(line);

            ATM a{{}};
            if (!(data >> a.pos.x >> a.pos.y)) return;

            unsigned int mainValue, secondValue;
            int mainIndex, secondIndex;
            if (data >> mainValue >> secondValue >> mainIndex >> secondIndex) {
                a.primaryColor = GetColor(mainValue);
                a.secondaryColor = GetColor(secondValue);
                a.primaryColorIndex = mainIndex;
                a.secondaryColorIndex = secondIndex;
            }
            atms.push_back(a);
        }
    }

}

void rememberPark(const std::string& name) {
    std::ofstream out(LAST_PARK_FILE);
    out << name;
    std::ofstream fpsOut("fps.amusetting");
    fpsOut << maxFPS;
}

void saveGame(const World& world, const std::string& name) {
    rememberPark(name);
    int time = totalTicks;

    std::ofstream out("parks/" + name + ".amusave");
    out << world.coins << " " << world.parkStars << "\n";
    writePaths(out, world.paths);
    writeEntries(out, world.entries);
    writeShops(out, world.shops);
    writeATMs(out, world.atm);
    for (RideType type : ALL_RIDE_TYPES) writeRides(out, world.rides, type);
    out << time << " " << world.sandbox << "\n";
    std::cout << "Game saved successfully!" << std::endl;
}

void loadGame(World& world, const std::string& name) {
    std::ifstream in("parks/" + name + ".amusave");
    if (!in) {
        newPark = true;
        return;
    }

    in >> world.coins >> world.parkStars;
    readPaths(in, world.paths);
    readEntries(in, world.entries);
    readShops(in, world.shops);
    readATMs(in, world.atm);

    world.rides.clear();
    for (RideType type : ALL_RIDE_TYPES) readRides(in, world.rides, type);

    in >> totalTicks;
    in >> world.sandbox;
    sandbox = world.sandbox;
}