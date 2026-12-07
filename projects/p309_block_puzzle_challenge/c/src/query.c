#include "app.h"

void mask_line(const State *state, int row, char *mask) {
    int index = 0;
    for (int c = 0; c < state->size; ++c) {
        mask[index] = state->grid[row][c] != 0 ? '#' : '.';
        index += 1;
    }
    mask[index] = '\0';
}

void cmd_state(State *state, const Command *command) {
    if (command->argc != 0) {
        printf("ERR ARGS\n");
        return;
    }
    if (!state->has_game) {
        printf("ERR NO_GAME\n");
        return;
    }
    printf("GRID %d\n", state->size);
    for (int r = 0; r < state->size; ++r) {
        char mask[GRID_MAX + 1];
        mask_line(state, r, mask);
        printf("ROW %d %s\n", r, mask);
    }
    printf("STATE size=%d score=%d steps=%d filled=%d game=%d active=%d\n", state->size,
           state->score, state->steps, count_filled(state), state->game_id,
           state->active ? 1 : 0);
}

void cmd_cell(State *state, const Command *command) {
    if (!state->has_game) {
        printf("ERR NO_GAME\n");
        return;
    }
    if (command->argc != 2) {
        printf("ERR ARGS\n");
        return;
    }
    int row = 0;
    int col = 0;
    if (!parse_int(command->args[0], &row) || !parse_int(command->args[1], &col)) {
        printf("ERR ARGS\n");
        return;
    }
    if (row < 0 || col < 0 || row >= state->size || col >= state->size) {
        printf("ERR RANGE\n");
        return;
    }
    printf("CELL %d %d %d\n", row, col, state->grid[row][col] != 0 ? 1 : 0);
}

void piece_span(int index, int *height, int *width) {
    *height = 0;
    *width = 0;
    for (int i = 0; i < PIECE_LENGTHS[index]; ++i) {
        if (PIECE_CELLS[index][i][0] > *height) {
            *height = PIECE_CELLS[index][i][0];
        }
        if (PIECE_CELLS[index][i][1] > *width) {
            *width = PIECE_CELLS[index][i][1];
        }
    }
    *height += 1;
    *width += 1;
}
