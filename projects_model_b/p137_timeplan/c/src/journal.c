#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_capture(Journal *journal, const Registry *reg) {
    if (journal->count >= JOURNAL_CAP) {
        for (int index = 1; index < JOURNAL_CAP; index++) {
            journal->snaps[index - 1] = journal->snaps[index];
        }
        journal->count--;
    }
    reg_snapshot(reg, &journal->snaps[journal->count]);
    journal->count++;
}

int jrn_rollback(Journal *journal, int64_t steps, Registry *reg, int64_t *restored) {
    if (steps < 1 || steps > journal->count) {
        return 0;
    }
    int index = journal->count - (int)steps;
    reg_restore(reg, &journal->snaps[index]);
    journal->count = index;
    *restored = journal->snaps[index].count;
    return 1;
}
