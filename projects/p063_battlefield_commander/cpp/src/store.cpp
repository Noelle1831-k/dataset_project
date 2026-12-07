#include "app.hpp"

const std::array<std::string, SECTOR_COUNT> TERRAIN = {
    "PLAIN", "FOREST", "HILL", "PLAIN", "RIVER",
    "HILL", "FOREST", "PLAIN", "RIDGE"
};

GameState newState() {
    GameState state;
    state.initialized = false;
    state.gold = 0;
    state.supply = 0;
    state.morale = 0;
    state.turn = 0;
    state.battles = 0;
    state.wins = 0;
    state.losses = 0;
    return state;
}

std::string terrainOf(int sector) {
    return TERRAIN[sector];
}

int terrainFactor(int sector, const std::string &kind) {
    const std::string &terrain = TERRAIN[sector];
    if (terrain == "FOREST") {
        if (kind == "INF") {
            return 110;
        }
        return kind == "CAV" ? 70 : 80;
    }
    if (terrain == "HILL") {
        if (kind == "INF") {
            return 90;
        }
        return kind == "CAV" ? 80 : 120;
    }
    if (terrain == "RIVER") {
        if (kind == "INF") {
            return 80;
        }
        return kind == "CAV" ? 60 : 100;
    }
    if (terrain == "RIDGE") {
        if (kind == "INF") {
            return 100;
        }
        return kind == "CAV" ? 70 : 110;
    }
    if (kind == "INF") {
        return 100;
    }
    return kind == "CAV" ? 120 : 90;
}

Unit *findUnit(GameState &state, const std::string &unitId) {
    std::map<std::string, Unit>::iterator found = state.units.find(unitId);
    if (found == state.units.end()) {
        return nullptr;
    }
    return &(found->second);
}

std::vector<Unit *> activeUnits(GameState &state) {
    std::vector<Unit *> result;
    for (std::map<std::string, Unit>::iterator it = state.units.begin();
         it != state.units.end(); ++it) {
        if (it->second.active && it->second.troops > 0) {
            result.push_back(&(it->second));
        }
    }
    return result;
}

std::vector<Unit *> sectorUnits(GameState &state, int sector) {
    std::vector<Unit *> result;
    std::vector<Unit *> active = activeUnits(state);
    for (std::size_t i = 0; i < active.size(); ++i) {
        if (active[i]->sector == sector) {
            result.push_back(active[i]);
        }
    }
    return result;
}

long long unitPower(const Unit &unit) {
    long long base = static_cast<long long>(unit.troops) *
        (static_cast<long long>(unit.attack) * 2 + unit.defense);
    return base * terrainFactor(unit.sector, unit.kind) / 1000;
}

long long armyPower(GameState &state, int sector) {
    long long total = 0;
    std::vector<Unit *> units = sectorUnits(state, sector);
    for (std::size_t i = 0; i < units.size(); ++i) {
        total += unitPower(*units[i]);
    }
    return total * (50 + state.morale) / 100;
}
