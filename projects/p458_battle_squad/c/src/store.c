#include "app.h"

void store_init(State *state) {
    state->count = 0;
}

Unit *store_find(State *state, int uid) {
    for (int index = 0; index < state->count; index += 1) {
        if (state->units[index].uid == uid) {
            return &state->units[index];
        }
    }
    return NULL;
}

int store_add(State *state, const Unit *unit) {
    if (state->count >= ROSTER_CAP) {
        return 0;
    }
    state->units[state->count] = *unit;
    state->count += 1;
    return 1;
}

int store_remove(State *state, int uid, Unit *removed) {
    for (int index = 0; index < state->count; index += 1) {
        if (state->units[index].uid == uid) {
            *removed = state->units[index];
            for (int move = index; move + 1 < state->count; move += 1) {
                state->units[move] = state->units[move + 1];
            }
            state->count -= 1;
            return 1;
        }
    }
    return 0;
}

Unit *store_restore(State *state, const Unit *unit) {
    if (state->count >= ROSTER_CAP) {
        return NULL;
    }
    state->units[state->count] = *unit;
    state->count += 1;
    return &state->units[state->count - 1];
}

int store_deployed_count(const State *state) {
    int count = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (state->units[index].deployed) {
            count += 1;
        }
    }
    return count;
}
