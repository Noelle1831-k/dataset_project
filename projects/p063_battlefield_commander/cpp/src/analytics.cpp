#include "app.hpp"

#include <algorithm>
#include <utility>

static long long meanAttack(const std::vector<Unit *> &units) {
    if (units.empty()) {
        return 0;
    }
    long long total = 0;
    for (std::size_t i = 0; i < units.size(); ++i) {
        total += units[i]->attack;
    }
    return total / static_cast<long long>(units.size());
}

static int lowerMedianDefense(const std::vector<Unit *> &units) {
    if (units.empty()) {
        return 0;
    }
    std::vector<int> values;
    for (std::size_t i = 0; i < units.size(); ++i) {
        values.push_back(units[i]->defense);
    }
    std::sort(values.begin(), values.end());
    return values[(values.size() - 1) / 2];
}

static std::pair<std::string, long long> strongest(const std::vector<Unit *> &units) {
    std::string bestId = "-";
    long long bestPower = 0;
    for (std::size_t i = 0; i < units.size(); ++i) {
        long long power = unitPower(*units[i]);
        bool tieBreak = bestId == "-" || units[i]->id < bestId;
        if (power > bestPower || (power == bestPower && tieBreak)) {
            bestId = units[i]->id;
            bestPower = power;
        }
    }
    return std::make_pair(bestId, bestPower);
}

std::string runStats(GameState &state, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return fail("E_ARGS");
    }
    if (!state.initialized) {
        return fail("E_STATE");
    }
    std::vector<Unit *> units = activeUnits(state);
    long long troops = 0;
    for (std::size_t i = 0; i < units.size(); ++i) {
        troops += units[i]->troops;
    }
    std::pair<std::string, long long> best = strongest(units);
    return "STATS " + std::to_string(state.turn) + " " +
        std::to_string(state.units.size()) + " " + std::to_string(units.size()) + " " +
        std::to_string(troops) + " " + std::to_string(state.gold) + " " +
        std::to_string(state.supply) + " " + std::to_string(state.morale) + " " +
        std::to_string(state.battles) + " " + std::to_string(state.wins) + " " +
        std::to_string(state.losses) + " " + std::to_string(meanAttack(units)) + " " +
        std::to_string(lowerMedianDefense(units)) + " " + best.first + " " +
        std::to_string(best.second);
}
