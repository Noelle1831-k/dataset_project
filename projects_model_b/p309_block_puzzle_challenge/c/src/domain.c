#include "common.h"

static const char SHAPE_POOL[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
static const Shape SHAPES[6] = {
    {'A', {{0, 0}, {0, 1}, {0, 2}, {0, 3}}, 4},
    {'B', {{0, 0}, {0, 1}, {1, 0}, {1, 1}}, 4},
    {'C', {{0, 0}, {0, 1}, {0, 2}, {1, 1}}, 4},
    {'D', {{0, 0}, {1, 0}, {2, 0}, {2, 1}}, 4},
    {'E', {{0, 0}, {0, 1}, {1, 1}, {1, 2}}, 4},
    {'F', {{0, 0}, {0, 1}}, 2},
};

const Shape *dom_shape(char id) {
    int index;
    for (index = 0; index < 6; index++) {
        if (SHAPES[index].id == id) {
            return &SHAPES[index];
        }
    }
    return NULL;
}

void dom_make_run(Run *run, int64_t id, int64_t level, int64_t target) {
    int64_t cursor = (7 * id + 3 * level) % 6;
    int row;
    int col;
    int index;
    memset(run, 0, sizeof(*run));
    run->id = id;
    run->level = level;
    run->target = target;
    strcpy(run->status, "active");
    for (index = 0; index < 3; index++) {
        run->hand[index] = SHAPE_POOL[(cursor + index) % 6];
    }
    run->next_index = cursor + 3;
    for (row = 0; row < BOARD_SIZE; row++) {
        for (col = 0; col < BOARD_SIZE; col++) {
            run->board[row][col] = 0;
        }
    }
}

bool dom_fits(const Run *run, const Shape *shape, int row, int col) {
    int index;
    for (index = 0; index < shape->count; index++) {
        int r = row + shape->cells[index].dr;
        int c = col + shape->cells[index].dc;
        if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE) {
            return false;
        }
        if (run->board[r][c] != 0) {
            return false;
        }
    }
    return true;
}

bool dom_any_placement(const Run *run) {
    int slot;
    int row;
    int col;
    for (slot = 0; slot < 3; slot++) {
        const Shape *shape = dom_shape(run->hand[slot]);
        for (row = 0; row < BOARD_SIZE; row++) {
            for (col = 0; col < BOARD_SIZE; col++) {
                if (dom_fits(run, shape, row, col)) {
                    return true;
                }
            }
        }
    }
    return false;
}

int dom_clear_lines(Run *run) {
    int rows[BOARD_SIZE];
    int cols[BOARD_SIZE];
    int row_count = 0;
    int col_count = 0;
    int row;
    int col;
    for (row = 0; row < BOARD_SIZE; row++) {
        bool full = true;
        for (col = 0; col < BOARD_SIZE; col++) {
            if (run->board[row][col] == 0) {
                full = false;
                break;
            }
        }
        if (full) {
            rows[row_count++] = row;
        }
    }
    for (col = 0; col < BOARD_SIZE; col++) {
        bool full = true;
        for (row = 0; row < BOARD_SIZE; row++) {
            if (run->board[row][col] == 0) {
                full = false;
                break;
            }
        }
        if (full) {
            cols[col_count++] = col;
        }
    }
    for (row = 0; row < row_count; row++) {
        for (col = 0; col < BOARD_SIZE; col++) {
            run->board[rows[row]][col] = 0;
        }
    }
    for (col = 0; col < col_count; col++) {
        for (row = 0; row < BOARD_SIZE; row++) {
            run->board[row][cols[col]] = 0;
        }
    }
    return row_count + col_count;
}

void dom_advance_hand(Run *run, int slot) {
    int index;
    for (index = slot; index < 2; index++) {
        run->hand[index] = run->hand[index + 1];
    }
    run->hand[2] = SHAPE_POOL[run->next_index % 6];
    run->next_index++;
}
