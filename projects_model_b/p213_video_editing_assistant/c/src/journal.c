#include "common.h"

void jrn_init(Journal *journal) {
    journal->depth = 0;
}

StatusCode jrn_record(Journal *journal, const Snapshot *snapshot) {
    if (journal->depth >= MAX_JOURNAL) {
        memmove(&journal->history[0], &journal->history[1],
                (size_t)(journal->depth - 1) * sizeof(Snapshot));
        --journal->depth;
    }
    journal->history[journal->depth] = *snapshot;
    ++journal->depth;
    return ST_OK;
}

StatusCode jrn_undo(Journal *journal, int64_t steps, Snapshot *out) {
    if (journal->depth == 0) return ST_EMPTY;
    if (steps < 1 || steps > journal->depth) return ST_RANGE;
    const int target = journal->depth - (int)steps;
    *out = journal->history[target];
    journal->depth = target;
    return ST_OK;
}
