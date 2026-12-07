#include "common.h"

void jrn_clear(Journal *journal) {
    journal->count = 0;
}

void jrn_record(Journal *journal, const Snapshot *snap) {
    if (journal->count >= EMP_MAX_HISTORY) {
        memmove(&journal->snaps[0], &journal->snaps[1],
                sizeof(Snapshot) * (size_t)(EMP_MAX_HISTORY - 1));
        journal->count = EMP_MAX_HISTORY - 1;
    }
    journal->snaps[journal->count] = *snap;
    journal->count++;
}

bool jrn_take(Journal *journal, int steps, Snapshot *out) {
    int target = 0;
    if (steps < 1 || steps > journal->count) return false;
    target = journal->count - steps;
    *out = journal->snaps[target];
    journal->count = target;
    return true;
}
