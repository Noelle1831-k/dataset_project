#include "common.h"

static bool better(const PlayerState *left, const PlayerState *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->placements != right->placements) {
        return left->placements > right->placements;
    }
    return left->pid < right->pid;
}

int srch_ranking(const Registry *reg, int order[], int cap) {
    int count = reg->player_count < cap ? reg->player_count : cap;
    int index;
    for (index = 0; index < count; ++index) {
        order[index] = index + 1;
    }
    for (index = 0; index < count; ++index) {
        int best = index;
        int scan;
        for (scan = index + 1; scan < count; ++scan) {
            if (better(&reg->players[order[scan] - 1],
                       &reg->players[order[best] - 1])) {
                best = scan;
            }
        }
        if (best != index) {
            int swap = order[index];
            order[index] = order[best];
            order[best] = swap;
        }
    }
    return count;
}

int srch_occupied(const Registry *reg, Placement out[], int cap) {
    int count = 0;
    int row;
    int col;
    for (row = 0; row < reg->rows && count < cap; ++row) {
        for (col = 0; col < reg->cols && count < cap; ++col) {
            Cell *slot = reg_cell((Registry *)reg, row, col);
            if (slot->occupied) {
                out[count++] = slot->placement;
            }
        }
    }
    return count;
}

bool srch_render_cell(const Placement *placement, char *buffer, size_t size) {
    if (placement == NULL) {
        return false;
    }
    snprintf(buffer, size, "CELL row=%d col=%d tile=%s player=%d points=%" PRId64,
             placement->row, placement->col, DOM_TILES[placement->tile],
             placement->player, placement->points);
    return true;
}

int srch_cells_for_player(const Registry *reg, int pid, Placement out[], int cap) {
    Placement seen[MAX_ROWS * MAX_COLS];
    int total = srch_occupied(reg, seen, MAX_ROWS * MAX_COLS);
    int count = 0;
    int index;
    for (index = 0; index < total && count < cap; ++index) {
        if (seen[index].player == pid) {
            out[count++] = seen[index];
        }
    }
    return count;
}
