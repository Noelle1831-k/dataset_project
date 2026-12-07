#include "app.h"

const char *run_stats(const Battle *battle, char **tokens, int count,
                      char *out, size_t cap) {
    char team[4];
    const char *error = parse_stats_args(tokens, count, team);
    if (error != NULL) {
        return error;
    }
    int units = 0;
    int alive = 0;
    long long total_hp = 0;
    long long total_power = 0;
    const Character *best = NULL;
    int index = 0;
    while (index < battle->count) {
        const Character *unit = &battle->chars[index];
        index += 1;
        if (strcmp(team, "ALL") != 0 && unit->team != team[0]) {
            continue;
        }
        units += 1;
        if (unit->hp > 0) {
            alive += 1;
            if (best == NULL || character_power(unit) > character_power(best)
                || (character_power(unit) == character_power(best)
                    && strcmp(unit->id, best->id) < 0)) {
                best = unit;
            }
        }
        total_hp += unit->hp;
        total_power += character_power(unit);
    }
    long long avg_hp = units == 0 ? 0 : total_hp / units;
    long long avg_power = units == 0 ? 0 : total_power / units;
    const char *best_id = best == NULL ? "-" : best->id;
    snprintf(out, cap, "OK STATS %d %d %lld %lld %lld %s",
             units, alive, total_hp, avg_hp, avg_power, best_id);
    return NULL;
}
