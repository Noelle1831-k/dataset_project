#include "common.h"

void jrn_init(Journal *journal, const Registry *reg) {
    journal->count = 0;
    jrn_record(journal, reg);
}

void jrn_record(Journal *journal, const Registry *reg) {
    if (journal->count >= MAX_SNAPSHOTS) {
        return;
    }
    int slot = journal->count;
    journal->counts[slot] = reg->count;
    if (reg->count > 0) {
        memcpy(journal->items[slot], reg->items, (size_t)reg->count * sizeof(Planet));
    }
    journal->count++;
}

int jrn_rollback(Journal *journal, Registry *reg, int steps) {
    if (steps < 1 || steps >= journal->count) {
        return -1;
    }
    int target = journal->count - 1 - steps;
    reg->count = journal->counts[target];
    if (reg->count > 0) {
        memcpy(reg->items, journal->items[target], (size_t)reg->count * sizeof(Planet));
    }
    journal->count = target + 1;
    return reg->count;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
