#include "app.h"

void store_init(State *state) {
    state->count = 0;
}

int store_count(const State *state) {
    return state->count;
}

int store_index(const State *state, int id) {
    for (int i = 0; i < state->count; ++i) {
        if (state->items[i].id == id) {
            return i;
        }
    }
    return -1;
}

bool store_contains(const State *state, int id) {
    return store_index(state, id) >= 0;
}

const Asset *store_get(const State *state, int id) {
    int index = store_index(state, id);
    if (index < 0) {
        return NULL;
    }
    return &state->items[index];
}

bool store_insert(State *state, const Asset *asset) {
    int index = store_index(state, asset->id);
    if (index >= 0) {
        state->items[index] = *asset;
        return true;
    }
    if (state->count >= MAX_ASSETS) {
        return false;
    }
    state->items[state->count] = *asset;
    state->count += 1;
    return true;
}

void store_remove(State *state, int id) {
    int index = store_index(state, id);
    if (index < 0) {
        return;
    }
    for (int i = index; i + 1 < state->count; ++i) {
        state->items[i] = state->items[i + 1];
    }
    state->count -= 1;
}

void state_copy(State *target, const State *source) {
    target->count = source->count;
    for (int i = 0; i < source->count; ++i) {
        target->items[i] = source->items[i];
    }
}
