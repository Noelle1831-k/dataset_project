#include "app.h"

void state_reset(State *state, long long budget, long long cap) {
    state->initialized = 1;
    state->budget = budget;
    state->cap = cap;
    state->player_count = 0;
    state->history_count = 0;
}

Player *find_player(State *state, const char *pid) {
    int index;
    for (index = 0; index < state->player_count; index += 1) {
        if (strcmp(state->players[index].id, pid) == 0) {
            return &state->players[index];
        }
    }
    return NULL;
}

int find_player_index(State *state, const char *pid) {
    int index;
    for (index = 0; index < state->player_count; index += 1) {
        if (strcmp(state->players[index].id, pid) == 0) {
            return index;
        }
    }
    return -1;
}

bool add_player(State *state, const Player *player) {
    if (state->player_count >= MAX_POOL) {
        return false;
    }
    state->players[state->player_count] = *player;
    state->player_count += 1;
    return true;
}

bool remove_at(State *state, int index) {
    int position;
    if (index < 0 || index >= state->player_count) {
        return false;
    }
    for (position = index; position < state->player_count - 1; position += 1) {
        state->players[position] = state->players[position + 1];
    }
    state->player_count -= 1;
    return true;
}

int roster_count(const State *state) {
    int count = 0;
    int index;
    for (index = 0; index < state->player_count; index += 1) {
        if (state->players[index].signed_flag) {
            count += 1;
        }
    }
    return count;
}

Player clone_player(const Player *player) {
    Player clone = *player;
    return clone;
}
