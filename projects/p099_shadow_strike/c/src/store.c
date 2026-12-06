#include "app.h"

void store_init(GameState *state) {
    memset(state, 0, sizeof(GameState));
}

int store_find(const GameState *state, const char *id) {
    int i = 0;
    while (i < state->target_count) {
        if (strcmp(state->targets[i].id, id) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

Target *store_get(GameState *state, const char *id) {
    int index = store_find(state, id);
    if (index < 0) {
        return NULL;
    }
    return &state->targets[index];
}

void store_add(GameState *state, const char *id, const char *zone, int difficulty, int value) {
    if (state->target_count >= MAX_TARGETS) {
        return;
    }
    Target *target = &state->targets[state->target_count];
    snprintf(target->id, sizeof(target->id), "%s", id);
    snprintf(target->zone, sizeof(target->zone), "%s", zone);
    target->difficulty = difficulty;
    target->value = value;
    target->status = 0;
    target->attempts = 0;
    state->target_count += 1;
}

void store_remove_at(GameState *state, int index) {
    if (index < 0 || index >= state->target_count) {
        return;
    }
    int i = index;
    while (i + 1 < state->target_count) {
        state->targets[i] = state->targets[i + 1];
        i += 1;
    }
    state->target_count -= 1;
}

const char *status_name(const Target *target) {
    if (target->status == 0) {
        return "active";
    }
    return "down";
}
