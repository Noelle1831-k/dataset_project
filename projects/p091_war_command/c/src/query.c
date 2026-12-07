#include "app.h"

int query_collect(const State *state, int filtered, const char *terr_name,
                  const Unit *pool[MAX_UNITS])
{
    int count = 0;
    for (int i = 0; i < state->unit_count; i += 1) {
        const Unit *unit = &state->units[i];
        if (!filtered || strcmp(unit->terr, terr_name) == 0) {
            pool[count] = unit;
            count += 1;
        }
    }
    return count;
}

const Unit *query_strongest(const State *state, int filtered,
                            const char *terr_name)
{
    const Unit *pool[MAX_UNITS];
    int count = query_collect(state, filtered, terr_name, pool);
    const Unit *best = NULL;
    for (int i = 0; i < count; i += 1) {
        const Unit *unit = pool[i];
        if (best == NULL) {
            best = unit;
            continue;
        }
        long long power = unit_power(unit);
        long long best_power = unit_power(best);
        if (power > best_power) {
            best = unit;
        } else if (power == best_power && strcmp(unit->id, best->id) < 0) {
            best = unit;
        }
    }
    return best;
}
