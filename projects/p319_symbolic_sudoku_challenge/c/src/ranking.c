#include "app.h"

static int compare_ranked(const void *left_ptr, const void *right_ptr) {
    const RankedCell *left = (const RankedCell *)left_ptr;
    const RankedCell *right = (const RankedCell *)right_ptr;
    if (left->count != right->count) {
        return (left->count < right->count) ? -1 : 1;
    }
    if (left->idx != right->idx) {
        return (left->idx < right->idx) ? -1 : 1;
    }
    return 0;
}

int ranked_empties(const int *cells, RankedCell *out) {
    int total = 0;
    for (int idx = 0; idx < CELLS; idx += 1) {
        if (cells[idx] != 0) {
            continue;
        }
        RankedCell *entry = &out[total];
        entry->idx = idx;
        entry->count = candidate_values(cells, idx, entry->values);
        total += 1;
    }
    if (total > 1) {
        qsort(out, (size_t)total, sizeof(RankedCell), compare_ranked);
    }
    return total;
}

static bool search_grid(int *grid) {
    RankedCell ranked[CELLS];
    int total = ranked_empties(grid, ranked);
    if (total == 0) {
        return true;
    }
    RankedCell *best = &ranked[0];
    if (best->count == 0) {
        return false;
    }
    for (int option = 0; option < best->count; option += 1) {
        int idx = best->idx;
        grid[idx] = best->values[option];
        if (search_grid(grid)) {
            return true;
        }
        grid[idx] = 0;
    }
    return false;
}

bool solve_cells(const int *cells, int *solved) {
    memcpy(solved, cells, (size_t)CELLS * sizeof(int));
    return search_grid(solved);
}

bool best_hint(const Board *board, Hint *hint) {
    if (!board->ready) {
        return false;
    }
    int solved[CELLS];
    if (!solve_cells(board->cells, solved)) {
        return false;
    }
    RankedCell ranked[CELLS];
    int total = ranked_empties(board->cells, ranked);
    if (total == 0) {
        return false;
    }
    int idx = ranked[0].idx;
    hint->row = idx / SIZE + 1;
    hint->col = idx % SIZE + 1;
    hint->symbol = solved[idx];
    return true;
}
