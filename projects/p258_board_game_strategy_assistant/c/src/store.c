#include "app.h"

static const int SCORE_TABLE[BOARD_SIZE] = {
    6, -2, 3, 0, 8, -4, 5, 1, -6, 7, 2, -1,
    9, -3, 4, 6, -5, 10, 0, 3, -7, 5, 2, 8,
};

static const int ENERGY_TABLE[BOARD_SIZE] = {
    2, 4, -1, 0, -4, 3, -2, 1, 5, -3, 2, -1,
    -5, 2, 0, -2, 4, -4, 1, -1, 6, -2, 2, -5,
};

int board_score(int index) {
    return SCORE_TABLE[index];
}

int board_energy(int index) {
    return ENERGY_TABLE[index];
}

void player_init(Player *player, int pid) {
    player->pid = pid;
    player->pos = 0;
    player->energy = 20;
    player->score = 0;
    player->laps = 0;
    player->moves = 0;
}

void state_reset(GameState *state, int player_count, int target) {
    int i;
    state->initialized = true;
    state->target = target;
    state->count = player_count;
    for (i = 0; i < player_count; i += 1) {
        player_init(&state->players[i], i + 1);
    }
}

Player *state_find(GameState *state, int pid) {
    int i;
    for (i = 0; i < state->count; i += 1) {
        if (state->players[i].pid == pid) {
            return &state->players[i];
        }
    }
    return NULL;
}

bool state_remove(GameState *state, int pid) {
    int i;
    for (i = 0; i < state->count; i += 1) {
        if (state->players[i].pid == pid) {
            int j;
            for (j = i; j + 1 < state->count; j += 1) {
                state->players[j] = state->players[j + 1];
            }
            state->count -= 1;
            return true;
        }
    }
    return false;
}

int state_count(const GameState *state) {
    return state->count;
}
