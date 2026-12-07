#include "app.h"

const char *PIECE_NAMES[PIECE_TOTAL] = {"I", "O", "T", "L", "S", "J", "Z", "P", "D"};
const int PIECE_LENGTHS[PIECE_TOTAL] = {4, 4, 4, 4, 4, 4, 4, 3, 2};
const int PIECE_CELLS[PIECE_TOTAL][4][2] = {
    {{0, 0}, {0, 1}, {0, 2}, {0, 3}},
    {{0, 0}, {0, 1}, {1, 0}, {1, 1}},
    {{0, 0}, {0, 1}, {0, 2}, {1, 1}},
    {{0, 0}, {1, 0}, {2, 0}, {2, 1}},
    {{0, 1}, {0, 2}, {1, 0}, {1, 1}},
    {{0, 0}, {0, 1}, {1, 1}, {2, 1}},
    {{0, 0}, {0, 1}, {1, 1}, {1, 2}},
    {{0, 0}, {0, 1}, {1, 0}, {0, 0}},
    {{0, 0}, {0, 1}, {0, 0}, {0, 0}}
};

void new_state(State *state) {
    state->size = 0;
    state->score = 0;
    state->steps = 0;
    state->seq_pos = 0;
    state->game_id = 0;
    state->game_counter = 0;
    state->active = false;
    state->has_game = false;
    state->offset = 0;
    state->history_count = 0;
    state->leaderboard_count = 0;
    for (int r = 0; r < GRID_MAX; ++r) {
        for (int c = 0; c < GRID_MAX; ++c) {
            state->grid[r][c] = 0;
        }
    }
}

void begin_game(State *state, int size) {
    state->size = size;
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            state->grid[r][c] = 0;
        }
    }
    state->score = 0;
    state->steps = 0;
    state->seq_pos = 0;
    state->history_count = 0;
    state->game_counter += 1;
    state->game_id = state->game_counter;
    state->offset = (state->game_id * 2) % PIECE_TOTAL;
    state->active = true;
    state->has_game = true;
}

int offer_index(const State *state, int slot) {
    return (state->offset + state->seq_pos + slot) % PIECE_TOTAL;
}

const char *piece_name(int index) {
    return PIECE_NAMES[index];
}

int count_filled(const State *state) {
    int total = 0;
    for (int r = 0; r < state->size; ++r) {
        for (int c = 0; c < state->size; ++c) {
            if (state->grid[r][c] != 0) {
                total += 1;
            }
        }
    }
    return total;
}
