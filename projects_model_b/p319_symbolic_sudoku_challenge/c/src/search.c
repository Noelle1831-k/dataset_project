#include "common.h"

int srch_total_candidates(const Registry *registry) {
    int total = 0;
    for (int row = 1; row <= 9; ++row) {
        for (int col = 1; col <= 9; ++col) {
            if (!reg_occupied(registry, row, col)) {
                int values[9];
                total += reg_candidate_values(registry, row, col, values);
            }
        }
    }
    return total;
}

int srch_best_hint(const Registry *registry, Hint *hint) {
    int found = 0;
    Hint best = {0, 0, 0, 0};
    for (int row = 1; row <= 9; ++row) {
        for (int col = 1; col <= 9; ++col) {
            int values[9];
            int count;
            if (reg_occupied(registry, row, col)) continue;
            count = reg_candidate_values(registry, row, col, values);
            if (count == 0) continue;
            if (!found || count < best.candidates ||
                (count == best.candidates && (row < best.row || (row == best.row && col < best.col)))) {
                best.row = row;
                best.col = col;
                best.value = values[0];
                best.candidates = count;
                found = 1;
            }
        }
    }
    if (found) *hint = best;
    return found;
}

static int hint_compare(const void *left, const void *right) {
    const Hint *a = (const Hint *)left;
    const Hint *b = (const Hint *)right;
    if (a->candidates != b->candidates) return a->candidates - b->candidates;
    if (a->row != b->row) return a->row - b->row;
    return a->col - b->col;
}

int srch_rank_empty_cells(const Registry *registry, Hint *ranked, int capacity) {
    int count = 0;
    for (int row = 1; row <= 9; ++row) {
        for (int col = 1; col <= 9; ++col) {
            int values[9];
            int candidates;
            if (reg_occupied(registry, row, col)) continue;
            candidates = reg_candidate_values(registry, row, col, values);
            if (candidates > 0 && count < capacity) {
                ranked[count].row = row;
                ranked[count].col = col;
                ranked[count].value = values[0];
                ranked[count].candidates = candidates;
                ++count;
            }
        }
    }
    qsort(ranked, (size_t)count, sizeof(Hint), hint_compare);
    return count;
}
