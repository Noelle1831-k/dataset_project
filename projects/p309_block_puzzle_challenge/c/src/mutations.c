#include "app.h"

void finish_game(State *state) {
    if (state->active && state->steps > 0 && state->leaderboard_count < MAX_LEADERBOARD) {
        ScoreEntry *entry = &state->leaderboard[state->leaderboard_count];
        entry->game = state->game_id;
        entry->score = state->score;
        entry->steps = state->steps;
        state->leaderboard_count += 1;
    }
    state->active = false;
}

void cmd_init(State *state, const Command *command) {
    if (command->argc != 1) {
        printf("ERR ARGS\n");
        return;
    }
    int size = 0;
    if (!parse_int(command->args[0], &size)) {
        printf("ERR ARGS\n");
        return;
    }
    if (size < GRID_MIN || size > GRID_MAX) {
        printf("ERR RANGE\n");
        return;
    }
    if (state->has_game) {
        finish_game(state);
    }
    begin_game(state, size);
    printf("INIT size=%d game=%d\n", state->size, state->game_id);
}

void cmd_offer(State *state, const Command *command) {
    if (command->argc != 0) {
        printf("ERR ARGS\n");
        return;
    }
    if (!state->has_game || !state->active) {
        printf("ERR NO_GAME\n");
        return;
    }
    for (int slot = 0; slot < 3; ++slot) {
        int index = offer_index(state, slot);
        printf("PIECE %d %s ", slot, piece_name(index));
        for (int i = 0; i < PIECE_LENGTHS[index]; ++i) {
            if (i > 0) {
                printf(";");
            }
            printf("%d,%d", PIECE_CELLS[index][i][0], PIECE_CELLS[index][i][1]);
        }
        printf("\n");
    }
    printf("END OFFERS\n");
}

ClearResult clear_lines(State *state) {
    ClearResult result;
    result.row_count = 0;
    result.col_count = 0;
    result.removed = 0;
    for (int r = 0; r < state->size; ++r) {
        bool filled = true;
        for (int c = 0; c < state->size; ++c) {
            if (state->grid[r][c] == 0) {
                filled = false;
                break;
            }
        }
        if (filled) {
            result.rows[result.row_count] = r;
            result.row_count += 1;
        }
    }
    for (int c = 0; c < state->size; ++c) {
        bool filled = true;
        for (int r = 0; r < state->size; ++r) {
            if (state->grid[r][c] == 0) {
                filled = false;
                break;
            }
        }
        if (filled) {
            result.cols[result.col_count] = c;
            result.col_count += 1;
        }
    }
    for (int i = 0; i < result.row_count; ++i) {
        int r = result.rows[i];
        for (int c = 0; c < state->size; ++c) {
            if (state->grid[r][c] != 0) {
                state->grid[r][c] = 0;
                result.removed += 1;
            }
        }
    }
    for (int i = 0; i < result.col_count; ++i) {
        int c = result.cols[i];
        for (int r = 0; r < state->size; ++r) {
            if (state->grid[r][c] != 0) {
                state->grid[r][c] = 0;
                result.removed += 1;
            }
        }
    }
    return result;
}

void cmd_place(State *state, const Command *command) {
    if (!state->has_game || !state->active) {
        printf("ERR NO_GAME\n");
        return;
    }
    if (command->argc != 3) {
        printf("ERR ARGS\n");
        return;
    }
    int slot = 0;
    int row = 0;
    int col = 0;
    if (!parse_int(command->args[0], &slot) || !parse_int(command->args[1], &row) ||
        !parse_int(command->args[2], &col)) {
        printf("ERR ARGS\n");
        return;
    }
    if (slot < 0 || slot >= 3) {
        printf("ERR NO_OFFER\n");
        return;
    }
    int index = offer_index(state, slot);
    int height = 0;
    int width = 0;
    piece_span(index, &height, &width);
    if (row < 0 || col < 0 || row + height > state->size || col + width > state->size) {
        printf("ERR RANGE\n");
        return;
    }
    for (int i = 0; i < PIECE_LENGTHS[index]; ++i) {
        if (state->grid[row + PIECE_CELLS[index][i][0]][col + PIECE_CELLS[index][i][1]] != 0) {
            printf("ERR OVERLAP\n");
            return;
        }
    }
    take_snapshot(state);
    for (int i = 0; i < PIECE_LENGTHS[index]; ++i) {
        state->grid[row + PIECE_CELLS[index][i][0]][col + PIECE_CELLS[index][i][1]] = 1;
    }
    ClearResult cleared = clear_lines(state);
    int lines = cleared.row_count + cleared.col_count;
    int gain = PIECE_LENGTHS[index] + lines * (10 * state->size) + lines * lines * 3;
    state->score += gain;
    state->steps += 1;
    state->seq_pos += 1;
    printf("PLACED rows=%d cols=%d gain=%d score=%d steps=%d\n", cleared.row_count,
           cleared.col_count, gain, state->score, state->steps);
    if (count_filled(state) >= state->size * state->size) {
        finish_game(state);
        printf("GAMEOVER game=%d score=%d\n", state->game_id, state->score);
    }
}
