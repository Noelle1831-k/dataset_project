#include "app.h"

static void copy_text(char *destination, const char *source, int maximum) {
    int index = 0;
    while (index < maximum && source[index] != '\0') {
        destination[index] = source[index];
        index += 1;
    }
    destination[index] = '\0';
}

static void puzzle_initialize(Puzzle *puzzle, const char *puzzle_id,
                              const char *category, int rows, int cols, int seed) {
    long long state;
    int index;
    int piece;
    memset(puzzle, 0, sizeof(Puzzle));
    copy_text(puzzle->id, puzzle_id, MAX_ID);
    copy_text(puzzle->category, category, MAX_CATEGORY);
    puzzle->rows = rows;
    puzzle->cols = cols;
    puzzle->n = rows * cols;
    for (index = 0; index < puzzle->n; index += 1) {
        puzzle->slots[index] = index;
        puzzle->rotations[index] = 0;
    }
    state = (seed % LCG_MOD) + 1;
    for (index = puzzle->n - 1; index > 0; index -= 1) {
        int swap_at;
        int saved;
        state = (state * LCG_MULT) % LCG_MOD;
        swap_at = (int)(state % (index + 1));
        saved = puzzle->slots[index];
        puzzle->slots[index] = puzzle->slots[swap_at];
        puzzle->slots[swap_at] = saved;
    }
    for (piece = 0; piece < puzzle->n; piece += 1) {
        state = (state * LCG_MULT) % LCG_MOD;
        puzzle->rotations[piece] = (int)(state % 4) * 90;
    }
    if (puzzle->n > 1) {
        int solved = 1;
        for (index = 0; index < puzzle->n; index += 1) {
            if (puzzle->slots[index] != index ||
                puzzle->rotations[puzzle->slots[index]] != 0) {
                solved = 0;
                break;
            }
        }
        if (solved) {
            int saved = puzzle->slots[0];
            puzzle->slots[0] = puzzle->slots[1];
            puzzle->slots[1] = saved;
        }
    }
}

void store_init(Store *store) {
    store->count = 0;
}

Puzzle *store_find(Store *store, const char *puzzle_id) {
    int index;
    for (index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].id, puzzle_id) == 0) {
            return &store->items[index];
        }
    }
    return NULL;
}

Puzzle *store_add(Store *store, const char *puzzle_id, const char *category,
                  int rows, int cols, int seed) {
    Puzzle *created;
    if (store->count >= MAX_PUZZLES || store_find(store, puzzle_id) != NULL) {
        return NULL;
    }
    created = &store->items[store->count];
    puzzle_initialize(created, puzzle_id, category, rows, cols, seed);
    store->count += 1;
    return created;
}

int store_category_count(Store *store) {
    int count = 0;
    int index;
    for (index = 0; index < store->count; index += 1) {
        int prior;
        int seen = 0;
        for (prior = 0; prior < index; prior += 1) {
            if (strcmp(store->items[prior].category, store->items[index].category) == 0) {
                seen = 1;
                break;
            }
        }
        if (!seen) {
            count += 1;
        }
    }
    return count;
}
