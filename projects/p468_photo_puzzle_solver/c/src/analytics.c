#include "app.h"

int analytics_piece_points(Puzzle *puzzle, int piece, int slot) {
    if (piece != slot) {
        return 0;
    }
    if (puzzle->rotations[piece] == 0) {
        return 100;
    }
    return 60;
}

int analytics_slot_points(Puzzle *puzzle, int slot) {
    return analytics_piece_points(puzzle, puzzle->slots[slot], slot);
}

int analytics_puzzle_points(Puzzle *puzzle) {
    int total = 0;
    int slot;
    for (slot = 0; slot < puzzle->n; slot += 1) {
        total += analytics_slot_points(puzzle, slot);
    }
    return total;
}

int analytics_completion_pct(Puzzle *puzzle) {
    int maximum = puzzle->n * 100;
    if (maximum == 0) {
        return 0;
    }
    return (analytics_puzzle_points(puzzle) * 100) / maximum;
}

int analytics_count_fixed(Puzzle *puzzle) {
    int fixed = 0;
    int slot;
    for (slot = 0; slot < puzzle->n; slot += 1) {
        int piece = puzzle->slots[slot];
        if (piece == slot && puzzle->rotations[piece] == 0) {
            fixed += 1;
        }
    }
    return fixed;
}

void analytics_stats(Store *store, int *puzzle_count, int *category_count,
                     int *piece_count, int *solved_count, int *mean, int *median) {
    int values[MAX_PUZZLES];
    int count = store->count;
    int total = 0;
    int pieces = 0;
    int solved = 0;
    int index;
    *puzzle_count = count;
    *category_count = store_category_count(store);
    for (index = 0; index < count; index += 1) {
        int pct = analytics_completion_pct(&store->items[index]);
        values[index] = pct;
        total += pct;
        pieces += store->items[index].n;
        if (pct == 100) {
            solved += 1;
        }
    }
    *piece_count = pieces;
    *solved_count = solved;
    *mean = count == 0 ? 0 : total / count;
    if (count == 0) {
        *median = 0;
    } else {
        int sort_index;
        for (sort_index = 1; sort_index < count; sort_index += 1) {
            int key = values[sort_index];
            int move = sort_index - 1;
            while (move >= 0 && values[move] > key) {
                values[move + 1] = values[move];
                move -= 1;
            }
            values[move + 1] = key;
        }
        if (count % 2 == 1) {
            *median = values[count / 2];
        } else {
            *median = (values[count / 2 - 1] + values[count / 2]) / 2;
        }
    }
}
