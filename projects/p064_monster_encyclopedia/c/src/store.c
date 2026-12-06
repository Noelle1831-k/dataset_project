#include "app.h"

void store_init(Store *state) {
    state->count = 0;
    state->total_reward = 0;
    state->defeats = 0;
    state->version = 0;
    state->history_count = 0;
    for (int index = 0; index < 10000; index += 1) {
        state->positions[index] = -1;
    }
}

int threat_score(const Monster *mon) {
    int tenth = mon->hp / 10;
    return mon->atk * 3 + mon->dfn * 2 + mon->tier * 10 + tenth;
}

Monster *store_find(Store *state, int mid) {
    if (mid < 0 || mid >= 10000) {
        return NULL;
    }
    int pos = state->positions[mid];
    if (pos < 0) {
        return NULL;
    }
    return &state->items[pos];
}

int store_insert(Store *state, const Monster *mon) {
    if (store_full(state) != 0) {
        return 0;
    }
    int pos = state->count;
    state->items[pos] = *mon;
    state->positions[mon->mid] = pos;
    state->count += 1;
    return 1;
}

int store_remove(Store *state, int mid) {
    if (mid < 0 || mid >= 10000) {
        return 0;
    }
    int pos = state->positions[mid];
    if (pos < 0) {
        return 0;
    }
    for (int index = pos; index < state->count - 1; index += 1) {
        state->items[index] = state->items[index + 1];
        state->positions[state->items[index].mid] = index;
    }
    state->positions[mid] = -1;
    state->count -= 1;
    return 1;
}

int store_full(const Store *state) {
    return state->count >= CAPACITY;
}

int store_count(const Store *state) {
    return state->count;
}
