#include "app.hpp"

#include <algorithm>

Rates compute_rates(const State &state) {
    PlanetConfig config = planet_config(state.planet);
    Rates rates{0, 0, 0, 0, 0, 0};
    for (std::size_t index = 0; index < state.structures.size(); index += 1) {
        const Structure &item = state.structures[index];
        int level = item.level;
        if (item.type == 1) {
            rates.metal += (3 + config.mine_bonus) * level;
            rates.energy_cost += level;
        } else if (item.type == 2) {
            rates.energy += (4 + config.solar_bonus) * level;
        } else if (item.type == 3) {
            rates.food += (3 + config.farm_bonus) * level;
            rates.energy_cost += level;
        } else if (item.type == 4) {
            rates.science += 2 * level;
            rates.energy_cost += 2 * level;
            rates.food_cost += level;
        }
    }
    return rates;
}

Stats compute_stats(const State &state) {
    Stats summary{};
    summary.count = static_cast<int>(state.structures.size());
    std::vector<int> levels;
    int total_level = 0;
    for (std::size_t index = 0; index < state.structures.size(); index += 1) {
        int level = state.structures[index].level;
        levels.push_back(level);
        total_level += level;
    }
    std::sort(levels.begin(), levels.end());
    summary.levels = total_level;
    summary.capacity = total_capacity(state);
    summary.mean = summary.count == 0 ? 0 : total_level / summary.count;
    summary.median = summary.count == 0
        ? 0 : levels[static_cast<std::size_t>((summary.count - 1) / 2)];
    int counts[5] = {0, 0, 0, 0, 0};
    int score = 0;
    for (std::size_t index = 0; index < state.structures.size(); index += 1) {
        const Structure &item = state.structures[index];
        counts[item.type] += 1;
        score += item.level * 1000 + weight_for_type(item.type);
    }
    int best_type = -1;
    int best_count = 0;
    for (int type_id = 0; type_id < 5; type_id += 1) {
        if (counts[type_id] > best_count) {
            best_count = counts[type_id];
            best_type = type_id;
        }
    }
    summary.dominant = best_type < 0 ? "NONE" : type_name(best_type);
    summary.score = score;
    return summary;
}
