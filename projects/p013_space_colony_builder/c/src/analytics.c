#include "app.h"

Rates compute_rates(const State *state) {
    PlanetConfig config = planet_config(state->planet);
    Rates rates = {0, 0, 0, 0, 0, 0};
    int index = 0;
    for (index = 0; index < state->structure_count; index += 1) {
        const Structure *item = &state->structures[index];
        int level = item->level;
        if (item->type == 1) {
            rates.metal += (3 + config.mine_bonus) * level;
            rates.energy_cost += level;
        } else if (item->type == 2) {
            rates.energy += (4 + config.solar_bonus) * level;
        } else if (item->type == 3) {
            rates.food += (3 + config.farm_bonus) * level;
            rates.energy_cost += level;
        } else if (item->type == 4) {
            rates.science += 2 * level;
            rates.energy_cost += 2 * level;
            rates.food_cost += level;
        }
    }
    return rates;
}

Stats compute_stats(const State *state) {
    Stats summary;
    int levels[MAX_STRUCTURES];
    int counts[5] = {0, 0, 0, 0, 0};
    int index = 0;
    int scan = 0;
    int total_level = 0;
    int best_type = -1;
    int best_count = 0;
    int score = 0;
    memset(&summary, 0, sizeof(summary));
    summary.count = state->structure_count;
    for (index = 0; index < state->structure_count; index += 1) {
        const Structure *item = &state->structures[index];
        levels[index] = item->level;
        total_level += item->level;
        counts[item->type] += 1;
        score += item->level * 1000 + weight_for_type(item->type);
    }
    for (index = 0; index < summary.count; index += 1) {
        for (scan = index + 1; scan < summary.count; scan += 1) {
            if (levels[scan] < levels[index]) {
                int swap = levels[index];
                levels[index] = levels[scan];
                levels[scan] = swap;
            }
        }
    }
    summary.levels = total_level;
    summary.capacity = total_capacity(state);
    summary.mean = summary.count == 0 ? 0 : total_level / summary.count;
    summary.median = summary.count == 0
        ? 0 : levels[(summary.count - 1) / 2];
    for (index = 0; index < 5; index += 1) {
        if (counts[index] > best_count) {
            best_count = counts[index];
            best_type = index;
        }
    }
    snprintf(summary.dominant, sizeof(summary.dominant), "%s",
             best_type < 0 ? "NONE" : type_name(best_type));
    summary.score = score;
    return summary;
}
