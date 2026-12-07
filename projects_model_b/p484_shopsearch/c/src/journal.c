#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_capture(Journal *journal, const Registry *reg) {
    if (journal->count < JRN_CAP) {
        journal->states[journal->count] = reg_snapshot(reg);
        journal->count++;
        return;
    }
    for (size_t index = 1; index < JRN_CAP; index++) {
        journal->states[index - 1] = journal->states[index];
    }
    journal->states[JRN_CAP - 1] = reg_snapshot(reg);
}

StatusCode jrn_undo(Journal *journal, Registry *reg, int64_t steps,
                    int64_t *undone, int64_t *remaining) {
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    size_t take = (size_t)steps;
    if (take > journal->count) {
        take = journal->count;
    }
    Snapshot target = journal->states[journal->count - take];
    reg_restore(reg, &target);
    journal->count -= take;
    *undone = (int64_t)take;
    *remaining = (int64_t)journal->count;
    return ST_OK;
}
