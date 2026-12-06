#include "app.h"

void state_reset(GameState *state, int radius, int interval, int amount, int player_hp) {
    state->initialized = 1;
    state->tick = 0;
    state->arena = radius;
    state->init_radius = radius;
    state->shrink_interval = interval;
    state->shrink_amount = amount;
    state->max_hp = player_hp;
    state->hp = player_hp;
    state->ammo = START_AMMO;
    state->score = 0;
    state->kills = 0;
    state->combo = 0;
    state->best_combo = 0;
    state->shots = 0;
    state->hits = 0;
    state->alive = 1;
    state->count = 0;
    memset(state->enemies, 0, sizeof(state->enemies));
}

void state_default(GameState *state) {
    state_reset(state, 1, 1, 1, 1);
    state->initialized = 1;
}

Enemy *state_find(GameState *state, const char *eid) {
    int index = 0;
    while (index < state->count) {
        if (strcmp(state->enemies[index].eid, eid) == 0) {
            return &state->enemies[index];
        }
        index += 1;
    }
    return NULL;
}

Enemy *state_add(GameState *state, const Enemy *enemy) {
    if (state->count >= MAX_ENEMIES) {
        return NULL;
    }
    state->enemies[state->count] = *enemy;
    state->count += 1;
    return &state->enemies[state->count - 1];
}

int state_drop(GameState *state, const char *eid) {
    int index = 0;
    while (index < state->count) {
        if (strcmp(state->enemies[index].eid, eid) == 0) {
            int move = index;
            while (move + 1 < state->count) {
                state->enemies[move] = state->enemies[move + 1];
                move += 1;
            }
            state->count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int state_count(const GameState *state) {
    return state->count;
}

void state_clone(const GameState *src, GameState *dst) {
    *dst = *src;
}
