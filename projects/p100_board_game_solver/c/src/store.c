#include "app.h"

void new_state(GameState *state) {
    state->n = 0;
    state->players = NULL;
    state->player_count = 0;
    state->player_cap = 0;
    state->history = NULL;
    state->history_count = 0;
    state->history_cap = 0;
    state->tick = 0;
    state->consumed = 0;
    state->ready = false;
    for (int index = 0; index < MAX_BOARD; ++index) {
        state->cells[index] = 0;
    }
}

void free_state(GameState *state) {
    if (state->players != NULL) {
        free(state->players);
        state->players = NULL;
    }
    if (state->history != NULL) {
        free(state->history);
        state->history = NULL;
    }
    state->player_cap = 0;
    state->history_cap = 0;
}

static bool grow_players(GameState *state) {
    int cap = state->player_cap == 0 ? 8 : state->player_cap * 2;
    Player *next = (Player *)realloc(state->players, sizeof(Player) * (size_t)cap);
    if (next == NULL) {
        return false;
    }
    state->players = next;
    state->player_cap = cap;
    return true;
}

bool reset_state(GameState *state, int n) {
    if (n < 1 || n > MAX_BOARD) {
        return false;
    }
    state->n = n;
    for (int index = 0; index < MAX_BOARD; ++index) {
        state->cells[index] = 0;
    }
    state->player_count = 0;
    state->history_count = 0;
    state->tick = 0;
    state->consumed = 0;
    state->ready = true;
    return true;
}

bool is_ready(const GameState *state) {
    return state->ready && state->n > 0;
}

bool in_bounds(const GameState *state, int pos) {
    if (pos < 0 || pos >= state->n) {
        return false;
    }
    return true;
}

Player *get_player(GameState *state, const char *pid) {
    for (int index = 0; index < state->player_count; ++index) {
        if (strcmp(state->players[index].id, pid) == 0) {
            return &state->players[index];
        }
    }
    return NULL;
}

int player_count(const GameState *state) {
    return state->player_count;
}

bool add_player(GameState *state, const char *pid, int pos, int res) {
    if (state->player_count == state->player_cap && !grow_players(state)) {
        return false;
    }
    int slot = 0;
    while (slot < state->player_count && strcmp(state->players[slot].id, pid) < 0) {
        slot += 1;
    }
    for (int index = state->player_count; index > slot; --index) {
        state->players[index] = state->players[index - 1];
    }
    strcpy(state->players[slot].id, pid);
    state->players[slot].pos = pos;
    state->players[slot].res = res;
    state->players[slot].score = 0;
    state->player_count += 1;
    return true;
}

bool remove_player(GameState *state, const char *pid) {
    for (int index = 0; index < state->player_count; ++index) {
        if (strcmp(state->players[index].id, pid) == 0) {
            for (int move = index; move + 1 < state->player_count; ++move) {
                state->players[move] = state->players[move + 1];
            }
            state->player_count -= 1;
            return true;
        }
    }
    return false;
}

int sorted_ids(const GameState *state, const char *ids[], int cap) {
    int total = state->player_count < cap ? state->player_count : cap;
    for (int index = 0; index < total; ++index) {
        ids[index] = state->players[index].id;
    }
    return total;
}

int cell_value(const GameState *state, int pos) {
    if (!in_bounds(state, pos)) {
        return 0;
    }
    return state->cells[pos];
}

void set_cell(GameState *state, int pos, int value) {
    if (!in_bounds(state, pos)) {
        return;
    }
    if (value < 0) {
        value = 0;
    }
    if (value > MAX_CELL) {
        value = MAX_CELL;
    }
    state->cells[pos] = value;
}

int collect_cell(GameState *state, int pos) {
    if (!in_bounds(state, pos)) {
        return 0;
    }
    int value = state->cells[pos];
    state->cells[pos] = 0;
    if (value > 0) {
        state->consumed += 1;
    }
    return value;
}

bool board_capacity_ok(int n) {
    if (n < 1 || n > MAX_BOARD) {
        return false;
    }
    return true;
}
