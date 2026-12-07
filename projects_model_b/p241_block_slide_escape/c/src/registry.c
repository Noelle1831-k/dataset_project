#include "common.h"

void reg_reset(Registry *reg) {
    reg->next_id = 1;
    reg->count = 0;
}

int reg_add(Registry *reg, int row, int col) {
    if (reg->count >= MAX_BLOCKS || reg_at(reg, row, col) != 0) {
        return 0;
    }
    int block_id = reg->next_id;
    reg->next_id += 1;
    reg->ids[reg->count] = block_id;
    reg->positions[reg->count].row = row;
    reg->positions[reg->count].col = col;
    reg->count += 1;
    return block_id;
}

int reg_at(const Registry *reg, int row, int col) {
    for (int i = 0; i < reg->count; ++i) {
        if (reg->positions[i].row == row && reg->positions[i].col == col) {
            return reg->ids[i];
        }
    }
    return 0;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

void reg_move_chain(Registry *reg, const int *ids, int n, int dr, int dc) {
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < reg->count; ++k) {
            if (reg->ids[k] == ids[i]) {
                reg->positions[k].row += dr;
                reg->positions[k].col += dc;
                break;
            }
        }
    }
}

void reg_snapshot(const Registry *reg, RegSnap *snap) {
    snap->next_id = reg->next_id;
    snap->count = reg->count;
    for (int i = 0; i < reg->count; ++i) {
        snap->ids[i] = reg->ids[i];
        snap->positions[i] = reg->positions[i];
    }
}

void reg_restore(Registry *reg, const RegSnap *snap) {
    reg->next_id = snap->next_id;
    reg->count = snap->count;
    for (int i = 0; i < snap->count; ++i) {
        reg->ids[i] = snap->ids[i];
        reg->positions[i] = snap->positions[i];
    }
}
