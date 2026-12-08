#include "common.h"

static void add_mark(int *marks, int *count, int capacity, int position) {
    for (int index = 0; index < *count; index++) {
        if (marks[index] == position) {
            return;
        }
    }
    if (*count < capacity) {
        marks[*count] = position;
        (*count)++;
    }
}

static bool has_mark(const int *marks, int count, int position) {
    for (int index = 0; index < count; index++) {
        if (marks[index] == position) {
            return true;
        }
    }
    return false;
}

DomStream dom_stream_make(int64_t seed) {
    DomStream stream;
    stream.state = seed;
    return stream;
}

int64_t dom_stream_next(DomStream *stream) {
    stream->state = (stream->state * 75 + 74) % 65537;
    return stream->state;
}

int dom_index(const DomBoard *board, int row, int col) {
    return row * board->size + col;
}

StatusCode dom_board_init(DomBoard *board, int size, int colors, int64_t seed) {
    board->size = size;
    board->colors = colors;
    board->grid = (int *)malloc((size_t)(size * size) * sizeof(int));
    if (board->grid == NULL) {
        return ST_MEM;
    }
    board->rng = dom_stream_make(seed);
    for (int index = 0; index < size * size; index++) {
        board->grid[index] = (int)(dom_stream_next(&board->rng) % colors);
    }
    DomResult result;
    if (dom_resolve(board, false, &result) != ST_OK) {
        dom_board_free(board);
        return ST_MEM;
    }
    return ST_OK;
}

StatusCode dom_board_from_state(DomBoard *board, int size, int colors,
                                int64_t stream_state, const int *grid) {
    board->size = size;
    board->colors = colors;
    board->grid = (int *)malloc((size_t)(size * size) * sizeof(int));
    if (board->grid == NULL) {
        return ST_MEM;
    }
    memcpy(board->grid, grid, (size_t)(size * size) * sizeof(int));
    board->rng = dom_stream_make(stream_state);
    return ST_OK;
}

void dom_board_free(DomBoard *board) {
    if (board->grid != NULL) {
        free(board->grid);
        board->grid = NULL;
    }
}

void dom_swap(DomBoard *board, int r1, int c1, int r2, int c2) {
    int first = dom_index(board, r1, c1);
    int second = dom_index(board, r2, c2);
    int held = board->grid[first];
    board->grid[first] = board->grid[second];
    board->grid[second] = held;
}

int dom_find_matches(const DomBoard *board, int *marks, int capacity) {
    int count = 0;
    for (int row = 0; row < board->size; row++) {
        int start = 0;
        while (start < board->size) {
            int end = start;
            int value = board->grid[row * board->size + start];
            while (end + 1 < board->size &&
                   board->grid[row * board->size + end + 1] == value) {
                end++;
            }
            if (end - start + 1 >= 3) {
                for (int col = start; col <= end; col++) {
                    add_mark(marks, &count, capacity, row * board->size + col);
                }
            }
            start = end + 1;
        }
    }
    for (int col = 0; col < board->size; col++) {
        int start = 0;
        while (start < board->size) {
            int end = start;
            int value = board->grid[start * board->size + col];
            while (end + 1 < board->size &&
                   board->grid[(end + 1) * board->size + col] == value) {
                end++;
            }
            if (end - start + 1 >= 3) {
                for (int row = start; row <= end; row++) {
                    add_mark(marks, &count, capacity, row * board->size + col);
                }
            }
            start = end + 1;
        }
    }
    return count;
}

void dom_collapse(DomBoard *board, const int *marks, int count) {
    for (int col = 0; col < board->size; col++) {
        int write_row = board->size - 1;
        for (int row = board->size - 1; row >= 0; row--) {
            int position = row * board->size + col;
            if (!has_mark(marks, count, position)) {
                board->grid[write_row * board->size + col] = board->grid[position];
                write_row--;
            }
        }
        for (int row = write_row; row >= 0; row--) {
            board->grid[row * board->size + col] =
                (int)(dom_stream_next(&board->rng) % board->colors);
        }
    }
}

StatusCode dom_resolve(DomBoard *board, bool scoring, DomResult *result) {
    result->cleared = 0;
    result->gain = 0;
    result->combo = 0;
    for (int cycle = 0; cycle < 64; cycle++) {
        int marks[DOM_MAX_CELLS];
        int count = dom_find_matches(board, marks, DOM_MAX_CELLS);
        if (count == 0) {
            break;
        }
        result->combo++;
        result->cleared += count;
        if (scoring) {
            result->gain += (int64_t)count * 10 * result->combo;
        }
        dom_collapse(board, marks, count);
    }
    return ST_OK;
}

const char *dom_status_text(GameStatus status) {
    if (status == GS_WON) {
        return "WON";
    }
    if (status == GS_LOST) {
        return "LOST";
    }
    return "ACTIVE";
}
