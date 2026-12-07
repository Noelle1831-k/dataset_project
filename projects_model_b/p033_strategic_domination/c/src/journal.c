#include "common.h"

void jrn_init(Journal *journal) { journal->count = 0; }

void jrn_push(Journal *journal, const Registry *reg, int64_t round) {
    if (journal->count >= DOM_MAX_HISTORY) {
        for (int i = 0; i + 1 < journal->count; i++) journal->snaps[i] = journal->snaps[i + 1];
        journal->count--;
    }
    Snapshot *snap = &journal->snaps[journal->count];
    snap->round = round;
    snap->count = reg->count;
    for (int i = 0; i < reg->count; i++) snap->items[i] = reg->items[i];
    journal->count++;
}

bool jrn_rollback(Journal *journal, int steps, int64_t *round, Registry *reg) {
    if (steps < 1 || steps >= journal->count) return false;
    int index = journal->count - 1 - steps;
    Snapshot *snap = &journal->snaps[index];
    *round = snap->round;
    reg_restore(reg, snap->items, snap->count);
    journal->count = index + 1;
    return true;
}
