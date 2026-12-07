#include "app.hpp"

namespace {

const vector<Planet> kPlanets = {
    {1, "Terra", 5, 20, 40},
    {2, "Mars", 8, 35, 60},
    {3, "Kepler", 14, 55, 90},
    {4, "Nova", 21, 80, 130},
    {5, "Orion", 30, 120, 200},
    {6, "Void", 42, 180, 300},
};

const vector<ShipClass> kShips = {
    {"SCOUT", 100, 20, 8},
    {"CRUISER", 250, 45, 20},
    {"HAULER", 180, 60, 5},
    {"DREADNOUGHT", 600, 120, 55},
};

const vector<Tech> kTechs = {
    {"PROPULSION", 60, 2},
    {"WEAPONS", 90, 3},
    {"SHIELDS", 75, 15},
};

}  // namespace

const vector<Planet> &planetCatalog() {
    return kPlanets;
}

const vector<ShipClass> &shipCatalog() {
    return kShips;
}

const vector<Tech> &techCatalog() {
    return kTechs;
}

const Planet *findPlanet(int pid) {
    for (size_t i = 0; i < kPlanets.size(); ++i) {
        if (kPlanets[i].id == pid) {
            return &kPlanets[i];
        }
    }
    return nullptr;
}

const ShipClass *findShipClass(int cls) {
    if (cls < 0 || cls >= static_cast<int>(kShips.size())) {
        return nullptr;
    }
    return &kShips[static_cast<size_t>(cls)];
}

int techLevel(const Game &game, int tid) {
    if (tid < 1 || tid > 3) {
        return 0;
    }
    return game.tech[tid];
}

int shipPower(const Game &game, const Ship &ship) {
    const ShipClass *row = findShipClass(ship.cls);
    return row->power + techLevel(game, 2) * kTechs[1].bonus +
           techLevel(game, 1) * kTechs[0].bonus;
}

long long colonyIncome(const Colony &colony) {
    const Planet *row = findPlanet(colony.pid);
    if (row == nullptr) {
        return 0;
    }
    return static_cast<long long>(row->yield) * colony.pop / 100;
}

long long totalIncome(const Game &game) {
    long long total = 0;
    for (size_t i = 0; i < game.colonies.size(); ++i) {
        total += colonyIncome(game.colonies[i]);
    }
    return total;
}

long long totalPop(const Game &game) {
    long long total = 0;
    for (size_t i = 0; i < game.colonies.size(); ++i) {
        total += game.colonies[i].pop;
    }
    return total;
}

long long totalPower(const Game &game) {
    long long total = 0;
    for (size_t i = 0; i < game.ships.size(); ++i) {
        total += shipPower(game, game.ships[i]);
    }
    return total;
}

void resetGame(Game &game, long long credits, long long fuel) {
    game.ready = true;
    game.credits = credits;
    game.fuel = fuel;
    game.tick = 0;
    game.ships.clear();
    game.colonies.clear();
    game.past.clear();
    for (int i = 0; i < 4; ++i) {
        game.tech[i] = 0;
    }
}

Ship *findShip(Game &game, int sid) {
    for (size_t i = 0; i < game.ships.size(); ++i) {
        if (game.ships[i].id == sid) {
            return &game.ships[i];
        }
    }
    return nullptr;
}

const Ship *findShip(const Game &game, int sid) {
    for (size_t i = 0; i < game.ships.size(); ++i) {
        if (game.ships[i].id == sid) {
            return &game.ships[i];
        }
    }
    return nullptr;
}

Colony *findColony(Game &game, int pid) {
    for (size_t i = 0; i < game.colonies.size(); ++i) {
        if (game.colonies[i].pid == pid) {
            return &game.colonies[i];
        }
    }
    return nullptr;
}

const Colony *findColony(const Game &game, int pid) {
    for (size_t i = 0; i < game.colonies.size(); ++i) {
        if (game.colonies[i].pid == pid) {
            return &game.colonies[i];
        }
    }
    return nullptr;
}

Snapshot makeSnapshot(const Game &game) {
    Snapshot snap;
    snap.credits = game.credits;
    snap.fuel = game.fuel;
    snap.tick = game.tick;
    for (int i = 0; i < 4; ++i) {
        snap.tech[i] = game.tech[i];
    }
    snap.ships = game.ships;
    snap.colonies = game.colonies;
    return snap;
}

void restoreSnapshot(Game &game, const Snapshot &snap) {
    game.credits = snap.credits;
    game.fuel = snap.fuel;
    game.tick = snap.tick;
    for (int i = 0; i < 4; ++i) {
        game.tech[i] = snap.tech[i];
    }
    game.ships = snap.ships;
    game.colonies = snap.colonies;
}
