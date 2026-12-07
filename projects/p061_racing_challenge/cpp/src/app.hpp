#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_DRIVERS = 16;
const int MAX_SNAPSHOTS = 32;
const int NO_TIME = -1;
const int DEFAULT_RANK_LIMIT = 64;

struct TrackRow {
    std::string id;
    int base_ms;
    int hazard_bp;
};

struct VehicleRow {
    std::string id;
    int pace;
    int power;
    int capacity;
};

struct Driver {
    std::string id;
    std::string vehicle;
    int skill;
    int consistency;
    int boost;
    int runs;
    int best_total;
    int best_lap;
    int clean_laps;
};

struct Snapshot {
    std::string track;
    int laps;
    std::vector<Driver> drivers;
};

struct Garage {
    std::string track;
    int laps;
    std::vector<Driver> drivers;
    std::vector<Snapshot> snapshots;

    Garage() : track(""), laps(0) {}

    bool hasRace() const {
        return !track.empty();
    }
};

struct SimResult {
    int total;
    int best;
    int clean;
    int energy;
};

struct RankRow {
    int total;
    std::string id;
    int lap;
};

namespace parser {
std::vector<std::string> tokenize(const std::string &line);
bool parseInt(const std::string &text, int low, int high, int &out);
bool parseId(const std::string &text, std::size_t limit, std::string &out);
bool parseTrack(const std::string &text, std::string &out);
bool parseVehicle(const std::string &text, std::string &out);
}

namespace store {
bool trackRow(const std::string &name, TrackRow &out);
bool vehicleRow(const std::string &name, VehicleRow &out);
Driver newDriver(const std::string &id, const std::string &vehicle, int skill,
                 int consistency);
Garage newGarage();
Driver *findDriver(Garage &garage, const std::string &id);
bool removeDriver(Garage &garage, const std::string &id);
}

namespace history {
void push(Garage &garage);
std::string undo(Garage &garage);
std::size_t depth(const Garage &garage);
}

namespace mutations {
std::string doInit(Garage &garage, const std::vector<std::string> &tokens);
std::string doAdd(Garage &garage, const std::vector<std::string> &tokens);
std::string doTune(Garage &garage, const std::vector<std::string> &tokens);
std::string doBoost(Garage &garage, const std::vector<std::string> &tokens);
std::string doRun(Garage &garage, const std::vector<std::string> &tokens);
std::string doDrop(Garage &garage, const std::vector<std::string> &tokens);
SimResult simulateLaps(const TrackRow &track, const VehicleRow &row,
                       const Driver &drv, int laps);
}

namespace query {
std::string doQuery(const Garage &garage, const std::vector<std::string> &tokens);
}

namespace ranking {
std::vector<RankRow> collect(const Garage &garage);
std::string doRank(const Garage &garage, const std::vector<std::string> &tokens);
}

namespace analytics {
std::string doStats(const Garage &garage, const std::vector<std::string> &tokens);
}

#endif
