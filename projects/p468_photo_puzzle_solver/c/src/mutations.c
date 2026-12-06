#include "app.h"

int mutations_swap(Puzzle *puzzle, int first, int second) {
    int saved;
    if (first == second) {
        return 0;
    }
    history_record(puzzle, HIST_SWAP, first, second, 0);
    saved = puzzle->slots[first];
    puzzle->slots[first] = puzzle->slots[second];
    puzzle->slots[second] = saved;
    return 1;
}

int mutations_rotate(Puzzle *puzzle, int slot, int degrees) {
    int piece;
    if (degrees != 90 && degrees != 180 && degrees != 270) {
        return 0;
    }
    piece = puzzle->slots[slot];
    history_record(puzzle, HIST_ROTATE, slot, 0, degrees);
    puzzle->rotations[piece] = (puzzle->rotations[piece] + degrees) % 360;
    return 1;
}

void mutations_hint(Puzzle *puzzle, int *kind, int *first, int *second, int *gain) {
    int slot;
    int best_gain = 0;
    int best_first = -1;
    int best_second = -1;
    *kind = 0;
    *first = 0;
    *second = 0;
    *gain = 0;
    for (slot = 0; slot < puzzle->n; slot += 1) {
        if (puzzle->slots[slot] == slot) {
            int piece = puzzle->slots[slot];
            if (puzzle->rotations[piece] != 0) {
                *kind = 1;
                *first = slot;
                *gain = 40;
                return;
            }
        }
    }
    for (slot = 0; slot < puzzle->n; slot += 1) {
        int other;
        for (other = slot + 1; other < puzzle->n; other += 1) {
            int before = analytics_slot_points(puzzle, slot) +
                         analytics_slot_points(puzzle, other);
            int piece_a = puzzle->slots[slot];
            int piece_b = puzzle->slots[other];
            int after = analytics_piece_points(puzzle, piece_b, slot) +
                        analytics_piece_points(puzzle, piece_a, other);
            int change = after - before;
            if (change > best_gain) {
                best_gain = change;
                best_first = slot;
                best_second = other;
            }
        }
    }
    if (best_first >= 0) {
        *kind = 2;
        *first = best_first;
        *second = best_second;
        *gain = best_gain;
    }
}

int mutations_solve(Puzzle *puzzle) {
    int moves = 0;
    int slot;
    for (slot = 0; slot < puzzle->n; slot += 1) {
        int piece = puzzle->slots[slot];
        int rotation = puzzle->rotations[piece];
        if (rotation != 0) {
            mutations_rotate(puzzle, slot, (360 - rotation) % 360);
            moves += 1;
        }
    }
    for (slot = 0; slot < puzzle->n; slot += 1) {
        int found;
        if (puzzle->slots[slot] == slot) {
            continue;
        }
        found = slot + 1;
        while (found < puzzle->n && puzzle->slots[found] != slot) {
            found += 1;
        }
        if (found < puzzle->n) {
            mutations_swap(puzzle, slot, found);
            moves += 1;
        }
    }
    return moves;
}
