#include "app.h"

void init_state(State *state, int width, int height, int fuel) {
    memset(state, 0, sizeof(State));
    state->width = width;
    state->height = height;
    state->hull = HULL_START;
    state->fuel = fuel;
    state->level = 1;
    state->enemy_count = 0;
}

int find_enemy(State *state, const char *eid) {
    int i = 0;
    while (i < state->enemy_count) {
        if (strcmp(state->enemies[i].id, eid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int alive_indices(State *state, int *out) {
    int count = 0;
    int i = 0;
    while (i < state->enemy_count) {
        if (state->enemies[i].alive) {
            out[count] = i;
            count += 1;
        }
        i += 1;
    }
    return count;
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int count_alive(const State *state) {
    int total = 0;
    int i = 0;
    while (i < state->enemy_count) {
        if (state->enemies[i].alive) {
            total += 1;
        }
        i += 1;
    }
    return total;
}
