#include "app.hpp"

namespace {

const long long MAX_STRUCTURES = 256;

}  // namespace

void resetState(State &state, long long gold, long long food,
                long long wood, long long stone) {
    state.initialized = true;
    state.gold = gold;
    state.food = food;
    state.wood = wood;
    state.stone = stone;
    state.turn = 0;
    state.army = 0;
    state.wins = 0;
    state.territories = 0;
    state.structures.clear();
}

long long structureCount(const State &state) {
    return static_cast<long long>(state.structures.size());
}

long long totalCost(const Structure &structure) {
    return structure.goldCost + structure.woodCost + structure.stoneCost;
}

bool hasStructure(const State &state, const std::string &sid) {
    for (std::size_t index = 0; index < state.structures.size(); ++index) {
        if (state.structures[index].sid == sid) {
            return true;
        }
    }
    return false;
}

Structure *findStructure(State &state, const std::string &sid) {
    for (std::size_t index = 0; index < state.structures.size(); ++index) {
        if (state.structures[index].sid == sid) {
            return &state.structures[index];
        }
    }
    return NULL;
}

bool insertStructure(State &state, const Structure &structure) {
    state.structures.push_back(structure);
    return true;
}

bool atCapacity(const State &state) {
    return structureCount(state) >= MAX_STRUCTURES;
}

long long prestige(const State &state) {
    long long total = state.wins * 100;
    total += state.territories * 50;
    total += structureCount(state) * 10;
    return total;
}

std::vector<std::string> orderedIds(const State &state) {
    std::vector<std::string> ids;
    for (std::size_t index = 0; index < state.structures.size(); ++index) {
        ids.push_back(state.structures[index].sid);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}
