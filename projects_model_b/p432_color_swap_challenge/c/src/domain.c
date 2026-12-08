#include "common.h"

void dom_init(Board *board) {
    int index;
    board->width = 0;
    board->height = 0;
    for (index = 0; index < MAX_CELLS; ++index) {
        board->cells[index] = 0;
    }
}

BoardBuild dom_build(int width, int height, const int64_t *values, int count) {
    BoardBuild result;
    int index;
    dom_init(&result.board);
    result.ok = false;
    if (width < MIN_SIZE || width > MAX_SIZE || height < MIN_SIZE || height > MAX_SIZE) {
        result.status = ST_BAD_ARG;
        return result;
    }
    if (count != width * height) {
        result.status = ST_SYNTAX;
        return result;
    }
    for (index = 0; index < count; ++index) {
        if (values[index] < 1 || values[index] > COLOR_COUNT) {
            result.status = ST_BAD_ARG;
            return result;
        }
        result.board.cells[index] = (int)values[index];
    }
    result.board.width = width;
    result.board.height = height;
    result.ok = true;
    result.status = ST_OK;
    return result;
}

int dom_get(const Board *board, int x, int y) {
    if (x < 0 || y < 0 || x >= board->width || y >= board->height) {
        return 0;
    }
    return board->cells[y * board->width + x];
}

void dom_put(Board *board, int x, int y, int value) {
    if (x >= 0 && y >= 0 && x < board->width && y < board->height) {
        board->cells[y * board->width + x] = value;
    }
}

void dom_swap(Board *board, int x1, int y1, int x2, int y2) {
    int first = y1 * board->width + x1;
    int second = y2 * board->width + x2;
    int held = board->cells[first];
    board->cells[first] = board->cells[second];
    board->cells[second] = held;
}

void dom_match_mask(const Board *board, bool *marked) {
    int x;
    int y;
    int index;
    for (index = 0; index < board->width * board->height; ++index) {
        marked[index] = false;
    }
    for (y = 0; y < board->height; ++y) {
        x = 0;
        while (x < board->width) {
            int value = dom_get(board, x, y);
            int end = x + 1;
            while (end < board->width && dom_get(board, end, y) == value) {
                ++end;
            }
            if (value != 0 && end - x >= 3) {
                int pos;
                for (pos = x; pos < end; ++pos) {
                    marked[y * board->width + pos] = true;
                }
            }
            x = end;
        }
    }
    for (x = 0; x < board->width; ++x) {
        y = 0;
        while (y < board->height) {
            int value = dom_get(board, x, y);
            int end = y + 1;
            while (end < board->height && dom_get(board, x, end) == value) {
                ++end;
            }
            if (value != 0 && end - y >= 3) {
                int pos;
                for (pos = y; pos < end; ++pos) {
                    marked[pos * board->width + x] = true;
                }
            }
            y = end;
        }
    }
}

bool dom_has_match(const Board *board) {
    bool marked[MAX_CELLS];
    int index;
    dom_match_mask(board, marked);
    for (index = 0; index < board->width * board->height; ++index) {
        if (marked[index]) {
            return true;
        }
    }
    return false;
}

int dom_clear_matches(Board *board) {
    bool marked[MAX_CELLS];
    int removed = 0;
    int index;
    dom_match_mask(board, marked);
    for (index = 0; index < board->width * board->height; ++index) {
        if (marked[index]) {
            board->cells[index] = 0;
            ++removed;
        }
    }
    return removed;
}

void dom_apply_gravity(Board *board) {
    int x;
    for (x = 0; x < board->width; ++x) {
        int kept[MAX_SIZE];
        int kept_count = 0;
        int y;
        int missing;
        for (y = 0; y < board->height; ++y) {
            int value = dom_get(board, x, y);
            if (value != 0) {
                kept[kept_count] = value;
                ++kept_count;
            }
        }
        missing = board->height - kept_count;
        for (y = 0; y < board->height; ++y) {
            dom_put(board, x, y, y < missing ? 0 : kept[y - missing]);
        }
    }
}
