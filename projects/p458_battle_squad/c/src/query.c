#include "app.h"

int query_filtered(State *state, int role, int use_role, int min_power,
                   Unit **result, int capacity) {
    int found = 0;
    for (int index = 0; index < state->count; index += 1) {
        Unit *unit = &state->units[index];
        if (use_role && unit->role != role) {
            continue;
        }
        if (unit->power < min_power) {
            continue;
        }
        if (found >= capacity) {
            break;
        }
        result[found] = unit;
        found += 1;
    }
    return found;
}

int query_deployed(State *state, Unit **result, int capacity) {
    int found = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (state->units[index].deployed) {
            if (found >= capacity) {
                break;
            }
            result[found] = &state->units[index];
            found += 1;
        }
    }
    return found;
}

int query_count_role(State *state, int role) {
    int total = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (state->units[index].role == role) {
            total += 1;
        }
    }
    return total;
}
