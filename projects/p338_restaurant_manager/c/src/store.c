#include "app.h"

void init_state(State *state, int cash, int stock) {
    memset(state, 0, sizeof(State));
    state->cash = cash;
    state->stock = stock;
}

Dish *find_dish(State *state, const char *name) {
    int i;
    for (i = 0; i < state->dish_count; i += 1) {
        if (strcmp(state->dishes[i].name, name) == 0) {
            return &state->dishes[i];
        }
    }
    return NULL;
}

Staff *find_staff(State *state, int id) {
    int i;
    for (i = 0; i < state->staff_count; i += 1) {
        if (state->staff[i].id == id) {
            return &state->staff[i];
        }
    }
    return NULL;
}

int total_capacity(const State *state) {
    int cap = BASE_CAPACITY;
    int i;
    for (i = 0; i < state->staff_count; i += 1) {
        cap += state->staff[i].skill * 10;
    }
    return cap;
}

int total_wages(const State *state) {
    int total = 0;
    int i;
    for (i = 0; i < state->staff_count; i += 1) {
        total += state->staff[i].wage;
    }
    return total;
}

void snapshot(const State *state, State *out) {
    *out = *state;
}

void restore(State *state, const State *snapshot_state) {
    *state = *snapshot_state;
}
