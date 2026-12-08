#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

void jrn_record(Journal *journal, const Registry *reg) {
    if (journal->count == HISTORY_CAP) {
        memmove(&journal->snapshots[0], &journal->snapshots[1],
                (size_t)(HISTORY_CAP - 1) * sizeof(Registry));
        journal->count--;
    }
    reg_snapshot(reg, &journal->snapshots[journal->count]);
    journal->count++;
}

bool jrn_can_rollback(const Journal *journal, int steps) {
    return steps >= 1 && steps <= journal->count;
}

bool jrn_rollback(Journal *journal, Registry *reg, int steps) {
    if (!jrn_can_rollback(journal, steps)) {
        return false;
    }
    for (int index = 0; index < steps; index++) {
        journal->count--;
        reg_restore(reg, &journal->snapshots[journal->count]);
    }
    return true;
}
