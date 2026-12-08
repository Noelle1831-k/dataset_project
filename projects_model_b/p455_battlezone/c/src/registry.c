#include "common.h"

void reg_reset(ArenaState *state, int64_t size) {
    memset(state, 0, sizeof(*state));
    state->ready = true;
    state->size = size;
}

void reg_add(ArenaState *state, const Tank *tank) {
    if (state->count >= MAX_TANKS) return;
    int position = 0;
    while (position < state->count && strcmp(state->tanks[position].id, tank->id) < 0) {
        ++position;
    }
    for (int index = state->count; index > position; --index) {
        state->tanks[index] = state->tanks[index - 1];
    }
    state->tanks[position] = *tank;
    ++state->count;
}

Tank *reg_get(ArenaState *state, const char *id) {
    for (int index = 0; index < state->count; ++index) {
        if (strcmp(state->tanks[index].id, id) == 0) return &state->tanks[index];
    }
    return NULL;
}

const Tank *reg_get_const(const ArenaState *state, const char *id) {
    for (int index = 0; index < state->count; ++index) {
        if (strcmp(state->tanks[index].id, id) == 0) return &state->tanks[index];
    }
    return NULL;
}

void reg_snapshot(ArenaState *out, const ArenaState *state) {
    *out = *state;
}

void reg_restore(ArenaState *state, const ArenaState *snapshot) {
    *state = *snapshot;
}
